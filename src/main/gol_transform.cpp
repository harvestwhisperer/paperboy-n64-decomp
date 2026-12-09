#include "common.h"
#include "types/camera/gol_transform.h"
#include "src/main/math.h"

void GolTransform::inverseTransformPoint(f32* src, f32* dst) {
    dst[0] = src[0] * this->local.m[0][0];
    dst[1] = src[0] * this->local.m[1][0];
    dst[2] = src[0] * this->local.m[2][0];
    dst[0] += src[1] * this->local.m[0][1];
    dst[1] += src[1] * this->local.m[1][1];
    dst[2] += src[1] * this->local.m[2][1];
    dst[0] += src[2] * this->local.m[0][2];
    dst[1] += src[2] * this->local.m[1][2];
    dst[2] += src[2] * this->local.m[2][2];
    dst[0] -= this->local.m[0][0] * this->local.m[3][0] + this->local.m[0][1] * this->local.m[3][1] + this->local.m[0][2] * this->local.m[3][2];
    dst[1] -= this->local.m[1][0] * this->local.m[3][0] + this->local.m[1][1] * this->local.m[3][1] + this->local.m[1][2] * this->local.m[3][2];
    dst[2] -= this->local.m[2][0] * this->local.m[3][0] + this->local.m[2][1] * this->local.m[3][1] + this->local.m[2][2] * this->local.m[3][2];
}

void GolTransform::copyFrom(GolTransformBase* arg) {
    GolTransform* src = (GolTransform*)arg;
    this->local.m[0][0] = src->local.m[0][0];
    this->local.m[0][1] = src->local.m[0][1];
    this->local.m[0][2] = src->local.m[0][2];
    this->local.m[1][0] = src->local.m[1][0];
    this->local.m[1][1] = src->local.m[1][1];
    this->local.m[1][2] = src->local.m[1][2];
    this->local.m[2][0] = src->local.m[2][0];
    this->local.m[2][1] = src->local.m[2][1];
    this->local.m[2][2] = src->local.m[2][2];
    this->local.m[3][0] = src->local.m[3][0];
    this->local.m[3][1] = src->local.m[3][1];
    this->local.m[3][2] = src->local.m[3][2];
}

void GolTransform::getRotation(f32* quat) {
    f32 mat[12];
    mat[0] = this->local.m[0][0];
    mat[1] = this->local.m[0][1];
    mat[2] = this->local.m[0][2];
    mat[3] = this->local.m[1][0];
    mat[4] = this->local.m[1][1];
    mat[5] = this->local.m[1][2];
    mat[6] = this->local.m[2][0];
    mat[7] = this->local.m[2][1];
    mat[8] = this->local.m[2][2];
    mat3_to_quat((f32(*)[3])mat, quat);
}

void GolTransform::setPosition(f32* vec) {
    this->local.m[3][0] = vec[0];
    this->local.m[3][1] = vec[1];
    this->local.m[3][2] = vec[2];
}

void GolTransform::getPosition(f32* vec) {
    vec[0] = this->local.m[3][0];
    vec[1] = this->local.m[3][1];
    vec[2] = this->local.m[3][2];
}

f32 GolTransform::distanceSqTo(f32* vec) {
    f32 dx = this->local.m[3][0] - vec[0];
    f32 dy = this->local.m[3][1] - vec[1];
    f32 dz = this->local.m[3][2] - vec[2];
    return dx * dx + dy * dy + dz * dz;
}

void GolTransform::getForward(f32* vec) {
    vec[0] = this->local.m[2][0];
    vec[1] = this->local.m[2][1];
    vec[2] = this->local.m[2][2];
}

void GolTransform::getUp(f32* vec) {
    vec[0] = this->local.m[1][0];
    vec[1] = this->local.m[1][1];
    vec[2] = this->local.m[1][2];
}

void GolTransform::getRight(f32* vec) {
    vec[0] = this->local.m[0][0];
    vec[1] = this->local.m[0][1];
    vec[2] = this->local.m[0][2];
}

inline f32* GolTransform::getLocalMatrix() {
    return this->local.m[0];
}

inline f32* GolTransform::getWorldMatrix() {
    return this->world.m[0];
}

inline void GolTransform::getWorldPosition(f32* vec) {
    vec[0] = this->world.m[3][0];
    vec[1] = this->world.m[3][1];
    vec[2] = this->world.m[3][2];
}

