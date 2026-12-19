/**
 *  Amethyst Operating System - List of PCI device names.
 *  Copyright 2024 Jack Scott <jack@jackscott.id.au>.
 *  Released under the terms of the ISC license.
*/

#include "deviceNames.h"
#include <deviceTree.h>
#include <Drivers/pciBus.h>
#include <Drivers/gfx-virtual-bochs.h>
#include <Drivers/piixide.h>
#include <Drivers/gfx-ati-r128.h>
#include <debug.h>

struct pci_deviceName {
    uint16 vendor;
    uint16 device;
    char* name;
    deviceTree_Entry* (* initialisationFunction)(pciBus_Entry*);
};

struct pci_classDeviceName {
    uint8 class;
    uint8 subclass;
    char* name;
    deviceTree_Entry* (* initialisationFunction)(pciBus_Entry*);
};

const struct pci_classDeviceName classDeviceNames[] = {
    { 1, 1, "Generic PCI IDE Controller", piixide_initialise }, 
    { 255, 255, "DUMMY ENTRY - END OF TABLE", NULL }
};

const struct pci_deviceName deviceNames[] = {
    { 0x8086, 0x100E, "82540EM Gigabit Ethernet Controller", NULL },
    { 0x8086, 0x10D3, "82574L Gigabit Ethernet Controller", NULL },

    { 0x8086, 0x1237, "i440FX PCI Host Bridge", NULL },
    
    { 0x8086, 0x2912, "82801IH (ICH9DH) LPC Interface Controller", NULL },
    { 0x8086, 0x2914, "82801IO (ICH9DO) LPC Interface Controller", NULL },
    { 0x8086, 0x2916, "82801IR (ICH9R) LPC Interface Controller", NULL },
    { 0x8086, 0x2917, "ICH9M-E LPC Interface Controller", NULL },
    { 0x8086, 0x2918, "82801IB (ICH9) LPC Interface Controller", NULL },
    { 0x8086, 0x2919, "ICH9M LPC Interface Controller", NULL },

    { 0x8086, 0x2920, "82801IR/IO/IH (ICH9R/DO/DH) 4 port SATA Controller [IDE mode]", NULL },
    { 0x8086, 0x2921, "82801IR/IO/IH (ICH9R/DO/DH) 6 port SATA Controller [IDE mode]", NULL },
    { 0x8086, 0x2922, "82801IR/IO/IH (ICH9R/DO/DH) 6 port SATA Controller [AHCI mode]", NULL },
    { 0x8086, 0x2923, "82801IB (ICH9) 4 port SATA Controller [AHCI mode]", NULL },
    { 0x8086, 0x2925, "82801IR/IO (ICH9R/DO) SATA Controller [RAID mode]", NULL },
    { 0x8086, 0x2926, "82801I (ICH9 Family) 2 port SATA Controller [IDE mode]", NULL },
    { 0x8086, 0x2928, "82801IBM/IEM (ICH9M/ICH9M-E) 2 port SATA Controller [IDE mode]", NULL },
    { 0x8086, 0x2929, "82801IBM/IEM (ICH9M/ICH9M-E) 4 port SATA Controller [AHCI mode]", NULL },

    { 0x8086, 0x2930, "82801I (ICH9 Family) SMBus Controller", NULL },
    { 0x8086, 0x2932, "82801I (ICH9 Family) Thermal Subsystem", NULL },

    { 0x8086, 0x2934, "82801I (ICH9 Family) USB UHCI Controller #1", NULL },
    { 0x8086, 0x2935, "82801I (ICH9 Family) USB UHCI Controller #2", NULL },
    { 0x8086, 0x2936, "82801I (ICH9 Family) USB UHCI Controller #3", NULL },
    { 0x8086, 0x2937, "82801I (ICH9 Family) USB UHCI Controller #4", NULL },
    { 0x8086, 0x2938, "82801I (ICH9 Family) USB UHCI Controller #5", NULL },
    { 0x8086, 0x2939, "82801I (ICH9 Family) USB UHCI Controller #6", NULL },
    { 0x8086, 0x293A, "82801I (ICH9 Family) USB2 EHCI Controller #1", NULL },
    { 0x8086, 0x293C, "82801I (ICH9 Family) USB2 EHCI Controller #2", NULL },

    { 0x8086, 0x293E, "82801I (ICH9 Family) HD Audio Controller", NULL },

    { 0x8086, 0x29C0, "Q33/Q35/P35/G33 DRAM Controller", NULL },


    { 0x8086, 0x7000, "PIIX3 PCI-to-ISA Bridge", NULL },
    { 0x8086, 0x7010, "PIIX3 IDE Controller", NULL },
    { 0x8086, 0x7020, "PIIX3 UHCI USB Controller", NULL },

    { 0x8086, 0x7110, "PIIX4 PCI-to-ISA Bridge", NULL },
    { 0x8086, 0x7111, "PIIX4 IDE Controller", NULL },
    { 0x8086, 0x7112, "PIIX4 UHCI USB Controller", NULL },
    { 0x8086, 0x7113, "PIIX4 ACPI", NULL },

    { 0x8086, 0x7192, "i440BX/ZX/DX PCI Host Bridge", NULL },

    { 0x10EC, 0x8139, "Realtek 8139 Network Adapter", NULL },

    { 0x1000, 0x0012, "LSI 53C895A SCSI Controller", NULL },
    { 0x1000, 0x0060, "LSI MegaRAID 1078 SAS Controller", NULL },

    { 0x1002, 0x5046, "ATI Rage 128 Pro Display Adapter", atiRage128_initialise },

    { 0x1234, 0x1111, "QEMU Standard VGA Graphics Adapter", qemuVga_initialise },
    { 0x1B36, 0x0011, "QEMU PVPANIC Device", NULL },

    { 0x1414, 0x5353, "Microsoft Hyper-V Graphics Adapter", NULL },

    // The last entry in the table is a dummy entry to mark the end of the table.
    { 0xFFFF, 0xFFFF, "DUMMY ENTRY - END OF TABLE", NULL }
};

