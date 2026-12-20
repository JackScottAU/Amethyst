/**
 *  Amethyst Operating System - PCI Bus Enumeration
 *  Copyright 2024 Jack Scott <jack@jackscott.id.au>.
 *  Released under the terms of the ISC license.
*/

#include <Types.h>
#include <portIO.h>
#include <Drivers/pciBus.h>
#include <Drivers/piixide.h>
#include <stream.h>
#include <memoryManager.h>
#include <deviceTree.h>
#include "pci/deviceNames.h"
#include <debug.h>
#include <Drivers/gfx-ati-r128.h>
#include <Drivers/gfx-virtual-bochs.h>


#define PCIBUS_IOPORT_REQUEST   0x0CF8
#define PCIBUS_IOPORT_DATA      0x0CFC

#define PCIBUS_REGISTER_DEVICE_AND_VENDOR   0x00
#define PCIBUS_REGISTER_STATUS_AND_COMMAND  0x04
#define PCIBUS_REGISTER_CLASSCODES          0x08
#define PCIBUS_REGISTER_HEADERTYPE          0x0C
#define PCIBUS_REGISTER_ROMADDRESS          0x30

bool pci_isMultiFunctionDevice(uint8 bus, uint8 slot);
void pciBus_AddResourcesFromPCIEntry(deviceTree_Entry* device, pciBus_Entry* pciEntry);

pciBus_Entry* pci_busEntries;
pciBus_Entry* pci_currentEntry;

// There are 256 buses, each with up to 32 devices/slots, each with up to 8 functions.
#define PCI_BUSCOUNT 256
#define PCI_SLOTCOUNT 32
#define PCI_FUNCCOUNT  8

deviceTree_Entry* pciBus_initialise(void) {
    pci_enumerateBuses();

    return pci_addDevicesToTree();
}

void pciBus_AddResourcesFromPCIEntry(deviceTree_Entry* device, pciBus_Entry* pciEntry)
{
            device->Resources = memoryManager_allocate(sizeof(DeviceResource) * 7);     // brute force maximum for a pci device

    int i = 0;

    uint32 irq = pci_readConfigurationRegister(pciEntry->bus, pciEntry->slot, pciEntry->function, 0x3C) & 0x000000FF;
    if (irq > 0) {
        device->Resources[i].Type = DEVICE_RESOURCETYPE_IRQ;
        device->Resources[i].Flags = irq;

        i++;
    }

    for (int bar = 0; bar < 6; bar++) {
        uint32 val = pci_getBar(pciEntry->bus, pciEntry->slot, pciEntry->function, bar);

        if (val > 0) {
            // we have a device.
            device->Resources[i].Type = DEVICE_RESOURCETYPE_MEM;
            if (val & 0x01) {
                device->Resources[i].Type = DEVICE_RESOURCETYPE_IO;
                val--;
            }
            else {
                // memory bar
                val = val & 0xFFFFFFF0;
            }

            device->Resources[i].StartAddress = val;
            device->Resources[i].Length = pci_getBarSize(pciEntry->bus, pciEntry->slot, pciEntry->function, bar);

            i++;
        }
    }

    device->ResourceCount = i;
}

deviceTree_Entry* pci_addDevicesToTree(void) {
    pci_currentEntry = pci_busEntries;

    // Assume the first device is the root hub.
    char* rootName = pci_getNameFromDatabase(pci_currentEntry);
    deviceTree_Entry* root = deviceTree_createDevice(rootName, DEVICETREE_TYPE_PCI, pci_currentEntry);

    pci_currentEntry = pci_currentEntry->next;
    while (pci_currentEntry->next != 0x0) {
        
        char* name = pci_getNameFromDatabase(pci_currentEntry);

        deviceTree_Entry* device = pci_initialiseFromDatabase(pci_currentEntry);

        if(device == NULL)
        {
            // Create a generic PCI device.
            device = deviceTree_createDevice(name, DEVICETREE_TYPE_PCI, pci_currentEntry);
        }
        else{
            // Use name from register instead of init function name, so we can override name of generic devices with specific devices where known.
            device->name = name;
        }

        deviceTree_addChild(root, device);

        // If the initialisation didn't set the resources up, do this now.
        if(device->ResourceCount == 0)
        {
            pciBus_AddResourcesFromPCIEntry(device, pci_currentEntry);
        }

        pci_currentEntry = pci_currentEntry->next;
    }

    return root;
}

void pciBus_printDeviceInformation(void (*putChar)(char), pciBus_Entry* device, uint32 depth) {
    for (uint32 i = 0; i < depth; i++) {
                stream_printf(putChar, " |  ");
            }
    stream_printf(putChar, "PCI Details:    Location: %d:%d:%d | ", device->bus, device->slot, device->function);

    stream_printf(putChar, "Vendor ID: %h | ", device->vendorID);
    stream_printf(putChar, "Model ID: %h | ", device->deviceID);
    stream_printf(putChar, "Revision: %h | ", device->revision);

    stream_printf(putChar, "Class: %d:%d\n", device->classID, device->subClassID);
}

