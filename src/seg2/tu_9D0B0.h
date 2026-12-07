#ifndef SRC_SEG2_TU_9D0B0_H
#define SRC_SEG2_TU_9D0B0_H

#include "common.h"
#include "types/unk_800D5E54.h"

#ifdef __cplusplus
extern "C" {
#endif
extern Unk_800D5E54* D_80127700;
// The stick values func_800D4E54 saw last.
extern f32 D_80127704;
extern f32 D_80127708;
// The index of `code` (a button code times two) in a 16-entry button map, or 0xFFFF.
u16 func_800D58D4(u16* map, s32 code);
#ifdef __cplusplus
}
#endif

#endif
