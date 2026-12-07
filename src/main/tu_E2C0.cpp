#include "common.h"
#include "ultra_gu.h"
#include "types/vector.h"
#include "src/main/tu_E2C0.h"

void mat4_mul(f32 (*a)[4], f32 (*b)[4], f32 (*out)[4]) {
    out[0][0] = (a[0][0] * b[0][0]) + (a[0][1] * b[1][0]) + (a[0][2] * b[2][0]) + (a[0][3] * b[3][0]);
    out[0][1] = (a[0][0] * b[0][1]) + (a[0][1] * b[1][1]) + (a[0][2] * b[2][1]) + (a[0][3] * b[3][1]);
    out[0][2] = (a[0][0] * b[0][2]) + (a[0][1] * b[1][2]) + (a[0][2] * b[2][2]) + (a[0][3] * b[3][2]);
    out[0][3] = (a[0][0] * b[0][3]) + (a[0][1] * b[1][3]) + (a[0][2] * b[2][3]) + (a[0][3] * b[3][3]);
    out[1][0] = (a[1][0] * b[0][0]) + (a[1][1] * b[1][0]) + (a[1][2] * b[2][0]) + (a[1][3] * b[3][0]);
    out[1][1] = (a[1][0] * b[0][1]) + (a[1][1] * b[1][1]) + (a[1][2] * b[2][1]) + (a[1][3] * b[3][1]);
    out[1][2] = (a[1][0] * b[0][2]) + (a[1][1] * b[1][2]) + (a[1][2] * b[2][2]) + (a[1][3] * b[3][2]);
    out[1][3] = (a[1][0] * b[0][3]) + (a[1][1] * b[1][3]) + (a[1][2] * b[2][3]) + (a[1][3] * b[3][3]);
    out[2][0] = (a[2][0] * b[0][0]) + (a[2][1] * b[1][0]) + (a[2][2] * b[2][0]) + (a[2][3] * b[3][0]);
    out[2][1] = (a[2][0] * b[0][1]) + (a[2][1] * b[1][1]) + (a[2][2] * b[2][1]) + (a[2][3] * b[3][1]);
    out[2][2] = (a[2][0] * b[0][2]) + (a[2][1] * b[1][2]) + (a[2][2] * b[2][2]) + (a[2][3] * b[3][2]);
    out[2][3] = (a[2][0] * b[0][3]) + (a[2][1] * b[1][3]) + (a[2][2] * b[2][3]) + (a[2][3] * b[3][3]);
    out[3][0] = (a[3][0] * b[0][0]) + (a[3][1] * b[1][0]) + (a[3][2] * b[2][0]) + (a[3][3] * b[3][0]);
    out[3][1] = (a[3][0] * b[0][1]) + (a[3][1] * b[1][1]) + (a[3][2] * b[2][1]) + (a[3][3] * b[3][1]);
    out[3][2] = (a[3][0] * b[0][2]) + (a[3][1] * b[1][2]) + (a[3][2] * b[2][2]) + (a[3][3] * b[3][2]);
    out[3][3] = (a[3][0] * b[0][3]) + (a[3][1] * b[1][3]) + (a[3][2] * b[2][3]) + (a[3][3] * b[3][3]);
}

void mat4_mul_affine(f32 (*a)[4], f32 (*b)[4], f32 (*out)[4]) {
    out[0][0] = (a[0][0] * b[0][0]) + (a[0][1] * b[1][0]) + (a[0][2] * b[2][0]);
    out[0][1] = (a[0][0] * b[0][1]) + (a[0][1] * b[1][1]) + (a[0][2] * b[2][1]);
    out[0][2] = (a[0][0] * b[0][2]) + (a[0][1] * b[1][2]) + (a[0][2] * b[2][2]);

    out[1][0] = (a[1][0] * b[0][0]) + (a[1][1] * b[1][0]) + (a[1][2] * b[2][0]);
    out[1][1] = (a[1][0] * b[0][1]) + (a[1][1] * b[1][1]) + (a[1][2] * b[2][1]);
    out[1][2] = (a[1][0] * b[0][2]) + (a[1][1] * b[1][2]) + (a[1][2] * b[2][2]);

    out[2][0] = (a[2][0] * b[0][0]) + (a[2][1] * b[1][0]) + (a[2][2] * b[2][0]);
    out[2][1] = (a[2][0] * b[0][1]) + (a[2][1] * b[1][1]) + (a[2][2] * b[2][1]);
    out[2][2] = (a[2][0] * b[0][2]) + (a[2][1] * b[1][2]) + (a[2][2] * b[2][2]);

    out[3][0] = (a[3][0] * b[0][0]) + (a[3][1] * b[1][0]) + (a[3][2] * b[2][0]) + b[3][0];
    out[3][1] = (a[3][0] * b[0][1]) + (a[3][1] * b[1][1]) + (a[3][2] * b[2][1]) + b[3][1];
    out[3][2] = (a[3][0] * b[0][2]) + (a[3][1] * b[1][2]) + (a[3][2] * b[2][2]) + b[3][2];
}