uint32 pci_getBar(uint8 bus, uint8 slot, uint8 function, uint8 bar) {
    uint32 registerNo = 0x10 + (bar * 4);

    debug(LOGLEVEL_DEBUG, "Register Number: %h", registerNo);

    return pci_readConfigurationRegister(bus, slot, function, registerNo);
}


uint32 pci_getBarSize(uint8 bus, uint8 slot, uint8 function, uint8 bar) {
    uint32 registerNo = 0x10 + (bar * 4);

    uint32 address = pci_readConfigurationRegister(bus, slot, function, registerNo);

    pci_writeConfigurationRegister(bus, slot, function, registerNo, 0xFFFFFFFF);

    uint32 size = pci_readConfigurationRegister(bus, slot, function, registerNo);

    size = size & 0xFFFFFFF0;

    size = ~size;

    size = size + 1;

    pci_writeConfigurationRegister(bus, slot, function, registerNo, address);

    return size;
}

void pci_enumerateBuses(void) {
    uint16 bus;

    // very brute force. need to fix this.

    // Init the table.
    pci_busEntries = memoryManager_allocate(sizeof(pciBus_Entry));
    pci_currentEntry = pci_busEntries;
    pci_currentEntry->next = 0x0;   // set next to zero. this is added later.

    for (bus = 0; bus < PCI_BUSCOUNT; bus++) {
        pci_checkBus(bus);
    }
}

void pci_checkBus(uint8 bus) {
    uint8 slot;

    for (slot = 0; slot < PCI_SLOTCOUNT; slot++)
        pci_checkSlot(bus, slot);
}

bool pci_isMultiFunctionDevice(uint8 bus, uint8 slot) {
    uint32 header = pci_readConfigurationRegister(bus, slot, 0, PCIBUS_REGISTER_HEADERTYPE);

    if(header & 0x00800000 && header != 0xFFFFFFFF) {
        debug(LOGLEVEL_WARNING, "Device %h:%h is multifunction: %h", bus, slot, header);
    }

    return header & 0x00800000;
}

void pci_checkSlot(uint8 bus, uint8 slot) {
    // Check whether we have a multi-function device and need to inspect all functions at this slot.
    uint8 numberOfFunctions = pci_isMultiFunctionDevice(bus, slot) ? PCI_FUNCCOUNT: 1;

    for (uint8 function = 0; function < numberOfFunctions; function++) {
        uint32 deviceAndVendor = pci_readConfigurationRegister(bus, slot, function, PCIBUS_REGISTER_DEVICE_AND_VENDOR);

        if ((deviceAndVendor & 0xFFFF) == 0xFFFF)
            continue;

        uint32 classRegister = pci_readConfigurationRegister(bus, slot, function, PCIBUS_REGISTER_CLASSCODES);
        uint8 class = (uint8)(classRegister >> 24);
        uint8 subclass = (uint8)(classRegister >> 16) & 0xFF;
        uint8 revision = (uint8)(classRegister & 0xFF);

        pci_currentEntry->bus = bus;
        pci_currentEntry->slot = slot;
        pci_currentEntry->function = function;
        pci_currentEntry->vendorID = deviceAndVendor & 0xFFFF;
        pci_currentEntry->deviceID = deviceAndVendor >> 16;
        pci_currentEntry->classID = class;
        pci_currentEntry->subClassID = subclass;
        pci_currentEntry->revision = revision;

        // Make new entry.
        pci_currentEntry->next = memoryManager_allocate(sizeof(pciBus_Entry));
        pci_currentEntry = pci_currentEntry->next;
        pci_currentEntry->next = 0x0;
    }
}

/**
 * Calculates the address in the PCI configuration space for a given PCI bus:slot:function and register number.
*/
uint32 pci_calculateRegisterAddress(uint8 bus, uint8 slot, uint8 function, uint8 registerNo) {
    // FORMAT: 0x80BBSFRR
    // Where BB is bus number, SF are slot and function bits, and RR is register number.

    // Create the address of the register we want to read from.
    // This is an address in "PCI configuration space", *not* I/O space or general memory space.
    return 0x80000000 | (uint32)((bus & 0xFF) << 16) | (uint32)((slot & 0x1F) << 11) |
    (uint32)((function & 0x7) << 8) | (uint32)((registerNo & 0xFC));
}

uint32 pci_readConfigurationRegister(uint8 bus, uint8 slot, uint8 function, uint8 registerNo) {
    // Write the address of the register we want to the access request I/O port.
    portIO_write32(PCIBUS_IOPORT_REQUEST, pci_calculateRegisterAddress(bus, slot, function, registerNo));

    // Read the contents of the register at that address back from the data I/O port.
    return portIO_read32(PCIBUS_IOPORT_DATA);
}

void pci_writeConfigurationRegister(uint8 bus, uint8 slot, uint8 function, uint8 registerNo, uint32 data) {
    // Write the address of the register we want to the access request I/O port.
    portIO_write32(PCIBUS_IOPORT_REQUEST, pci_calculateRegisterAddress(bus, slot, function, registerNo));

    portIO_write32(PCIBUS_IOPORT_DATA, data);
}
