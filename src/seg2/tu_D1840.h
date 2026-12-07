#ifndef SRC_SEG2_TU_D1840_H
#define SRC_SEG2_TU_D1840_H

#include "common.h"
#include "types/vector.h"

class Unk_800EFEBC;

extern "C" {
// Puts `pos` on the ground found within 10 units above or below it; TRUE if it moved up.
s32 func_8010CE7C(Vec3f* pos, s32 arg);
s32 func_8010CB68(Vec3f* pos, Vec3f* out, Unk_800EFEBC* probeA, Unk_800EFEBC* probeB, s32* onA);
}

#endif
