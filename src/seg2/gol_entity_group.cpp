#include "common.h"
#include "types/gol_entity_group.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"
#include "src/seg2/gol_entity_group.h"
#include "ultra_gu.h"

s32 gEntityGroupHeapId = -1;

inline s32 GolEntityGroup::hasChildren() {
    return children != NULL;
}

inline u32 GolEntityGroup::getCapacity() {
    return capacity;
}

inline s32 GolEntityGroup::getCount() {
    return count;
}

inline GolWorldEntity* GolEntityGroup::getChild(u32 index) {
    return children[index];
}

inline GolEntityGroup::GolEntityGroup() {
    children = NULL;
    capacity = 0;
    invCount = 0.0f;
    count = 0;
    halfExtent = -1.0f;
}

inline GolEntityGroup::~GolEntityGroup() {
    freeChildren();
}

inline void GolEntityGroup::allocChildren(u32 n) {
    if (children != NULL) {
        freeChildren();
    }
    Heap_PushId(gEntityGroupHeapId);
    children = new GolWorldEntity*[n];
    Heap_PopId();
    if (children == NULL) {
        __assert("", 0, 0, 0);
    }
    capacity = n;
    count = 0;
    invCount = 0.0f;
    halfExtent = -1.0f;
}

inline void GolEntityGroup::freeChildren() {
    if (children != NULL) {
        delete[] children;
        children = NULL;
    }
    capacity = 0;
    count = 0;
    invCount = 0.0f;
}

inline void GolEntityGroup::addChild(GolWorldEntity* child) {
    s32 n = count;
    children[n] = child;
    n++;
    count = n;
    invCount = 1.0f / n;
}

inline void GolEntityGroup::draw(GolRenderDevice* dev) {
    u32 i;

    for (i = 0; i < count; i++) {
        children[i]->draw(dev);
    }
}

inline void GolEntityGroup::localToWorld(Vec3f* a, Vec3f* out) {
    children[0]->localToWorld(a, out);
}

inline void GolEntityGroup::worldToLocal(Vec3f* a, Vec3f* out) {
    children[0]->worldToLocal(a, out);
}

inline void GolEntityGroup::localToWorldDir(Vec3f* src, Vec3f* dst) {
    children[0]->localToWorldDir(src, dst);
}

inline void GolEntityGroup::worldToLocalDir(Vec3f* src, Vec3f* dst) {
    children[0]->worldToLocalDir(src, dst);
}

inline void GolEntityGroup::setPosition(Vec3f* v) {
    u32 i;

    for (i = 0; i < count; i++) {
        children[i]->setPosition(v);
    }
    halfExtent = -1.0f;
}

static inline void vec3_scale(Vec3f* v, f32 t, Vec3f* out) {
    out->x = v->x * t;
    out->y = v->y * t;
    out->z = v->z * t;
}

static inline void vec3_add(Vec3f* a, Vec3f* b, Vec3f* out) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline f32 vec3_distance(Vec3f* a, Vec3f* b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

void GolEntityGroup::computeBounds() {
    Vec3f sum;
    Vec3f d;
    Vec3f origin;
    f32 radius;
    u32 i;

    sum.x = sum.y = sum.z = 0.0f;
    children[0]->getCenter(&origin);
    for (i = 0; i < count; i++) {
        children[i]->getCenter(&d);
        d.x -= origin.x;
        d.y -= origin.y;
        d.z -= origin.z;
        vec3_add(&sum, &d, &sum);
    }
    vec3_scale(&sum, invCount, &sum);
    radius = 0.0f;
    for (i = 0; i < count; i++) {
        f32 dist;
        f32 r;
        children[i]->getCenter(&d);
        d.x -= origin.x;
        d.y -= origin.y;
        d.z -= origin.z;
        dist = vec3_distance(&d, &sum);
        r = children[i]->getRadius() + dist;
        if (radius < r) {
            radius = r;
        }
    }
    vec3_add(&sum, &origin, &sum);
    placeAt(&sum);
    setRadius(radius);
}

void GolEntityGroup::update(s32 steps) {
    u32 i;
    Vec3f pos;
    Vec3f d;

    for (i = 0; i < count; i++) {
        children[i]->update(steps);
        children[i]->getPosition(&pos);
        vec3_scale(&vel, steps, &d);
        vec3_add(&pos, &d, &pos);
        children[i]->setPosition(&pos);
    }
    halfExtent = -1.0f;
}

void EntityGroup_SetHeapId(s32 heapId) {
    gEntityGroupHeapId = heapId;
}

void GolEntityGroup::restoreColors() {
    u32 i;

    for (i = 0; i < count; i++) {
        children[i]->restoreColors();
    }
}

void GolEntityGroup::adjustColors(void* arg) {
    u32 i;

    for (i = 0; i < count; i++) {
        children[i]->adjustColors(arg);
    }
}

void GolEntityGroup::getRotation(Mat3f* out) {
    children[0]->getRotation(out);
}

void GolEntityGroup::setRotation(Mat3f* mat) {
    u32 i;

    for (i = 0; i < count; i++) {
        children[i]->setRotation(mat);
    }
}

void GolEntityGroup::getAxes(Vec3f* scale, Vec3f* translation) {
    children[0]->getAxes(scale, translation);
}

void GolEntityGroup::setOrientation(Vec3f* dir, Vec3f* up) {
    u32 i;

    for (i = 0; i < count; i++) {
        children[i]->setOrientation(dir, up);
    }
}

void GolEntityGroup::getPosition(Vec3f* out) {
    children[0]->getPosition(out);
}
