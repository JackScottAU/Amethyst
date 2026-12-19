/**
 *  Amethyst Operating System - Module registration functionality.
 *  Copyright 2024 Jack Scott <jack@jackscott.id.au>.
 *  Released under the terms of the ISC license.
*/

#ifndef INCLUDES_MODULE_H_
#define INCLUDES_MODULE_H_

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*module_init_fn_t)(void);


extern module_init_fn_t __module_init_start[];
extern module_init_fn_t __module_init_end[];

/// Registers a module's initialisation function with the kernel.
#define MODULE_INIT_PRIO(fn, level) \
    static module_init_fn_t __module_init_##fn \
    __attribute__((used, section(".module_init." level))) = fn

#define MODULE_INIT(fn) MODULE_INIT_PRIO(fn, "5")


#ifdef __cplusplus
}
#endif

#endif
