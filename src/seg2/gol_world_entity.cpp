#include "common.h"
#include "types/gol_world_entity.h"
#include "src/main/gdb_vertex_array.h"

s32 GolWorldEntity::isTranslucent() {
    return 0;
}

void GolWorldEntity::restoreColors() {
}

void GolWorldEntity::adjustColors(void*) {
}

void GolWorldEntity::setRotation(Mat3f* mat) {
}

inline void GolWorldEntity::getVelocity(Vec3f* out) {
    out->x = vel.x;
    out->y = vel.y;
    out->z = vel.z;
}

inline void GolWorldEntity::setVelocity(Vec3f* v) {
    vel.x = v->x;
    vel.y = v->y;
    vel.z = v->z;
}

inline f32 GolWorldEntity::getMinX() {
    if (halfExtent < 0.0f) {
        computeBounds();
    }
    return minBound;
}

inline f32 GolWorldEntity::getMaxX() {
    if (halfExtent < 0.0f) {
        computeBounds();
    }
    return maxBound;
}

inline GolWorldEntity::GolWorldEntity() {
    pos.x = 0;
    pos.y = 0;
    pos.z = 0;
    vel.x = 0;
    vel.y = 0;
    vel.z = 0;
    halfExtent = 0;
    minBound = 0;
    maxBound = 0;
    target.x = 0;
    target.y = 0;
    target.z = 0;
}

inline void GolWorldEntity::update(s32 steps) {
    if (halfExtent < 0.0f) {
        computeBounds();
    }
    Vec3f* v = &vel;
    f32 dt = (f32)steps;
    Vec3f delta;
    delta.x = v->x * dt;
    delta.y = v->y * dt;
    delta.z = v->z * dt;
    pos.x += delta.x;
    pos.y += delta.y;
    pos.z += delta.z;
    minBound = pos.x - halfExtent;
    maxBound = pos.x + halfExtent;
}

inline void GolWorldEntity::integrate(f32 dt) {
    if (halfExtent < 0.0f) {
        computeBounds();
    }
    Vec3f* v = &vel;
    Vec3f delta;
    delta.x = v->x * dt;
    delta.y = v->y * dt;
    delta.z = v->z * dt;
    pos.x += delta.x;
    pos.y += delta.y;
    pos.z += delta.z;
    minBound = pos.x - halfExtent;
    maxBound = pos.x + halfExtent;
}

inline void GolWorldEntity::testFrustum(FrustumData* frustum, GolWorldEntity_FrustumResult* out) {
    if (halfExtent < 0.0f) {
        computeBounds();
    }
    out->pad = 0;
    out->result = Frustum_TestSphere(frustum, &pos, halfExtent);
}

inline f32 GolWorldEntity::distanceSq(Vec3f* point) {
    if (halfExtent < 0.0f) {
        computeBounds();
    }
    f32 dx = point->x - pos.x;
    f32 dy = point->y - pos.y;
    f32 dz = point->z - pos.z;
    return dx * dx + dy * dy + dz * dz;
}

inline s32 GolWorldEntity::overlaps(GolWorldEntity* other) {
    if (halfExtent < 0.0f) {
        computeBounds();
    }
    if (other->halfExtent < 0.0f) {
        other->computeBounds();
    }
    f32 dx = other->pos.x - pos.x;
    f32 dy = other->pos.y - pos.y;
    f32 dz = other->pos.z - pos.z;
    f32 distSq = dx * dx + dy * dy + dz * dz;
    if (distSq == 9.999999934e+36f) {
        return 0;
    }
    f32 radSum = halfExtent + other->halfExtent;
    if (distSq < radSum * radSum) {
        return 1;
    }
    return 0;
}

inline void GolWorldEntity::getPosition(Vec3f* out) {
    out->x = pos.x;
    out->y = pos.y;
    out->z = pos.z;
}

inline void GolWorldEntity::setPosition(Vec3f* v) {
    placeAt(v);
}

inline void GolWorldEntity::getCenter(Vec3f* out) {
    if (halfExtent < 0.0f) {
        computeBounds();
    }
    out->x = pos.x;
    out->y = pos.y;
    out->z = pos.z;
}

inline void GolWorldEntity::computeBounds() {
    halfExtent = 0;
    f32 zero = halfExtent;
    pos.z = zero;
    pos.y = zero;
    pos.x = zero;
}

inline f32 GolWorldEntity::getRadius() {
    if (halfExtent < 0.0f) {
        computeBounds();
    }
    return halfExtent;
}

inline void GolWorldEntity::getTarget(Vec3f* out) {
    out->x = target.x;
    out->y = target.y;
    out->z = target.z;
}

inline void GolWorldEntity::placeAt(Vec3f* v) {
    pos.x = v->x;
    pos.y = v->y;
    pos.z = v->z;
    minBound = pos.x - halfExtent;
    maxBound = pos.x + halfExtent;
}

inline void GolWorldEntity::setRadius(f32 halfExtent) {
    this->halfExtent = halfExtent;
    minBound = pos.x - halfExtent;
    maxBound = pos.x + halfExtent;
}

inline void GolWorldEntity::setTarget(Vec3f* v) {
    target.x = v->x;
    target.y = v->y;
    target.z = v->z;
}

inline void GolWorldEntity::draw(GolRenderDevice*) {
}

inline void GolWorldEntity::localToWorld(Vec3f* a, Vec3f* out) {
    out->x = a->x + pos.x;
    out->y = a->y + pos.y;
    out->z = a->z + pos.z;
}

inline void GolWorldEntity::worldToLocal(Vec3f* a, Vec3f* out) {
    out->x = a->x - pos.x;
    out->y = a->y - pos.y;
    out->z = a->z - pos.z;
}

inline void GolWorldEntity::localToWorldDir(Vec3f* src, Vec3f* dst) {
    *dst = *src;
}

inline void GolWorldEntity::worldToLocalDir(Vec3f* src, Vec3f* dst) {
    *dst = *src;
}

inline void GolWorldEntity::setOrientation(Vec3f* dir, Vec3f* up) {
}

inline void GolWorldEntity::getAxes(Vec3f* a, Vec3f* b) {
    a->y = 0;
    a->z = 0;
    a->x = 1.0f;
    b->x = 0;
    b->y = 0;
    b->z = 1.0f;
}

inline void GolWorldEntity::getRotation(Mat3f* out) {
    out->m[0][1] = 0;
    out->m[0][2] = 0;
    out->m[1][0] = 0;
    out->m[1][2] = 0;
    out->m[2][0] = 0;
    out->m[2][1] = 0;
    out->m[0][0] = 1.0f;
    out->m[1][1] = 1.0f;
    out->m[2][2] = 1.0f;
}
