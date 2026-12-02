#ifndef SRC_MAIN_TU_41CE0_H
#define SRC_MAIN_TU_41CE0_H

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Identity code map: entry i holds i (filled by the InputDevice constructor). */
extern u16 D_80076180[256];

/* The device-type bits (top nibble) of an input code. */
u32 func_80041D1C(u32 id);

#ifdef __cplusplus
}
#endif

#endif
