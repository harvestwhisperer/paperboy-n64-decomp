#include "common.h"
#include "types/gol_oriented_entity.h"

GolOrientedEntity::GolOrientedEntity() {
    resetTransform();
}

void GolOrientedEntity::resetTransform() {
    vel.x = 0;
    vel.y = 0;
    vel.z = 0;
    rotation.m[0][1] = 0;
    rotation.m[0][2] = 0;
    rotation.m[1][0] = 0;
    rotation.m[1][2] = 0;
    rotation.m[2][0] = 0;
    rotation.m[2][1] = 0;
    translation.x = 0;
    translation.y = 0;
    translation.z = 0;
    rotation.m[0][0] = 1.0f;
    rotation.m[1][1] = 1.0f;
    rotation.m[2][2] = 1.0f;
}

static inline f32 vec3_dot(Vec3f* a, Vec3f* b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void vec3_scale(Vec3f* v, f32 t, Vec3f* out) {
    out->x = v->x * t;
    out->y = v->y * t;
    out->z = v->z * t;
}

static inline void vec3_sub(Vec3f* a, Vec3f* b, Vec3f* out) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void vec3_cross(Vec3f* a, Vec3f* b, Vec3f* out) {
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

void GolOrientedEntity::setOrientation(Vec3f* dir, Vec3f* up) {
    Vec3f forward;
    Vec3f cross;
    Vec3f side;
    Vec3f proj;

    vec3_normalize(dir, &forward);
    vec3_scale(&forward, vec3_dot(up, &forward), &proj);
    vec3_sub(up, &proj, &side);
    vec3_normalize(&side, &side);
    vec3_cross(&side, &forward, &cross);

    rotation.m[0][0] = forward.x;
    rotation.m[0][1] = forward.y;
    rotation.m[0][2] = forward.z;
    rotation.m[1][0] = cross.x;
    rotation.m[1][1] = cross.y;
    rotation.m[1][2] = cross.z;
    rotation.m[2][0] = side.x;
    rotation.m[2][1] = side.y;
    rotation.m[2][2] = side.z;
}

void GolOrientedEntity::setOrientationYUp(Vec3f* dir, Vec3f* up) {
    Vec3f forward;
    Vec3f side;
    Vec3f cross;
    Vec3f proj;

    vec3_normalize(dir, &forward);
    vec3_scale(&forward, vec3_dot(up, &forward), &proj);
    vec3_sub(up, &proj, &side);
    vec3_normalize(&side, &side);
    vec3_cross(&forward, &side, &cross);

    rotation.m[0][0] = forward.x;
    rotation.m[0][1] = forward.y;
    rotation.m[0][2] = forward.z;
    rotation.m[1][0] = side.x;
    rotation.m[1][1] = side.y;
    rotation.m[1][2] = side.z;
    rotation.m[2][0] = cross.x;
    rotation.m[2][1] = cross.y;
    rotation.m[2][2] = cross.z;
}

void GolOrientedEntity::setOrientationFixedUp(Vec3f* dir, Vec3f* up) {
    Vec3f forward;
    Vec3f cross;
    Vec3f upNorm;
    Vec3f proj;

    vec3_normalize(dir, &upNorm);
    vec3_scale(&upNorm, vec3_dot(&upNorm, up), &proj);
    vec3_sub(up, &proj, &forward);
    vec3_normalize(&forward, &forward);
    vec3_cross(&upNorm, &forward, &cross);

    rotation.m[0][0] = forward.x;
    rotation.m[0][1] = forward.y;
    rotation.m[0][2] = forward.z;
    rotation.m[1][0] = cross.x;
    rotation.m[1][1] = cross.y;
    rotation.m[1][2] = cross.z;
    rotation.m[2][0] = upNorm.x;
    rotation.m[2][1] = upNorm.y;
    rotation.m[2][2] = upNorm.z;
}

void GolOrientedEntity::getMatrix4(Mat4f* out) {
    out->m[0][0] = rotation.m[0][0];
    out->m[0][1] = rotation.m[0][1];
    out->m[0][2] = rotation.m[0][2];
    out->m[1][0] = rotation.m[1][0];
    out->m[1][1] = rotation.m[1][1];
    out->m[1][2] = rotation.m[1][2];
    out->m[2][0] = rotation.m[2][0];
    out->m[2][1] = rotation.m[2][1];
    out->m[2][2] = rotation.m[2][2];
}

void GolOrientedEntity::getRotation(Mat3f* out) {
    out->m[0][0] = rotation.m[0][0];
    out->m[0][1] = rotation.m[0][1];
    out->m[0][2] = rotation.m[0][2];
    out->m[1][0] = rotation.m[1][0];
    out->m[1][1] = rotation.m[1][1];
    out->m[1][2] = rotation.m[1][2];
    out->m[2][0] = rotation.m[2][0];
    out->m[2][1] = rotation.m[2][1];
    out->m[2][2] = rotation.m[2][2];
}

void GolOrientedEntity::setRotation(Mat3f* mat) {
    rotation.m[0][0] = mat->m[0][0];
    rotation.m[0][1] = mat->m[0][1];
    rotation.m[0][2] = mat->m[0][2];
    rotation.m[1][0] = mat->m[1][0];
    rotation.m[1][1] = mat->m[1][1];
    rotation.m[1][2] = mat->m[1][2];
    rotation.m[2][0] = mat->m[2][0];
    rotation.m[2][1] = mat->m[2][1];
    rotation.m[2][2] = mat->m[2][2];
}

void GolOrientedEntity::localToWorldDir(Vec3f* in, Vec3f* out) {
    out->x = in->x * rotation.m[0][0];
    out->y = in->x * rotation.m[0][1];
    out->z = in->x * rotation.m[0][2];
    out->x += in->y * rotation.m[1][0];
    out->y += in->y * rotation.m[1][1];
    out->z += in->y * rotation.m[1][2];
    out->x += in->z * rotation.m[2][0];
    out->y += in->z * rotation.m[2][1];
    out->z += in->z * rotation.m[2][2];
}

void GolOrientedEntity::worldToLocalDir(Vec3f* in, Vec3f* out) {
    out->x = in->x * rotation.m[0][0];
    out->y = in->x * rotation.m[1][0];
    out->z = in->x * rotation.m[2][0];
    out->x += in->y * rotation.m[0][1];
    out->y += in->y * rotation.m[1][1];
    out->z += in->y * rotation.m[2][1];
    out->x += in->z * rotation.m[0][2];
    out->y += in->z * rotation.m[1][2];
    out->z += in->z * rotation.m[2][2];
}

void GolOrientedEntity::localToWorld(Vec3f* in, Vec3f* out) {
    out->x = in->x * rotation.m[0][0];
    out->y = in->x * rotation.m[0][1];
    out->z = in->x * rotation.m[0][2];
    out->x += in->y * rotation.m[1][0];
    out->y += in->y * rotation.m[1][1];
    out->z += in->y * rotation.m[1][2];
    out->x += in->z * rotation.m[2][0];
    out->y += in->z * rotation.m[2][1];
    out->z += in->z * rotation.m[2][2];
    out->x += translation.x;
    out->y += translation.y;
    out->z += translation.z;
}

void GolOrientedEntity::worldToLocal(Vec3f* in, Vec3f* out) {
    out->x = in->x * rotation.m[0][0];
    out->y = in->x * rotation.m[1][0];
    out->z = in->x * rotation.m[2][0];
    out->x += in->y * rotation.m[0][1];
    out->y += in->y * rotation.m[1][1];
    out->z += in->y * rotation.m[2][1];
    out->x += in->z * rotation.m[0][2];
    out->y += in->z * rotation.m[1][2];
    out->z += in->z * rotation.m[2][2];
    out->x -= rotation.m[0][0] * translation.x + rotation.m[0][1] * translation.y + rotation.m[0][2] * translation.z;
    out->y -= rotation.m[1][0] * translation.x + rotation.m[1][1] * translation.y + rotation.m[1][2] * translation.z;
    out->z -= rotation.m[2][0] * translation.x + rotation.m[2][1] * translation.y + rotation.m[2][2] * translation.z;
}

void GolOrientedEntity::getPosition(Vec3f* out) {
    out->x = translation.x;
    out->y = translation.y;
    out->z = translation.z;
}

void GolOrientedEntity::setPosition(Vec3f* v) {
    translation.x = v->x;
    translation.y = v->y;
    translation.z = v->z;
    halfExtent = -1.0f;
}

void GolOrientedEntity::setPos(Vec3f* v) {
    pos = *v;
    minBound = pos.x - halfExtent;
    maxBound = pos.x + halfExtent;
}

void GolOrientedEntity::setHalfExtent(f32 halfExt) {
    halfExtent = halfExt;
    minBound = pos.x - halfExt;
    maxBound = pos.x + halfExt;
}

void GolOrientedEntity::toLocalMatrix(Mat3f* arg1, f32 (*out)[3]) {
    Mat3f tmp;

    tmp.m[0][0] = rotation.m[0][0] * arg1->m[0][0] + rotation.m[1][0] * arg1->m[1][0] + rotation.m[2][0] * arg1->m[2][0];
    tmp.m[0][1] = rotation.m[0][0] * arg1->m[0][1] + rotation.m[1][0] * arg1->m[1][1] + rotation.m[2][0] * arg1->m[2][1];
    tmp.m[0][2] = rotation.m[0][0] * arg1->m[0][2] + rotation.m[1][0] * arg1->m[1][2] + rotation.m[2][0] * arg1->m[2][2];
    tmp.m[1][0] = rotation.m[0][1] * arg1->m[0][0] + rotation.m[1][1] * arg1->m[1][0] + rotation.m[2][1] * arg1->m[2][0];
    tmp.m[1][1] = rotation.m[0][1] * arg1->m[0][1] + rotation.m[1][1] * arg1->m[1][1] + rotation.m[2][1] * arg1->m[2][1];
    tmp.m[1][2] = rotation.m[0][1] * arg1->m[0][2] + rotation.m[1][1] * arg1->m[1][2] + rotation.m[2][1] * arg1->m[2][2];
    tmp.m[2][0] = rotation.m[0][2] * arg1->m[0][0] + rotation.m[1][2] * arg1->m[1][0] + rotation.m[2][2] * arg1->m[2][0];
    tmp.m[2][1] = rotation.m[0][2] * arg1->m[0][1] + rotation.m[1][2] * arg1->m[1][1] + rotation.m[2][2] * arg1->m[2][1];
    tmp.m[2][2] = rotation.m[0][2] * arg1->m[0][2] + rotation.m[1][2] * arg1->m[1][2] + rotation.m[2][2] * arg1->m[2][2];
    mat3_mul(tmp.m, rotation.m, out);
}

void GolOrientedEntity::getScaledMatrix(Mat4f* out, f32 scale) {
    out->m[0][0] = rotation.m[0][0] * scale;
    out->m[0][1] = rotation.m[0][1] * scale;
    out->m[0][2] = rotation.m[0][2] * scale;
    out->m[1][0] = rotation.m[1][0] * scale;
    out->m[1][1] = rotation.m[1][1] * scale;
    out->m[1][2] = rotation.m[1][2] * scale;
    out->m[2][0] = rotation.m[2][0] * scale;
    out->m[2][1] = rotation.m[2][1] * scale;
    out->m[2][2] = rotation.m[2][2] * scale;
}

void GolOrientedEntity::mirrorY() {
    Vec3f row0;
    Vec3f row2;

    row0.x = rotation.m[0][0];
    row0.y = -rotation.m[0][1];
    row0.z = rotation.m[0][2];
    row2.x = rotation.m[2][0];
    row2.y = -rotation.m[2][1];
    row2.z = rotation.m[2][2];
    translation.y = -translation.y;

    setOrientation(&row0, &row2);
}
