/**
 *  Amethyst Operating System - Driver for ATI Rage 128 Series Graphics Cards.
 *  Copyright 2024 Jack Scott <jack@jackscott.id.au>.
 *  Released under the terms of the ISC license.
*/

#include <Types.h>

#ifndef INCLUDES_DRIVERS_ISABRIDGE_H_
#define INCLUDES_DRIVERS_ISABRIDGE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <deviceTree.h>
#include <Drivers/pciBus.h>

deviceTree_Entry* isaBridge_initialise(pciBus_Entry* pciDetails);


#ifdef __cplusplus
}
#endif

#endif  // INCLUDES_DRIVERS_ISABRIDGE_H_