inline GolTransform::GolTransform() {
    this->world.m[0][1] = 0.0f;
    this->world.m[0][2] = 0.0f;
    this->world.m[0][3] = 0.0f;
    this->world.m[1][0] = 0.0f;
    this->world.m[1][2] = 0.0f;
    this->world.m[1][3] = 0.0f;
    this->world.m[2][0] = 0.0f;
    this->world.m[2][1] = 0.0f;
    this->world.m[2][3] = 0.0f;
    this->world.m[3][0] = 0.0f;
    this->world.m[3][1] = 0.0f;
    this->world.m[3][2] = 0.0f;
    this->local.m[0][1] = 0.0f;
    this->local.m[0][2] = 0.0f;
    this->local.m[0][3] = 0;
    this->local.m[1][0] = 0.0f;
    this->local.m[1][2] = 0.0f;
    this->local.m[1][3] = 0;
    this->local.m[2][0] = 0.0f;
    this->local.m[2][1] = 0.0f;
    this->local.m[2][3] = 0;
    this->local.m[3][0] = 0.0f;
    this->local.m[3][1] = 0.0f;
    this->local.m[3][2] = 0.0f;
    this->world.m[0][0] = 1.0f;
    this->world.m[1][1] = 1.0f;
    this->world.m[2][2] = 1.0f;
    this->world.m[3][3] = 1.0f;
    this->local.m[0][0] = 1.0f;
    this->local.m[1][1] = 1.0f;
    this->local.m[2][2] = 1.0f;
    this->local.m[3][3] = 1.0f;
}

inline void GolTransform::getAxes(f32* a, f32* b, f32* c) {
    c[0] = this->local.m[0][0];
    c[1] = this->local.m[0][1];
    c[2] = this->local.m[0][2];
    b[0] = this->local.m[1][0];
    b[1] = this->local.m[1][1];
    b[2] = this->local.m[1][2];
    a[0] = this->local.m[2][0];
    a[1] = this->local.m[2][1];
    a[2] = this->local.m[2][2];
}

inline void GolTransform::getForwardUp(f32* a, f32* b) {
    b[0] = this->local.m[1][0];
    b[1] = this->local.m[1][1];
    b[2] = this->local.m[1][2];
    a[0] = this->local.m[2][0];
    a[1] = this->local.m[2][1];
    a[2] = this->local.m[2][2];
}

inline void GolTransform::getRightForward(f32* a, f32* b) {
    a[0] = this->local.m[0][0];
    a[1] = this->local.m[0][1];
    a[2] = this->local.m[0][2];
    b[0] = this->local.m[2][0];
    b[1] = this->local.m[2][1];
    b[2] = this->local.m[2][2];
}

inline void GolTransform::setForwardUp(f32* a, f32* b) {
    f32 Z[3];
    f32 Y[3];
    f32 X[3];
    vec3_normalize((Vec3f*)a, (Vec3f*)X);
    f32 dot = b[0] * X[0] + b[1] * X[1] + b[2] * X[2];
    Y[0] = b[0] - dot * X[0];
    Y[1] = b[1] - dot * X[1];
    Y[2] = b[2] - dot * X[2];
    vec3_normalize((Vec3f*)Y, (Vec3f*)Y);
    Z[0] = Y[1] * X[2] - Y[2] * X[1];
    f32* Zp = Z;
    Zp[1] = Y[2] * X[0] - Y[0] * X[2];
    Zp[2] = Y[0] * X[1] - Y[1] * X[0];
    this->local.m[0][0] = Z[0];
    this->local.m[0][1] = Z[1];
    this->local.m[0][2] = Z[2];
    this->local.m[1][0] = Y[0];
    this->local.m[1][1] = Y[1];
    this->local.m[1][2] = Y[2];
    this->local.m[2][0] = X[0];
    this->local.m[2][1] = X[1];
    this->local.m[2][2] = X[2];
}

inline void GolTransform::setRightForward(f32* a, f32* b) {
    f32 X[3];
    f32 Z[3];
    f32 Y[3];
    vec3_normalize((Vec3f*)a, (Vec3f*)X);
    f32* Xp = X;
    f32 dot = b[0] * X[0] + b[1] * Xp[1] + b[2] * Xp[2];
    Y[0] = b[0] - dot * X[0];
    Y[1] = b[1] - dot * X[1];
    Y[2] = b[2] - dot * X[2];
    vec3_normalize((Vec3f*)Y, (Vec3f*)Y);
    Z[0] = Y[1] * Xp[2] - Y[2] * Xp[1];
    Z[1] = Y[2] * X[0] - Y[0] * Xp[2];
    Z[2] = Y[0] * Xp[1] - Y[1] * X[0];
    this->local.m[0][0] = X[0];
    this->local.m[0][1] = X[1];
    this->local.m[0][2] = X[2];
    this->local.m[1][0] = Z[0];
    this->local.m[1][1] = Z[1];
    this->local.m[1][2] = Z[2];
    this->local.m[2][0] = Y[0];
    this->local.m[2][1] = Y[1];
    this->local.m[2][2] = Y[2];
}

inline void GolTransform::transformPoint(f32* src, f32* dst) {
    dst[0] = src[0] * this->local.m[0][0];
    dst[1] = src[0] * this->local.m[0][1];
    dst[2] = src[0] * this->local.m[0][2];
    dst[0] += src[1] * this->local.m[1][0];
    dst[1] += src[1] * this->local.m[1][1];
    dst[2] += src[1] * this->local.m[1][2];
    dst[0] += src[2] * this->local.m[2][0];
    dst[1] += src[2] * this->local.m[2][1];
    dst[2] += src[2] * this->local.m[2][2];
    dst[0] += this->local.m[3][0];
    dst[1] += this->local.m[3][1];
    dst[2] += this->local.m[3][2];
}

