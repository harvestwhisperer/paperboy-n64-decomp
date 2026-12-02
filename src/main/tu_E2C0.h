#ifndef SRC_MAIN_TU_E2C0_H
#define SRC_MAIN_TU_E2C0_H

#include "common.h"
#include "types/vector.h"

#ifdef _LANGUAGE_C_PLUS_PLUS
extern "C" {
#endif

void func_8000D6C0(f32 (*a)[4], f32 (*b)[4], f32 (*out)[4]);
void func_8000DF7C(f32 (*a)[3], f32 (*b)[3], f32 (*out)[3]);
void func_8000E130(f32 (*matrix)[3], f32* quaternion);
s32 func_8000EA58(Vec3f* point, Vec3f* triData);
void func_8000F744(f32* quaternion, f32* matrix);
void func_8000FC48(Vec3f* in, Vec3f* out);

#ifdef _LANGUAGE_C_PLUS_PLUS
}
#endif

#endif
