#ifndef SRC_SEG2_INPUT_ROUTER_H
#define SRC_SEG2_INPUT_ROUTER_H

#include "common.h"
#include "types/input_router.h"

#ifdef __cplusplus
extern "C" {
#endif
extern InputRouter* gInputRouter;
// The stick values stickToEvents saw last.
extern f32 gLastStickX;
extern f32 gLastStickY;
// The index of `code` (a button code times two) in a 16-entry button map, or 0xFFFF.
u16 Input_FindCode(u16* map, s32 code);
#ifdef __cplusplus
}
#endif

#endif