void mat43_mul(f32 (*a)[3], f32 (*b)[3], f32 (*out)[3]) {
    out[0][0] = (a[0][0] * b[0][0]) + (a[0][1] * b[1][0]) + (a[0][2] * b[2][0]);
    out[0][1] = (a[0][0] * b[0][1]) + (a[0][1] * b[1][1]) + (a[0][2] * b[2][1]);
    out[0][2] = (a[0][0] * b[0][2]) + (a[0][1] * b[1][2]) + (a[0][2] * b[2][2]);

    out[1][0] = (a[1][0] * b[0][0]) + (a[1][1] * b[1][0]) + (a[1][2] * b[2][0]);
    out[1][1] = (a[1][0] * b[0][1]) + (a[1][1] * b[1][1]) + (a[1][2] * b[2][1]);
    out[1][2] = (a[1][0] * b[0][2]) + (a[1][1] * b[1][2]) + (a[1][2] * b[2][2]);

    out[2][0] = (a[2][0] * b[0][0]) + (a[2][1] * b[1][0]) + (a[2][2] * b[2][0]);
    out[2][1] = (a[2][0] * b[0][1]) + (a[2][1] * b[1][1]) + (a[2][2] * b[2][1]);
    out[2][2] = (a[2][0] * b[0][2]) + (a[2][1] * b[1][2]) + (a[2][2] * b[2][2]);

    out[3][0] = (a[3][0] * b[0][0]) + (a[3][1] * b[1][0]) + (a[3][2] * b[2][0]) + b[3][0];
    out[3][1] = (a[3][0] * b[0][1]) + (a[3][1] * b[1][1]) + (a[3][2] * b[2][1]) + b[3][1];
    out[3][2] = (a[3][0] * b[0][2]) + (a[3][1] * b[1][2]) + (a[3][2] * b[2][2]) + b[3][2];
}

void mat3_mul(f32 (*a)[3], f32 (*b)[3], f32 (*out)[3]) {
    out[0][0] = (a[0][0] * b[0][0]) + (a[0][1] * b[1][0]) + (a[0][2] * b[2][0]);
    out[0][1] = (a[0][0] * b[0][1]) + (a[0][1] * b[1][1]) + (a[0][2] * b[2][1]);
    out[0][2] = (a[0][0] * b[0][2]) + (a[0][1] * b[1][2]) + (a[0][2] * b[2][2]);

    out[1][0] = (a[1][0] * b[0][0]) + (a[1][1] * b[1][0]) + (a[1][2] * b[2][0]);
    out[1][1] = (a[1][0] * b[0][1]) + (a[1][1] * b[1][1]) + (a[1][2] * b[2][1]);
    out[1][2] = (a[1][0] * b[0][2]) + (a[1][1] * b[1][2]) + (a[1][2] * b[2][2]);

    out[2][0] = (a[2][0] * b[0][0]) + (a[2][1] * b[1][0]) + (a[2][2] * b[2][0]);
    out[2][1] = (a[2][0] * b[0][1]) + (a[2][1] * b[1][1]) + (a[2][2] * b[2][1]);
    out[2][2] = (a[2][0] * b[0][2]) + (a[2][1] * b[1][2]) + (a[2][2] * b[2][2]);
}

