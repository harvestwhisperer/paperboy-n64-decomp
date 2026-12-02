#ifndef SRC_SEG2_TU_BFF50_H
#define SRC_SEG2_TU_BFF50_H

#include "common.h"

struct Unk_8004C158_Owner;

extern "C" {
/* Called by the sound voices (tu_4C630) on their owner: zero lets a voice fade out. */
s32 func_800F9458(Unk_8004C158_Owner* owner);
}

#endif
