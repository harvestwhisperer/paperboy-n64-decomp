#ifndef SRC_SEG2_TU_DE960_H
#define SRC_SEG2_TU_DE960_H

#include "common.h"
#include "types/unk_800BC580.h"

extern "C" {
s32 func_80116CD8(Unk_80117844* a, Unk_80117844* b, f32* depth, Vec3f* normal, Vec3f* point, s32 useZ);
void func_80117844(Unk_80117844* box, Vec3f* center, Vec3f* extent, Mat3f* axes);
}

#endif
