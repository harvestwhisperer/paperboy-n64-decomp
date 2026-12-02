#ifndef SRC_SEG2_TU_BFF50_H
#define SRC_SEG2_TU_BFF50_H

#include "common.h"
#include "types/unk_800CC5A0.h"

struct Unk_8004C158_Owner;

#ifdef __cplusplus
extern "C" {
#endif
void func_800F95D4(s32 value, void* data, s32 size);
/* Called by the sound voices (tu_4C630) on their owner: zero lets a voice fade out. */
s32 func_800F9458(Unk_8004C158_Owner* owner);
#ifdef __cplusplus
}
#endif

#endif
