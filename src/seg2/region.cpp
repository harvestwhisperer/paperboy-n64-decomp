#include "common.h"
#include "types/region.h"
#include "types/game_object.h"
#include "types/world_object.h"
#include "types/track_obj.h"
#include "types/gol_model_entity.h"

static inline void vec3_add(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void vec3_sub(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

Region::Region() {
    pos.x = 0;
    pos.y = 0;
    pos.z = 0;
    parent = NULL;
    flags = 0;
    radius = 1.0f;
}

Region::~Region() {
}

void Region::func_80113968() {
}

void Region::release() {
}

void Region::copyAttached(Region* other) {
    setAttached(other->flags & REGION_ATTACHED);
}

void Region::copy(Region* other) {
    setAttached(other->flags & REGION_ATTACHED);
    radius = other->radius;
    setWorldPos(&other->pos);
}

void Region::setAttached(s32 attached) {
    Vec3f world;

    getWorldPos(&world);
    if (attached) {
        flags |= REGION_ATTACHED;
    } else {
        flags &= ~REGION_ATTACHED;
    }
    setWorldPos(&world);
}

// Attached, the centre is an offset in the frame of the parent's entity.
void Region::getWorldPos(Vec3f* out) {
    if (parent != NULL && (flags & REGION_ATTACHED)) {
        Vec3f rel;
        Vec3f origin;
        parent->obj->obj->entity->localToWorldDir(&pos, &rel);
        origin = parent->pos;
        vec3_add(out, &origin, &rel);
    } else {
        *out = pos;
    }
}

void Region::setWorldPos(Vec3f* world) {
    pos = *world;
    if (parent != NULL && (flags & REGION_ATTACHED)) {
        Vec3f rel;
        Vec3f origin = parent->pos;
        vec3_sub(&rel, world, &origin);
        parent->obj->obj->entity->worldToLocalDir(&rel, &pos);
    } else {
        pos = *world;
    }
}

void Region::attachTo(GameObject* newParent) {
    Vec3f world;

    getWorldPos(&world);
    parent = newParent;
    setWorldPos(&world);
}

s32 Region::contains(Vec3f* point) {
    Vec3f d;
    Vec3f world;

    getWorldPos(&world);
    vec3_sub(&d, point, &world);
    return d.x * d.x + d.y * d.y + d.z * d.z < radius * radius;
}
