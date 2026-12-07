#ifndef SRC_SEG2_TU_98F50_H
#define SRC_SEG2_TU_98F50_H

#include "common.h"
#include "types/vector.h"
#include "types/unk_800B4F90.h"

struct TriData;

#ifdef __cplusplus
extern "C" {
#endif
s32 func_800D33CC(Vec3f* pos, TriData* tri);
extern Unk_800B4F90* D_8012765C;
// The handling table, one row per gear.
extern Unk_800B4F90_Params D_80127540[7];
extern s32 D_8012763C;
// (0, 0, 1) and (0, 0, -1), copied by the physics and by vfunc32.
extern const Vec3f D_800B4E0C;
extern const Vec3f D_800B4F84;
// The angle opposite side c of a triangle with sides a, b, c (law of cosines, acos table).
f32 func_800D3314(f32 a, f32 b, f32 c);
Unk_800B4F90* func_800D37D8(void);
#ifdef __cplusplus
}
#endif

#endif
