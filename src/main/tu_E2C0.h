#ifndef SRC_MAIN_TU_E2C0_H
#define SRC_MAIN_TU_E2C0_H

#include "common.h"
#include "types/vector.h"

extern "C" {
void func_8000D6C0(f32 (*a)[4], f32 (*b)[4], f32 (*out)[4]);
void func_8000DF7C(f32 (*a)[3], f32 (*b)[3], f32 (*out)[3]);
void func_8000E130(f32 (*matrix)[3], f32* quaternion);
s32 func_8000EA58(Vec3f* point, Vec3f* triData);
f32 func_8000F424(f32 x);
void func_8000F518(f32* a, f32* b, f32 t, f32* out);
void func_8000F744(f32* quaternion, f32* matrix);
void func_8000FC48(Vec3f* in, Vec3f* out);
void func_8000FD14(f32* in, f32* out);
extern const f32 D_8006C5F0[1024];
}

#endif
