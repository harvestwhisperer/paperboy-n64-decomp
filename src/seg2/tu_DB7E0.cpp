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

inline void Region::toWorld(Vec3f* out) {
    if (parent != NULL && (flags & 1)) {
        Vec3f rel;
        Vec3f origin;
        parent->obj->obj->entity->localToWorldDir(&pos, &rel);
        origin = parent->pos;
        vec3_add(out, &origin, &rel);
    } else {
        *out = pos;
    }
}

inline void Region::fromWorld(Vec3f* world) {
    if (parent != NULL && (flags & 1)) {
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

    toWorld(&world);
    parent = newParent;
    pos = world;
    fromWorld(&world);
}

s32 Region::contains(Vec3f* point) {
    Vec3f d;
    Vec3f world;

    toWorld(&world);
    vec3_sub(&d, point, &world);
    return d.x * d.x + d.y * d.y + d.z * d.z < radius * radius;
}

#ifdef NON_MATCHING
void Region::setWorldPos(Vec3f* world) {  // differs: the ROM keeps world in a0 and &rel in a1
    pos = *world;
    fromWorld(world);
}
#else
INCLUDE_ASM("src/seg2/tu_DB7E0", setWorldPos__6RegionP5Vec3f);
#endif

#ifdef NON_MATCHING
void Region::getWorldPos(Vec3f* out) {  // differs: the ROM reads rel.y, rel.z through a register copy of &rel
    toWorld(out);
}
#else
INCLUDE_ASM("src/seg2/tu_DB7E0", getWorldPos__6RegionP5Vec3f);
#endif

void Region::setAttached(s32 attached) {
    Vec3f world;

    getWorldPos(&world);
    if (attached) {
        flags |= 1;
    } else {
        flags &= ~1;
    }
    setWorldPos(&world);
}

void Region::copy(Region* other) {
    setAttached(other->flags & 1);
    radius = other->radius;
    setWorldPos(&other->pos);
}

void Region::copyAttached(Region* other) {
    setAttached(other->flags & 1);
}

void Region::release() {
}

void Region::func_80113968() {
}

Region::~Region() {
}

Region::Region() {
    pos.x = 0;
    pos.y = 0;
    pos.z = 0;
    parent = NULL;
    flags = 0;
    radius = 1.0f;
}

