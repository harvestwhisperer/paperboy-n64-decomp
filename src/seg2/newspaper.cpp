#include "common.h"
#include "ultra_gu.h"
#include "types/newspaper.h"
#include "types/collision_manager.h"
#include "src/seg2/collision_manager.h"

static inline f32 vec3_dist(Vec3f* a, Vec3f* b) {
    f32 dx = a->x - b->x;
    f32 dy;
    f32 dz;

    dx = dx * dx;
    dy = a->y - b->y;
    dy = dy * dy;
    dz = a->z - b->z;
    dz = dz * dz;
    return sqrtf(dx + dy + dz);
}

// How far the object is from its start point (its position as the effect system holds it).
f32 Newspaper::getThrowDistance() {
    Vec3f pos;

    getObjectCenter(&pos);
    gCollisionManager->table.getPosition(this, &pos);
    return vec3_dist(&pos, &start);
}

Newspaper::~Newspaper() {
}

Newspaper::Newspaper() {
}

void Newspaper::release() {
    ScriptedObject::release();
}

void Newspaper::advance(s32 dt) {
    ScriptedObject::advance(dt);
}

void Newspaper::reset() {
    ScriptedObject::reset();
    start.x = 0.0f;
    start.y = 0.0f;
    start.z = 0.0f;
}

void Newspaper::getThrowPos(Vec3f* out) {
    *out = start;
}

void Newspaper::setThrowPos(Vec3f* v) {
    start = *v;
}
