#ifndef SRC_MAIN_TU_E2C0_H
#define SRC_MAIN_TU_E2C0_H

#include "common.h"
#include "types/vector.h"

extern "C" {
void mat4_mul(f32 (*a)[4], f32 (*b)[4], f32 (*out)[4]);
void mat3_mul(f32 (*a)[3], f32 (*b)[3], f32 (*out)[3]);
void mat3_to_quat(f32 (*matrix)[3], f32* quaternion);
s32 tri_contains_point(Vec3f* point, Vec3f* triData);
f32 atanf(f32 x);
void quat_nlerp(f32* a, f32* b, f32 t, f32* out);
void quat_to_mat3(f32* quaternion, f32* matrix);
void vec3_normalize(Vec3f* in, Vec3f* out);
void vec2_normalize(f32* in, f32* out);
extern const f32 D_8006C5F0[1024];
void func_8000DAC4(f32 (*a)[4], f32 (*b)[4], f32 (*out)[4]);
}

#endif