void mat3_to_quat(f32 (*matrix)[3], f32* quaternion) {
    f32 root;
    f32 trace;
    f32 m22;
    f32 m11;
    f32 m00;
    s32 biggestIndex;

    m00 = matrix[0][0];
    m11 = matrix[1][1];
    m22 = matrix[2][2];

    trace = m00 + m11 + m22;
    if (trace > 0.0f) {
        root = sqrtf(trace + 1.0f);
        quaternion[3] = root * 0.5f;
        root = 0.5f / root;
        quaternion[0] = (matrix[2][1] - matrix[1][2]) * root;
        quaternion[1] = (matrix[0][2] - matrix[2][0]) * root;
        quaternion[2] = (matrix[1][0] - matrix[0][1]) * root;
        return;
    }

    biggestIndex = 0;
    if (matrix[0][0] < matrix[1][1]) {
        biggestIndex = 1;
    }
    if (matrix[biggestIndex][biggestIndex] < m22) {
        biggestIndex = 2;
    }

    switch (biggestIndex) {
        case 0:
            root = sqrtf((m00 - (m11 + m22)) + 1.0f);
            quaternion[0] = root * 0.5f;
            root = 0.5f / root;
            quaternion[3] = (matrix[2][1] - matrix[1][2]) * root;
            quaternion[1] = (matrix[1][0] + matrix[0][1]) * root;
            quaternion[2] = (matrix[2][0] + matrix[0][2]) * root;
            return;
        case 1:
            root = sqrtf((m11 - (m22 + m00)) + 1.0f);
            quaternion[1] = root * 0.5f;
            root = 0.5f / root;
            quaternion[3] = (matrix[0][2] - matrix[2][0]) * root;
            quaternion[2] = (matrix[2][1] + matrix[1][2]) * root;
            quaternion[0] = (matrix[0][1] + matrix[1][0]) * root;
            return;
        case 2:
            root = sqrtf((m22 - (m00 + m11)) + 1.0f);
            quaternion[2] = root * 0.5f;
            root = 0.5f / root;
            quaternion[3] = (matrix[1][0] - matrix[0][1]) * root;
            quaternion[0] = (matrix[0][2] + matrix[2][0]) * root;
            quaternion[1] = (matrix[1][2] + matrix[2][1]) * root;
            return;
    }
}

void mat4_to_quat(f32 (*matrix)[4], f32* quaternion) {
    f32 root;
    f32 trace;
    f32 m22;
    f32 m11;
    f32 m00;
    s32 biggestIndex;

    m00 = matrix[0][0];
    m11 = matrix[1][1];
    m22 = matrix[2][2];

    trace = m00 + m11 + m22;
    if (trace > 0.0f) {
        root = sqrtf(trace + 1.0f);
        quaternion[3] = root * 0.5f;
        root = 0.5f / root;
        quaternion[0] = (matrix[2][1] - matrix[1][2]) * root;
        quaternion[1] = (matrix[0][2] - matrix[2][0]) * root;
        quaternion[2] = (matrix[1][0] - matrix[0][1]) * root;
        return;
    }

    biggestIndex = 0;
    if (matrix[0][0] < matrix[1][1]) {
        biggestIndex = 1;
    }
    if (matrix[biggestIndex][biggestIndex] < m22) {
        biggestIndex = 2;
    }

    switch (biggestIndex) {
        case 0:
            root = sqrtf((m00 - (m11 + m22)) + 1.0f);
            quaternion[0] = root * 0.5f;
            root = 0.5f / root;
            quaternion[3] = (matrix[2][1] - matrix[1][2]) * root;
            quaternion[1] = (matrix[1][0] + matrix[0][1]) * root;
            quaternion[2] = (matrix[2][0] + matrix[0][2]) * root;
            return;
        case 1:
            root = sqrtf((m11 - (m22 + m00)) + 1.0f);
            quaternion[1] = root * 0.5f;
            root = 0.5f / root;
            quaternion[3] = (matrix[0][2] - matrix[2][0]) * root;
            quaternion[2] = (matrix[2][1] + matrix[1][2]) * root;
            quaternion[0] = (matrix[0][1] + matrix[1][0]) * root;
            return;
        case 2:
            root = sqrtf((m22 - (m00 + m11)) + 1.0f);
            quaternion[2] = root * 0.5f;
            root = 0.5f / root;
            quaternion[3] = (matrix[1][0] - matrix[0][1]) * root;
            quaternion[0] = (matrix[0][2] + matrix[2][0]) * root;
            quaternion[1] = (matrix[1][2] + matrix[2][1]) * root;
            return;
    }
}