inline void GolTransform::transformVector(f32* src, f32* dst) {
    dst[0] = src[0] * this->local.m[0][0];
    dst[1] = src[0] * this->local.m[0][1];
    dst[2] = src[0] * this->local.m[0][2];
    dst[0] += src[1] * this->local.m[1][0];
    dst[1] += src[1] * this->local.m[1][1];
    dst[2] += src[1] * this->local.m[1][2];
    dst[0] += src[2] * this->local.m[2][0];
    dst[1] += src[2] * this->local.m[2][1];
    dst[2] += src[2] * this->local.m[2][2];
}

inline void GolTransform::inverseTransformVector(f32* src, f32* dst) {
    dst[0] = src[0] * this->local.m[0][0];
    dst[1] = src[0] * this->local.m[1][0];
    dst[2] = src[0] * this->local.m[2][0];
    dst[0] += src[1] * this->local.m[0][1];
    dst[1] += src[1] * this->local.m[1][1];
    dst[2] += src[1] * this->local.m[2][1];
    dst[0] += src[2] * this->local.m[0][2];
    dst[1] += src[2] * this->local.m[1][2];
    dst[2] += src[2] * this->local.m[2][2];
}

inline void GolTransform::updateFromParent(GolTransform* parent) {
    mat4_mul(this->local.m, parent->world.m, this->world.m);
    for (GolTransformBase* child = this->child; child != NULL; child = child->next) {
        ((GolTransform*)child)->updateFromParent(this);
    }
}

inline void GolTransform::updateWorld() {
    this->world.m[0][0] = this->local.m[0][0];
    this->world.m[0][1] = this->local.m[0][1];
    this->world.m[0][2] = this->local.m[0][2];
    this->world.m[1][0] = this->local.m[1][0];
    this->world.m[1][1] = this->local.m[1][1];
    this->world.m[1][2] = this->local.m[1][2];
    this->world.m[2][0] = this->local.m[2][0];
    this->world.m[2][1] = this->local.m[2][1];
    this->world.m[2][2] = this->local.m[2][2];
    this->world.m[3][0] = this->local.m[3][0];
    this->world.m[3][1] = this->local.m[3][1];
    this->world.m[3][2] = this->local.m[3][2];
    for (GolTransformBase* child = this->child; child != NULL; child = child->next) {
        ((GolTransform*)child)->updateFromParent(this);
    }
}

inline void GolTransform::updateWorldScaled(f32 scale) {
    this->world.m[0][0] = this->local.m[0][0] * scale;
    this->world.m[0][1] = this->local.m[0][1] * scale;
    this->world.m[0][2] = this->local.m[0][2] * scale;
    this->world.m[1][0] = this->local.m[1][0] * scale;
    this->world.m[1][1] = this->local.m[1][1] * scale;
    this->world.m[1][2] = this->local.m[1][2] * scale;
    this->world.m[2][0] = this->local.m[2][0] * scale;
    this->world.m[2][1] = this->local.m[2][1] * scale;
    this->world.m[2][2] = this->local.m[2][2] * scale;
    this->world.m[3][0] = this->local.m[3][0];
    this->world.m[3][1] = this->local.m[3][1];
    this->world.m[3][2] = this->local.m[3][2];
    for (GolTransformBase* child = this->child; child != NULL; child = child->next) {
        ((GolTransform*)child)->updateFromParent(this);
    }
}

// Sets the local rotation from quaternion x y z w (normalised). The matrices are row-vector
// (v * M), so a point is rotated by the quaternion's conjugate.
inline void GolTransform::setRotation(f32* quat) {
    f32 x = quat[0];
    f32 y = quat[1];
    f32 z = quat[2];
    f32 w = quat[3];
    f32 inv = 2.0f / (x * x + y * y + z * z + w * w);
    f32 xs = x * inv;
    f32 ys = y * inv;
    f32 zs = z * inv;
    f32 wx = w * xs;
    f32 wy = w * ys;
    f32 wz = w * zs;
    f32 xx = x * xs;
    f32 xy = x * ys;
    f32 xz = x * zs;
    f32 yy = y * ys;
    f32 yz = y * zs;
    f32 zz = z * zs;
    this->local.m[0][0] = 1.0f - (yy + zz);
    this->local.m[0][1] = xy - wz;
    this->local.m[0][2] = xz + wy;
    this->local.m[1][0] = xy + wz;
    this->local.m[1][1] = 1.0f - (xx + zz);
    this->local.m[1][2] = yz - wx;
    this->local.m[2][0] = xz - wy;
    this->local.m[2][1] = yz + wx;
    this->local.m[2][2] = 1.0f - (xx + yy);
}
