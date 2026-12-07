#ifndef SRC_MAIN_INPUT_DEVICE_H
#define SRC_MAIN_INPUT_DEVICE_H

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Identity code map: entry i holds i (filled by the InputDevice constructor). */
extern u16 gIdentityCodeMap[256];

/* The device-type bits (top nibble) of an input code. */
u32 Input_GetCodeType(u32 id);

#ifdef __cplusplus
}
#endif

#endif