void quat_slerp(f32* arg0, f32* arg1, f32 arg2, f32* arg3) {
    f32 temp_f20;
    f32 temp_f22;
    f32 var_f12;
    f32 var_f20;
    f32 var_f4;
    s32 temp_f14;

    f32 temp[4];
    var_f4 = (arg0[0] * arg1[0]) + (arg0[1] * arg1[1]) + (arg0[2] * arg1[2]) + (arg0[3] * arg1[3]);
    if (var_f4 < 0.0f) {
        var_f4 = -var_f4;
        temp[0] = -arg1[0];
        temp[1] = -arg1[1];
        temp[2] = -arg1[2];
        temp[3] = -arg1[3];
    } else {
        memcpy(temp, arg1, sizeof(temp));
    }
    if ((1.0f - var_f4) > 0.004f) {
        temp_f14 = (s32)((var_f4 + 1.0f) * 511.5f);
        temp_f20 = gAcosTable[temp_f14 & 0x3FF];
        temp_f22 = 1.0f / __sinf(temp_f20);
        var_f20 = __sinf((1.0f - arg2) * temp_f20) * temp_f22;
        var_f12 = __sinf(arg2 * temp_f20) * temp_f22;
    } else {
        var_f12 = arg2;
        var_f20 = 1.0f - var_f12;
    }
    arg3[0] = (var_f20 * arg0[0]) + (var_f12 * arg1[0]);
    arg3[1] = (var_f20 * arg0[1]) + (var_f12 * arg1[1]);
    arg3[2] = (var_f20 * arg0[2]) + (var_f12 * arg1[2]);
    arg3[3] = (var_f20 * arg0[3]) + (var_f12 * arg1[3]);
}

void vec3_rotate_axis_angle(Vec3f* in, Vec3f* out, Vec3f* axis, f32 angle) {
    Vec3f v = *in;
    f32 m[9];
    f32 s = __sinf(angle);
    f32 c = __cosf(angle);
    f32 t = 1.0f - c;
    f32 xy = axis->x * axis->y * t;
    f32 xz = axis->x * axis->z * t;
    f32 yz = axis->y * axis->z * t;
    f32 xx = axis->x * axis->x * t;
    f32 yy = axis->y * axis->y * t;
    f32 zz = axis->z * axis->z * t;
    f32 sx = s * axis->x;
    f32 sy = s * axis->y;
    f32 sz = s * axis->z;
    m[0] = xx + c;
    m[1] = xy + sz;
    m[2] = xz - sy;
    m[3] = xy - sz;
    m[4] = yy + c;
    m[5] = yz + sx;
    m[6] = xz + sy;
    m[7] = yz - sx;
    m[8] = zz + c;
    out->x = (v.x * m[0]) + (v.y * m[1]) + (v.z * m[2]);
    out->y = (v.x * m[3]) + (v.y * m[4]) + (v.z * m[5]);
    out->z = (v.x * m[6]) + (v.y * m[7]) + (v.z * m[8]);
}

#ifdef NON_MATCHING
// Whether a point lies inside a triangle (three vertices and the normal), tested in the plane
// that drops the normal's largest axis.
s32 tri_contains_point(Vec3f* point, Vec3f* tri) {  // differs: the inside tests' branches
    f32 p[4][2];
    f32 nx = tri[3].x;
    if (nx < 0.0f) {
        nx = -nx;
    }
    f32 ny = tri[3].y;
    if (ny < 0.0f) {
        ny = -ny;
    }
    f32 nz = tri[3].z;
    if (nz < 0.0f) {
        nz = -nz;
    }
    if (ny < nx) {
        if (nx < nz) {
            p[0][0] = tri[0].x;
            p[0][1] = tri[0].y;
            p[1][0] = tri[1].x;
            p[1][1] = tri[1].y;
            p[2][0] = tri[2].x;
            p[2][1] = tri[2].y;
            p[3][0] = point->x;
            p[3][1] = point->y;
        } else {
            p[0][0] = tri[0].y;
            p[0][1] = tri[0].z;
            p[1][0] = tri[1].y;
            p[1][1] = tri[1].z;
            p[2][0] = tri[2].y;
            p[2][1] = tri[2].z;
            p[3][0] = point->y;
            p[3][1] = point->z;
        }
    } else if (ny < nz) {
        p[0][0] = tri[0].x;
        p[0][1] = tri[0].y;
        p[1][0] = tri[1].x;
        p[1][1] = tri[1].y;
        p[2][0] = tri[2].x;
        p[2][1] = tri[2].y;
        p[3][0] = point->x;
        p[3][1] = point->y;
    } else {
        p[0][0] = tri[0].x;
        p[0][1] = tri[0].z;
        p[1][0] = tri[1].x;
        p[1][1] = tri[1].z;
        p[2][0] = tri[2].x;
        p[2][1] = tri[2].z;
        p[3][0] = point->x;
        p[3][1] = point->z;
    }
    f32 ax2 = p[2][1] - p[0][1];
    f32 ay2 = p[0][0] - p[2][0];
    f32 ax0 = p[0][1] - p[1][1];
    f32 ay0 = p[1][0] - p[0][0];
    f32 ax1 = p[1][1] - p[2][1];
    f32 ay1 = p[2][0] - p[1][0];
    f32 d2 = ax2 * p[2][0] + ay2 * p[2][1];
    f32 d0 = ax0 * p[0][0] + ay0 * p[0][1];
    f32 d1 = ax1 * p[1][0] + ay1 * p[1][1];
    if (ay0 * ax1 < ax0 * ay1) {
        if (ax2 * p[3][0] + ay2 * p[3][1] < d2) {
            return 0;
        }
        if (ax0 * p[3][0] + ay0 * p[3][1] < d0) {
            return 0;
        }
        if (ax1 * p[3][0] + ay1 * p[3][1] < d1) {
            return 0;
        }
        return 1;
    }
    if (d2 < ax2 * p[3][0] + ay2 * p[3][1]) {
        return 0;
    }
    if (d0 < ax0 * p[3][0] + ay0 * p[3][1]) {
        return 0;
    }
    if (d1 < ax1 * p[3][0] + ay1 * p[3][1]) {
        return 0;
    }
    return 1;
}
#else
INCLUDE_ASM("src/main/tu_E2C0", tri_contains_point);
#endif

