#ifndef SRC_MAIN_MATH_H
#define SRC_MAIN_MATH_H

#include "common.h"
#include "types/vector.h"

#ifdef __cplusplus
extern "C" {
#endif
extern f32 gCosTable[1024];
// acos over [-1, 1]: entry (x + 1) * 511.5.
#define ACOS_TABLE_SIZE 1024
extern f32 gAcosTable[ACOS_TABLE_SIZE];
void mat4_mul(f32 (*a)[4], f32 (*b)[4], f32 (*out)[4]);
void mat4_mul_affine(f32 (*a)[4], f32 (*b)[4], f32 (*out)[4]);
void mat43_mul(f32 (*a)[3], f32 (*b)[3], f32 (*out)[3]);
void mat3_mul(f32 (*a)[3], f32 (*b)[3], f32 (*out)[3]);
void mat3_to_quat(f32 (*matrix)[3], f32* quaternion);
void mat4_to_quat(f32 (*matrix)[4], f32* quaternion);
void quat_slerp(f32* a, f32* b, f32 t, f32* out);
void vec3_rotate_axis_angle(Vec3f* in, Vec3f* out, Vec3f* axis, f32 angle);
s32 tri_contains_point(Vec3f* point, Vec3f* triData);
s32 vec3_move_toward(Vec3f* target, Vec3f* pos, f32 nearSq, f32 speed, f32 dt);
void mat3_mul_transpose(f32* a, f32* b, f32* out);
void vec4_reflect(f32* n, f32* v, f32* out);
void vec3_reflect(f32* n, f32* v, f32* out);
void vec4_reflect_swapyz(Vec3f* n, Vec3f* v, Vec3f* out);
void vec3_reflect_swapyz(Vec3f* n, Vec3f* v, Vec3f* out);
void vec3_reflect_plane(f32* plane, f32* p, f32* out);
void vec3_mul_mat3(Vec3f v, f32* m, f32* out);
f32 atanf(f32 x);
void quat_nlerp(f32* a, f32* b, f32 t, f32* out);
void quat_to_mat4(f32* quaternion, f32* matrix);
void quat_to_mat3(f32* quaternion, f32* matrix);
void quat_to_axis_angle(f32* quaternion, f32* axis, f32* angle);
void quat_from_axis_angle(f32* axis, f32 angle, f32* quaternion);
void mat4_from_axis_angle(Vec3f* axis, f32 angle, f32 (*out)[4]);
void mat43_from_axis_angle(Vec3f* axis, f32 angle, f32 (*out)[3]);
void vec3_normalize(Vec3f* in, Vec3f* out);
void vec2_normalize(f32* in, f32* out);
#ifdef __cplusplus
}
#endif

#endif
