/**
 *  Amethyst Operating System - List of PCI device names.
 *  Copyright 2024 Jack Scott <jack@jackscott.id.au>.
 *  Released under the terms of the ISC license.
*/

#ifndef DRIVERS_PCI_DEVICENAMES_H_
#define DRIVERS_PCI_DEVICENAMES_H_

#include <Types.h>

#include <deviceTree.h>
#include <Drivers/pciBus.h>

char* pci_getNameFromDatabase(pciBus_Entry* entry);
deviceTree_Entry* pci_initialiseFromDatabase(pciBus_Entry* entry);

#endif  // DRIVERS_PCI_DEVICENAMES_H_