// Copies of vec3_normalize and two vector helpers, inlined into func_8000ED38.
static inline void normalize(Vec3f* in, Vec3f* out) {
    f32 x = in->x;
    f32 lenSq = x * x;
    f32 y = in->y;
    f32 ySq = y * y;
    f32 z = in->z;
    f32 zSq = z * z;
    lenSq = lenSq + ySq;
    lenSq = lenSq + zSq;
    f32 len = sqrtf(lenSq);
    if (len == 0.0) {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
        return;
    }
    len = 1.0f / len;
    out->x = x * len;
    out->y = y * len;
    out->z = z * len;
}

static inline void scale(Vec3f* out, Vec3f* v, f32 s) {
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static inline f32 dot(Vec3f* a, Vec3f* b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

s32 vec3_move_toward(Vec3f* target, Vec3f* pos, f32 nearSq, f32 speed, f32 dt) {
    Vec3f dir;
    Vec3f rest;
    Vec3f step;
    dir.x = target->x - pos->x;
    dir.y = target->y - pos->y;
    dir.z = target->z - pos->z;
    if (dir.x * dir.x + dir.y * dir.y + dir.z * dir.z < nearSq) {
        return 1;
    }
    normalize(&dir, &dir);
    scale(&step, &dir, speed * dt);
    pos->x += step.x;
    pos->y += step.y;
    pos->z += step.z;
    rest.x = target->x - pos->x;
    rest.y = target->y - pos->y;
    rest.z = target->z - pos->z;
    return dot(&rest, &dir) <= 0.0f;
}

void mat3_mul_transpose(f32* arg0, f32* arg1, f32* arg2) {
    arg2[0] = (arg0[0] * arg1[0]) + (arg0[1] * arg1[1]) + (arg0[2] * arg1[2]);
    arg2[1] = (arg0[0] * arg1[3]) + (arg0[1] * arg1[4]) + (arg0[2] * arg1[5]);
    arg2[2] = (arg0[0] * arg1[6]) + (arg0[1] * arg1[7]) + (arg0[2] * arg1[8]);
    arg2[3] = (arg0[3] * arg1[0]) + (arg0[4] * arg1[1]) + (arg0[5] * arg1[2]);
    arg2[4] = (arg0[3] * arg1[3]) + (arg0[4] * arg1[4]) + (arg0[5] * arg1[5]);
    arg2[5] = (arg0[3] * arg1[6]) + (arg0[4] * arg1[7]) + (arg0[5] * arg1[8]);
    arg2[6] = (arg0[6] * arg1[0]) + (arg0[7] * arg1[1]) + (arg0[8] * arg1[2]);
    arg2[7] = (arg0[6] * arg1[3]) + (arg0[7] * arg1[4]) + (arg0[8] * arg1[5]);
    arg2[8] = (arg0[6] * arg1[6]) + (arg0[7] * arg1[7]) + (arg0[8] * arg1[8]);
}

void vec4_reflect(f32* arg0, f32* arg1, f32* arg2) {
    f32 sp[3];
    f32 temp_fv1 = 2.0f * ((arg0[0] * arg1[0]) + (arg0[1] * arg1[1]) + (arg0[2] * arg1[2]));
    sp[0] = arg0[0] * temp_fv1;
    sp[1] = arg0[1] * temp_fv1;
    sp[2] = arg0[2] * temp_fv1;
    arg2[0] = arg1[0] - sp[0];
    arg2[1] = arg1[1] - sp[1];
    arg2[2] = arg1[2] - sp[2];
    arg2[3] = -arg1[3];
}

void vec3_reflect(f32* arg0, f32* arg1, f32* arg2) {
    f32 sp[3];
    f32 temp_fv1 = 2.0f * ((arg0[0] * arg1[0]) + (arg0[1] * arg1[1]) + (arg0[2] * arg1[2]));
    sp[0] = arg0[0] * temp_fv1;
    sp[1] = arg0[1] * temp_fv1;
    sp[2] = arg0[2] * temp_fv1;
    arg2[0] = arg1[0] - sp[0];
    arg2[1] = arg1[1] - sp[1];
    arg2[2] = arg1[2] - sp[2];
}

void vec4_reflect_swapyz(Vec3f* arg0, Vec3f* arg1, Vec3f* arg2) {
    f32 temp_f2 = 2.0f * ((arg1->x * arg0->x) + (arg1->y * arg0->z) + (arg1->z * arg0->y));
    arg2->x = arg1->x - (arg0->x * temp_f2);
    arg2->y = arg1->y - (arg0->z * temp_f2);
    arg2->z = arg1->z - (arg0->y * temp_f2);
    ((f32*)arg2)[3] = -((f32*)arg1)[3];
}

void vec3_reflect_swapyz(Vec3f* arg0, Vec3f* arg1, Vec3f* arg2) {
    f32 temp_f2 = 2.0f * ((arg1->x * arg0->x) + (arg1->y * arg0->z) + (arg1->z * arg0->y));
    arg2->x = arg1->x - (arg0->x * temp_f2);
    arg2->y = arg1->y - (arg0->z * temp_f2);
    arg2->z = arg1->z - (arg0->y * temp_f2);
}

void vec3_reflect_plane(f32* arg0, f32* arg1, f32* arg2) {
    f32 sp[3];
    f32 temp_fv1 = 2.0f * ((arg0[0] * arg1[0]) + (arg0[1] * arg1[1]) + (arg0[2] * arg1[2]) + arg0[3]);
    sp[0] = arg0[0] * temp_fv1;
    sp[1] = arg0[1] * temp_fv1;
    sp[2] = arg0[2] * temp_fv1;
    arg2[0] = arg1[0] - sp[0];
    arg2[1] = arg1[1] - sp[1];
    arg2[2] = arg1[2] - sp[2];
}

void vec3_mul_mat3(Vec3f v, f32* m, f32* out) {
    out[0] = (v.x * m[0]) + (v.y * m[1]) + (v.z * m[2]);
    out[1] = (v.x * m[3]) + (v.y * m[4]) + (v.z * m[5]);
    out[2] = (v.x * m[6]) + (v.y * m[7]) + (v.z * m[8]);
}

#ifdef NON_MATCHING
// atan(x) for |x| >= 1: base (+-pi/2) minus three terms of the series in 1/x.
static inline f32 atanOuter(f32 base, f32 x) {
    f32 r = 1.0f / x;
    f32 p = r * (r * r);
    f32 t3 = p * 0.33333334f;
    p = p * r * r;
    f32 t5 = p * 0.2f;
    return base - r + t3 - t5;
}

// atan(x) from a few terms of its series.
f32 atanf(f32 x) {  // differs: block order and registers in the series
    f32 base;
    if (!(x >= 1.0f)) {
        base = -1.5707964f;
        if (!(x <= -1.0f)) {
            base = x;
            f32 p = base * (x * x);
            f32 t3 = p * 0.33333334f;
            p = p * base * base;
            f32 t5 = p * 0.2f;
            p = p * base * base;
            f32 t7 = p * 0.14285715f;
            return base - t3 + t5 - t7;
        }
    } else {
        base = 1.5707964f;
    }
    return atanOuter(base, x);
}
#else
INCLUDE_ASM("src/main/tu_E2C0", atanf);
#endif

void quat_nlerp(f32* arg0, f32* arg1, f32 arg2, f32* arg3) {
    f32 dotProduct = (arg0[0] * arg1[0]) + (arg0[1] * arg1[1]) + (arg0[2] * arg1[2]) + (arg0[3] * arg1[3]);

    if (dotProduct > 0.0f) {
        arg3[0] = arg0[0] + arg2 * (arg1[0] - arg0[0]);
        arg3[1] = arg0[1] + arg2 * (arg1[1] - arg0[1]);
        arg3[2] = arg0[2] + arg2 * (arg1[2] - arg0[2]);
        arg3[3] = arg0[3] + arg2 * (arg1[3] - arg0[3]);
    } else {
        arg3[0] = arg0[0] - arg2 * (arg1[0] + arg0[0]);
        arg3[1] = arg0[1] - arg2 * (arg1[1] + arg0[1]);
        arg3[2] = arg0[2] - arg2 * (arg1[2] + arg0[2]);
        arg3[3] = arg0[3] - arg2 * (arg1[3] + arg0[3]);
    }
}

void quat_to_mat4(f32* quaternion, f32* matrix) {
    f32 q1 = quaternion[0];
    f32 q2 = quaternion[1];
    f32 q3 = quaternion[2];
    f32 q4 = quaternion[3];

    f32 normalizationFactor = 2.0f / ((q1 * q1) + (q2 * q2) + (q3 * q3) + (q4 * q4));

    f32 nq1 = q1 * normalizationFactor;
    f32 nq2 = q2 * normalizationFactor;
    f32 nq3 = q3 * normalizationFactor;

    f32 q4nq1 = q4 * nq1;
    f32 q4nq2 = q4 * nq2;
    f32 q4nq3 = q4 * nq3;
    f32 nq1q1 = q1 * nq1;
    f32 nq1q2 = q1 * nq2;
    f32 nq1q3 = q1 * nq3;
    f32 nq2q2 = q2 * nq2;
    f32 nq2q3 = q2 * nq3;
    f32 nq3q3 = q3 * nq3;

    matrix[0] = 1.0f - (nq2q2 + nq3q3);
    matrix[1] = nq1q2 - q4nq3;
    matrix[2] = nq1q3 + q4nq2;
    matrix[3] = 0;
    matrix[4] = nq1q2 + q4nq3;
    matrix[5] = 1.0f - (nq1q1 + nq3q3);
    matrix[6] = nq2q3 - q4nq1;
    matrix[7] = 0;
    matrix[8] = nq1q3 - q4nq2;
    matrix[9] = nq2q3 + q4nq1;
    matrix[10] = 1.0f - (nq1q1 + nq2q2);
    matrix[11] = 0;
    matrix[15] = 1.0f;
}

void quat_to_mat3(f32* arg0, f32* arg1) {
    f32 temp_f6 = arg0[0];
    f32 temp_f10 = arg0[1];
    f32 temp_f8 = arg0[2];
    f32 temp_f4 = arg0[3];
    f32 temp_f0 = 2.0f / ((temp_f6 * temp_f6) + (temp_f10 * temp_f10) + (temp_f8 * temp_f8) + (temp_f4 * temp_f4));
    f32 temp_f2 = temp_f6 * temp_f0;
    f32 temp_f14 = temp_f10 * temp_f0;
    f32 temp_f0_2 = temp_f8 * temp_f0;
    f32 temp_f24 = temp_f4 * temp_f2;
    f32 temp_f22 = temp_f4 * temp_f14;
    f32 temp_f4_2 = temp_f4 * temp_f0_2;
    f32 temp_f2_2 = temp_f6 * temp_f2;
    f32 temp_f12 = temp_f6 * temp_f14;
    f32 temp_f6_2 = temp_f6 * temp_f0_2;
    f32 temp_f14_2 = temp_f10 * temp_f14;
    f32 temp_f8_2 = temp_f8 * temp_f0_2;
    f32 temp_f10_2 = temp_f10 * temp_f0_2;

    arg1[0] = 1.0f - (temp_f14_2 + temp_f8_2);
    arg1[1] = temp_f12 - temp_f4_2;
    arg1[2] = temp_f6_2 + temp_f22;
    arg1[3] = temp_f12 + temp_f4_2;
    arg1[4] = 1.0f - (temp_f2_2 + temp_f8_2);
    arg1[5] = temp_f10_2 - temp_f24;
    arg1[6] = temp_f6_2 - temp_f22;
    arg1[7] = temp_f10_2 + temp_f24;
    arg1[8] = 1.0f - (temp_f2_2 + temp_f14_2);
}

void quat_to_axis_angle(f32* arg0, f32* arg1, f32* arg2) {
    f32 temp_f20;
    f32 temp_f22_2;
    f32 temp_f2 = arg0[3];
    f32 var_f4 = temp_f2;
    if (temp_f2 < 0.0f) {
        var_f4 = -temp_f2;
    }
    if (var_f4 < 0.99999f) {
        s32 new_var = (s32)((temp_f2 + 1.0f) * 511.5f);
        temp_f20 = gAcosTable[new_var & 0x3FF];
        temp_f22_2 = 1.0f / __sinf(temp_f20);
        arg1[0] = arg0[0] * temp_f22_2;
        arg1[1] = arg0[1] * temp_f22_2;
        arg1[2] = arg0[2] * temp_f22_2;
        *arg2 = 2.0f * temp_f20;
        return;
    }
    *arg2 = 0.0f;
    arg1[0] = 1.0f;
    arg1[1] = 0.0f;
    arg1[2] = 0.0f;
}

void quat_from_axis_angle(f32* arg0, f32 arg1, f32* arg2) {
    arg1 = arg1 * 0.5f;
    f32 temp_f0 = __sinf(arg1);
    arg2[0] = arg0[0] * temp_f0;
    arg2[1] = arg0[1] * temp_f0;
    arg2[2] = arg0[2] * temp_f0;
    arg2[3] = __cosf(arg1);
}

void mat4_from_axis_angle(Vec3f* axis, f32 angle, f32 (*m)[4]) {
    f32 s = __sinf(angle);
    f32 c = __cosf(angle);
    f32 xx = axis->x * axis->x;
    f32 yy = axis->y * axis->y;
    f32 zz = axis->z * axis->z;
    f32 t = 1.0f - c;
    f32 xy = axis->x * axis->y * t;
    f32 xz = axis->x * axis->z * t;
    f32 yz = axis->y * axis->z * t;
    f32 sx = axis->x * s;
    f32 sy = axis->y * s;
    f32 sz = axis->z * s;
    m[0][0] = xx + (1.0f - xx) * c;
    m[0][1] = xy - sz;
    m[0][2] = xz + sy;
    m[1][0] = xy + sz;
    m[1][1] = yy + (1.0f - yy) * c;
    m[1][2] = yz - sx;
    m[2][0] = xz - sy;
    m[2][1] = yz + sx;
    m[2][2] = zz + (1.0f - zz) * c;
    m[3][0] = 0.0f;
    m[3][1] = 0.0f;
    m[3][2] = 0.0f;
}

void mat43_from_axis_angle(Vec3f* axis, f32 angle, f32 (*m)[3]) {
    f32 s = __sinf(angle);
    f32 c = __cosf(angle);
    f32 xx = axis->x * axis->x;
    f32 yy = axis->y * axis->y;
    f32 zz = axis->z * axis->z;
    f32 t = 1.0f - c;
    f32 xy = axis->x * axis->y * t;
    f32 xz = axis->x * axis->z * t;
    f32 yz = axis->y * axis->z * t;
    f32 sx = axis->x * s;
    f32 sy = axis->y * s;
    f32 sz = axis->z * s;
    m[0][0] = xx + (1.0f - xx) * c;
    m[0][1] = xy - sz;
    m[0][2] = xz + sy;
    m[1][0] = xy + sz;
    m[1][1] = yy + (1.0f - yy) * c;
    m[1][2] = yz - sx;
    m[2][0] = xz - sy;
    m[2][1] = yz + sx;
    m[2][2] = zz + (1.0f - zz) * c;
    m[3][0] = 0.0f;
    m[3][1] = 0.0f;
    m[3][2] = 0.0f;
}

void vec3_normalize(Vec3f* arg0, Vec3f* arg1) {
    f32 length_sq;
    f32 z;
    f32 y;
    f32 x;
    f32 length;
    f32 z_sq;
    f32 y_sq;

    x = arg0->x;
    length_sq = x * x;
    y = arg0->y;
    y_sq = y * y;
    z = arg0->z;
    z_sq = z * z;
    length_sq = length_sq + y_sq;
    length_sq = length_sq + z_sq;
    length = sqrtf(length_sq);
    if ((f64)length == 0.0) {
        arg1->x = 0.0f;
        arg1->y = 0.0f;
        arg1->z = 0.0f;
        return;
    }
    length = 1.0f / length;
    arg1->x = x * length;
    arg1->y = y * length;
    arg1->z = z * length;
}

void vec2_normalize(f32* in, f32* out) {
    f32 x = in[0];
    f32 lenSq = x * x;
    f32 y = in[1];
    lenSq += y * y;
    f32 len = sqrtf(lenSq);
    if (len == 0.0) {
        out[0] = 0.0f;
        out[1] = 0.0f;
        return;
    }
    len = 1.0f / len;
    out[0] = x * len;
    out[1] = y * len;
}
