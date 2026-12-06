#ifndef SRC_SEG2_TU_B4920_H
#define SRC_SEG2_TU_B4920_H

#include "common.h"
#include "types/vector.h"

class Unk_800B8BC8;
class Unk_800B9300;
struct Unk_800F7678;

#ifdef __cplusplus
extern "C" {
#endif
extern s32 D_801286A0; // nesting of func_800ED448
void func_800ED16C(Unk_800B8BC8* a, Unk_800B8BC8* b, f32 depth, Vec3f normal, Vec3f* point, f32 t);
void func_800ED448(Unk_800B8BC8* a, Unk_800B8BC8* b, f32 depth, Vec3f normal, Vec3f* point, f32 t, s32 flag);
void func_800ED604(Unk_800B8BC8* a, Unk_800B8BC8* b, f32 t);
f32 func_800EF29C(Vec3f* pos, Unk_800B8BC8* obj);
#ifdef __cplusplus
}
#endif

#endif