/// @brief Get the name of the PCI device. If we have a specific name, use that. Otherwise use a generic name.
/// @param vendor 
/// @param device 
/// @return 
char* pci_getNameFromDatabase(pciBus_Entry* entry) {

    debug(LOGLEVEL_DEBUG, "Naming: %h,%h,%h,%h", entry->vendorID, entry->deviceID, entry->classID, entry->subClassID);

    struct pci_deviceName* deviceNameEntry = deviceNames;

    while (deviceNameEntry->vendor != 0xFFFF && deviceNameEntry->device != 0xFFFF) {
        debug(LOGLEVEL_ERROR, "1");
        if (deviceNameEntry->vendor == entry->vendorID && deviceNameEntry->device == entry->deviceID) {
            debug(LOGLEVEL_ERROR, "%s", deviceNameEntry->name);
            return deviceNameEntry->name;
        }

            debug(LOGLEVEL_ERROR, "3");
        deviceNameEntry++;
    }

    struct pci_classDeviceName* classDevice = classDeviceNames;
    while (classDevice->class != 0xFF && classDevice->subclass != 0xFF) {
            debug(LOGLEVEL_ERROR, "4");
        if (classDevice->class == entry->classID && classDevice->subclass == entry->subClassID) {
            debug(LOGLEVEL_ERROR, "5");
            return classDevice->name;
        }

            debug(LOGLEVEL_ERROR, "6");
        classDevice++;
    }

    return "Unknown PCI Device";
}

/// @brief Get the name of the PCI device. If we have a specific name, use that. Otherwise use a generic name.
/// @param vendor 
/// @param device 
/// @return 
deviceTree_Entry* pci_initialiseFromDatabase(pciBus_Entry* entry) {

    debug(LOGLEVEL_DEBUG, "Initing: %h,%h,%h,%h", entry->vendorID, entry->deviceID, entry->classID, entry->subClassID);

    struct pci_deviceName* deviceNameEntry = deviceNames;

    while (deviceNameEntry->vendor != 0xFFFF && deviceNameEntry->device != 0xFFFF) {
        if (deviceNameEntry->vendor == entry->vendorID && deviceNameEntry->device == entry->deviceID) {
            if(deviceNameEntry->initialisationFunction != NULL) {
                return deviceNameEntry->initialisationFunction(entry);
            } else{
                return NULL;
            }
        }

        deviceNameEntry++;
    }

    struct pci_classDeviceName* classDevice = classDeviceNames;
    while (classDevice->class != 0xFF && classDevice->subclass != 0xFF) {
        if (classDevice->class == entry->classID && classDevice->subclass == entry->subClassID) {
            if(classDevice->initialisationFunction != NULL) {
                return classDevice->initialisationFunction(entry);
            } else{
                return NULL;
            }
        }

        classDevice++;
    }

    return NULL;
}