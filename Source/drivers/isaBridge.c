/**
 *  Amethyst Operating System - Driver for PCI-to-ISA bridges.
 *  Copyright 2026 Jack Scott <jack@jackscott.id.au>.
 *  Released under the terms of the ISC license.
 * 
 *  This driver is also used by Bochs (where it originated).
 * 
 *  Basically this is a finder and initialiser for all the standard functionality found on the ISA bus.
*/

#include <memoryManager.h>
#include <debug.h>
#include <Drivers/pciBus.h>
#include <Drivers/isaBridge.h>


deviceTree_Entry* isaBridge_initialise(pciBus_Entry* pciDetails) {
    

    deviceTree_Entry* device = deviceTree_createDevice("---", DEVICETREE_TYPE_PCI, pciDetails);

  //  deviceTree_Entry* monitor = deviceTree_createDevice("Nonexistant ISA device.", DEVICETREE_TYPE_OTHER, 0);

  //  deviceTree_addChild(device, monitor);

    debug(LOGLEVEL_DEBUG, "Initialised ISA bridge device.");

    return device;
}
