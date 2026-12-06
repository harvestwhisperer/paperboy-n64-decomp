#ifndef SRC_SEG2_TU_B78F0_H
#define SRC_SEG2_TU_B78F0_H

#include "common.h"
#include "types/vector.h"

extern "C" {
extern void* D_801286B0;
// Casts the segment a..b against the world (worker P's reading: a ray query with a result
// record and the hit point); nonzero on a hit.
s32 func_800EFC40(void* world, Vec3f* a, Vec3f* b, void* result, Vec3f* hit);
}

#endif
