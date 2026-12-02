#ifndef SRC_MAIN_TU_E2C0_H
#define SRC_MAIN_TU_E2C0_H

#include "common.h"
#include "types/vector.h"

#ifdef __cplusplus
extern "C" {
#endif
extern f32 D_8006B5F0[1024];
extern f32 D_8006C5F0[1024];
void mat4_mul(f32 (*a)[4], f32 (*b)[4], f32 (*out)[4]);
void func_8000DAC4(f32 (*a)[4], f32 (*b)[4], f32 (*out)[4]);
void func_8000DD20(f32 (*a)[3], f32 (*b)[3], f32 (*out)[3]);
void mat3_mul(f32 (*a)[3], f32 (*b)[3], f32 (*out)[3]);
void mat3_to_quat(f32 (*matrix)[3], f32* quaternion);
void func_8000E3E4(f32 (*matrix)[4], f32* quaternion);
void func_8000E6A0(f32* a, f32* b, f32 t, f32* out);
void func_8000E884(Vec3f* in, Vec3f* out, Vec3f* axis, f32 angle);
s32 tri_contains_point(Vec3f* point, Vec3f* triData);
s32 func_8000ED38(Vec3f* target, Vec3f* pos, f32 nearSq, f32 speed, f32 dt);
void func_8000EF44(f32* a, f32* b, f32* out);
void func_8000F0F8(f32* n, f32* v, f32* out);
void func_8000F18C(f32* n, f32* v, f32* out);
void func_8000F214(Vec3f* n, Vec3f* v, Vec3f* out);
void func_8000F288(Vec3f* n, Vec3f* v, Vec3f* out);
void func_8000F2F0(f32* plane, f32* p, f32* out);
void func_8000F380(Vec3f v, f32* m, f32* out);
f32 atanf(f32 x);
void quat_nlerp(f32* a, f32* b, f32 t, f32* out);
void func_8000F620(f32* quaternion, f32* matrix);
void quat_to_mat3(f32* quaternion, f32* matrix);
void func_8000F858(f32* quaternion, f32* axis, f32* angle);
void func_8000F95C(f32* axis, f32 angle, f32* quaternion);
void func_8000F9D8(Vec3f* axis, f32 angle, f32 (*out)[4]);
void func_8000FB10(Vec3f* axis, f32 angle, f32 (*out)[3]);
void vec3_normalize(Vec3f* in, Vec3f* out);
void vec2_normalize(f32* in, f32* out);
#ifdef __cplusplus
}
#endif

#endif
