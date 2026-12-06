#ifndef SRC_SEG2_TU_98F50_H
#define SRC_SEG2_TU_98F50_H

#include "common.h"
#include "types/unk_800B4F90.h"

extern "C" {
// The handling table, one row per gear.
extern Unk_800B4F90_Params D_80127540[7];
extern s32 D_8012763C;
extern Unk_800B4F90* D_8012765C;
// (0, 0, 1) and (0, 0, -1), copied by the physics and by vfunc32.
extern const Vec3f D_800B4E0C;
extern const Vec3f D_800B4F84;
// The angle opposite side c of a triangle with sides a, b, c (law of cosines, acos table).
f32 func_800D3314(f32 a, f32 b, f32 c);
// Drops `pos` onto the ground below or above it (func_800EFC40 on D_801286B0); 0 if none.
s32 func_800D33CC(Vec3f* pos, void* result);
Unk_800B4F90* func_800D37D8(void);
}

#endif
