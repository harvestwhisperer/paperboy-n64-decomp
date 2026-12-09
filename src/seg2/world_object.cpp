#include "common.h"
#include "types/world_object.h"
#include "types/track_obj.h"
#include "types/gol_model_entity.h"
#include "src/seg2/world_object.h"
#include "src/main/math.h"
#include "types/scene/n64_skeleton.h"

// TRUE if all three components are 0.
static inline s32 vec3_isZero(Vec3f* v) {
    s32 zero = FALSE;
    if (v->x == 0.0f && v->y == 0.0f && v->z == 0.0f) {
        zero = TRUE;
    }
    return zero;
}

// Whether this object meets `other`: their bounding spheres, then their boxes (an object
// without extents always meets), then vfunc9 of whichever has a BBB file. `normal` points
// from this object to the other.
s32 WorldObject::collide(WorldObject* other, f32* depth, Vec3f* normal, Vec3f* point, s32 useZ) {
    OrientedBox box;
    OrientedBox otherBox;
    Vec3f pos;
    Vec3f extent;
    Mat3f axes;
    GolModelEntity* entity = obj->entity;
    GolModelEntity* otherEntity = other->obj->entity;
    s32 hit;

    if (!entity->overlaps(otherEntity)) {
        return 0;
    }
    obj->getPos(&pos);
    obj->getExtents(&extent);
    if (vec3_isZero(&extent)) {
        return 1;
    }
    entity->getRotation(&axes);
    Obb_Make(&box, &pos, &extent, &axes);
    other->obj->getPos(&pos);
    other->obj->getExtents(&extent);
    if (vec3_isZero(&extent)) {
        return 1;
    }
    otherEntity->getRotation(&axes);
    Obb_Make(&otherBox, &pos, &extent, &axes);
    if (!Obb_Intersect(&box, &otherBox, depth, normal, point, useZ)) {
        return 0;
    }
    if (obj->bbb != NULL) {
        return collideParts(other, depth, normal, *point, useZ);
    }
    if (other->obj->bbb != NULL) {
        hit = other->collideParts(this, depth, normal, *point, useZ);
        normal->x = -normal->x;
        normal->y = -normal->y;
        normal->z = -normal->z;
        return hit;
    }
    return 1;
}

#ifdef NON_MATCHING
// The finer test of an object with a BBB file: one box per skeleton part (its bounds in the
// BBB data, posed by the part's transform) against `other`'s box.
s32 WorldObject::collideParts(WorldObject* other, f32* depth, Vec3f* normal, Vec3f point, s32 useZ) {  // differs: unverified draft
    f32 root[12];
    f32 part[12];
    OrientedBox partBox;
    OrientedBox otherBox;
    Vec3f center;
    Vec3f extent;
    Mat3f axes;
    GolModelEntity* entity = obj->entity;
    N64Skeleton* skeleton = (N64Skeleton*)obj->skeleton;
    TrackObj* otherObj;
    f32 scale;
    u32 i;

    entity->poseSkeleton(0);
    scale = entity->scale * entity->anim[0]->scale;
    root[0] = entity->rotation.m[0][0];
    root[1] = entity->rotation.m[0][1];
    root[2] = entity->rotation.m[0][2];
    root[3] = entity->rotation.m[1][0];
    root[4] = entity->rotation.m[1][1];
    root[5] = entity->rotation.m[1][2];
    root[6] = entity->rotation.m[2][0];
    root[7] = entity->rotation.m[2][1];
    root[8] = entity->rotation.m[2][2];
    root[9] = entity->translation.x;
    root[10] = entity->translation.y;
    root[11] = entity->translation.z;
    for (i = 0; i < 9; i++) {
        root[i] *= scale;
    }
    skeleton->poseAffine(root);

    otherObj = other->obj;
    scale = entity->scale * entity->anim[0]->scale;
    otherObj->getPos(&center);
    otherObj->getExtents(&extent);
    otherObj->entity->getRotation(&axes);
    Obb_Make(&otherBox, &center, &extent, &axes);

    for (i = 0; i < skeleton->count; i++) {
        Vec3f* bounds = (Vec3f*)((u8*)obj->bbb + i * 0x18); // min, max
        f32 s;
        f32 inv;

        skeleton->getNodeMatrix(i, part);
        extent.x = (bounds[1].x - bounds[0].x) * 0.5f;
        extent.y = (bounds[1].y - bounds[0].y) * 0.5f;
        extent.z = (bounds[1].z - bounds[0].z) * 0.5f;
        center.x = (bounds[1].x + bounds[0].x) * 0.5f;
        center.y = (bounds[1].y + bounds[0].y) * 0.5f;
        center.z = (bounds[1].z + bounds[0].z) * 0.5f;
        s = obj->entity->scale * obj->entity->anim[0]->scale;
        extent.x *= s;
        extent.y *= s;
        extent.z *= s;
        {
            Vec3f c = center;
            center.x = c.x * part[0] + c.y * part[3] + c.z * part[6] + part[9];
            center.y = c.x * part[1] + c.y * part[4] + c.z * part[7] + part[10];
            center.z = c.x * part[2] + c.y * part[5] + c.z * part[8] + part[11];
        }
        inv = 1.0f / scale;
        axes.m[0][0] = part[0] * inv;
        axes.m[1][0] = part[3] * inv;
        axes.m[2][0] = part[6] * inv;
        axes.m[0][1] = part[1] * inv;
        axes.m[1][1] = part[4] * inv;
        axes.m[2][1] = part[7] * inv;
        axes.m[0][2] = part[2] * inv;
        axes.m[1][2] = part[5] * inv;
        axes.m[2][2] = part[8] * inv;
        Obb_Make(&partBox, &center, &extent, &axes);
        if (Obb_Intersect(&partBox, &otherBox, depth, normal, &point, useZ)) {
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("src/seg2/world_object", collideParts__11WorldObjectP11WorldObjectPfP5Vec3fG5Vec3fl);
#endif

#ifdef NON_MATCHING
static inline f32 absf(f32 x) {
    if (x < 0.0f) {
        x = -x;
    }
    return x;
}

// Whether two oriented boxes overlap (the separating-axis test on the 15 axes). On a hit,
// *depth is the smallest overlap along a face axis (the third axes only count with useZ),
// `normal` that axis turned from a towards b, and `point` the midpoint of the centres.
s32 Obb_Intersect(OrientedBox* a, OrientedBox* b, f32* depth, Vec3f* normal, Vec3f* point, s32 useZ) {  // differs: unverified draft
    Vec3f t;      // b's centre in a's frame
    Vec3f be;     // b's extents
    f32 r[9];     // b's axes in a's frame
    f32 abs_r[9]; // |r| + epsilon
    Vec3f d;
    f32 ra;
    f32 rb;
    f32 dist;
    f32 overlap;
    f32 minOverlap;
    s32 axis;

    d.x = b->center.x - a->center.x;
    d.y = b->center.y - a->center.y;
    d.z = b->center.z - a->center.z;
    point->x = a->center.x + b->center.x;
    point->y = a->center.y + b->center.y;
    point->z = a->center.z + b->center.z;
    point->x *= 0.5f;
    point->y *= 0.5f;
    point->z *= 0.5f;
    t.x = b->center.x - a->center.x;
    t.y = b->center.y - a->center.y;
    t.z = b->center.z - a->center.z;
    vec3_mul_mat3(t, a->axes.m[0], &t.x);
    mat3_mul_transpose(b->axes.m[0], a->axes.m[0], r);
    be = b->extent;
    abs_r[0] = absf(r[0]) + 1.525878906e-05f;
    abs_r[1] = absf(r[1]) + 1.525878906e-05f;
    abs_r[2] = absf(r[2]) + 1.525878906e-05f;
    abs_r[3] = absf(r[3]) + 1.525878906e-05f;
    abs_r[4] = absf(r[4]) + 1.525878906e-05f;
    abs_r[5] = absf(r[5]) + 1.525878906e-05f;
    abs_r[6] = absf(r[6]) + 1.525878906e-05f;
    abs_r[7] = absf(r[7]) + 1.525878906e-05f;
    abs_r[8] = absf(r[8]) + 1.525878906e-05f;
    normal->z = 0.0f;
    normal->y = 0.0f;
    normal->x = 0.0f;
    *depth = -1.0f;

    // a's axes
    dist = absf(t.x);
    ra = a->extent.x + be.x * abs_r[0] + be.y * abs_r[3] + be.z * abs_r[6];
    if (ra < dist) {
        return 0;
    }
    minOverlap = ra - dist;
    axis = 0;
    dist = absf(t.y);
    ra = a->extent.y + be.x * abs_r[1] + be.y * abs_r[4] + be.z * abs_r[7];
    if (ra < dist) {
        return 0;
    }
    overlap = ra - dist;
    if (overlap < minOverlap) {
        minOverlap = overlap;
        axis = 1;
    }
    dist = absf(t.z);
    ra = a->extent.z + be.x * abs_r[2] + be.y * abs_r[5] + be.z * abs_r[8];
    if (ra < dist) {
        return 0;
    }
    overlap = ra - dist;
    if (overlap < minOverlap && useZ) {
        minOverlap = overlap;
        axis = 2;
    }

    // b's axes
    dist = absf(t.x * r[0] + t.y * r[1] + t.z * r[2]);
    rb = be.x + a->extent.x * abs_r[0] + a->extent.y * abs_r[1] + a->extent.z * abs_r[2];
    if (rb < dist) {
        return 0;
    }
    overlap = rb - dist;
    if (overlap < minOverlap) {
        minOverlap = overlap;
        axis = 3;
    }
    dist = absf(t.x * r[3] + t.y * r[4] + t.z * r[5]);
    rb = be.y + a->extent.x * abs_r[3] + a->extent.y * abs_r[4] + a->extent.z * abs_r[5];
    if (rb < dist) {
        return 0;
    }
    overlap = rb - dist;
    if (overlap < minOverlap) {
        minOverlap = overlap;
        axis = 4;
    }
    dist = absf(t.x * r[6] + t.y * r[7] + t.z * r[8]);
    rb = be.z + a->extent.x * abs_r[6] + a->extent.y * abs_r[7] + a->extent.z * abs_r[8];
    if (rb < dist) {
        return 0;
    }
    overlap = rb - dist;
    if (overlap < minOverlap && useZ) {
        minOverlap = overlap;
        axis = 5;
    }

    // the edge pairs
    if (a->extent.y * abs_r[2] + a->extent.z * abs_r[1] + be.y * abs_r[6] + be.z * abs_r[3] < absf(t.z * r[1] - t.y * r[2])) {
        return 0;
    }
    if (a->extent.y * abs_r[5] + a->extent.z * abs_r[4] + be.x * abs_r[6] + be.z * abs_r[0] < absf(t.z * r[4] - t.y * r[5])) {
        return 0;
    }
    if (a->extent.y * abs_r[8] + a->extent.z * abs_r[7] + be.x * abs_r[3] + be.y * abs_r[0] < absf(t.z * r[7] - t.y * r[8])) {
        return 0;
    }
    if (a->extent.x * abs_r[2] + a->extent.z * abs_r[0] + be.y * abs_r[7] + be.z * abs_r[4] < absf(t.x * r[2] - t.z * r[0])) {
        return 0;
    }
    if (a->extent.x * abs_r[5] + a->extent.z * abs_r[3] + be.x * abs_r[7] + be.z * abs_r[1] < absf(t.x * r[5] - t.z * r[3])) {
        return 0;
    }
    if (a->extent.x * abs_r[8] + a->extent.z * abs_r[6] + be.x * abs_r[4] + be.y * abs_r[1] < absf(t.x * r[8] - t.z * r[6])) {
        return 0;
    }
    if (a->extent.x * abs_r[1] + a->extent.y * abs_r[0] + be.y * abs_r[8] + be.z * abs_r[5] < absf(t.y * r[0] - t.x * r[1])) {
        return 0;
    }
    if (a->extent.x * abs_r[4] + a->extent.y * abs_r[3] + be.x * abs_r[8] + be.z * abs_r[2] < absf(t.y * r[3] - t.x * r[4])) {
        return 0;
    }
    if (a->extent.x * abs_r[7] + a->extent.y * abs_r[6] + be.x * abs_r[5] + be.y * abs_r[2] < absf(t.y * r[6] - t.x * r[7])) {
        return 0;
    }

    *depth = minOverlap;
    switch (axis) {
        case 0:
            normal->x = a->axes.m[0][0];
            normal->y = a->axes.m[0][1];
            normal->z = a->axes.m[0][2];
            break;
        case 1:
            normal->x = a->axes.m[1][0];
            normal->y = a->axes.m[1][1];
            normal->z = a->axes.m[1][2];
            break;
        case 2:
            normal->x = a->axes.m[2][0];
            normal->y = a->axes.m[2][1];
            normal->z = a->axes.m[2][2];
            break;
        case 3:
            normal->x = b->axes.m[0][0];
            normal->y = b->axes.m[0][1];
            normal->z = b->axes.m[0][2];
            break;
        case 4:
            normal->x = b->axes.m[1][0];
            normal->y = b->axes.m[1][1];
            normal->z = b->axes.m[1][2];
            break;
        case 5:
            normal->x = b->axes.m[2][0];
            normal->y = b->axes.m[2][1];
            normal->z = b->axes.m[2][2];
            break;
    }
    if (normal->x * d.x + normal->y * d.y + normal->z * d.z < 0.0f) {
        normal->x = -normal->x;
        normal->y = -normal->y;
        normal->z = -normal->z;
    }
    return 1;
}
#else
INCLUDE_ASM("src/seg2/world_object", Obb_Intersect);
#endif

void Obb_Make(OrientedBox* box, Vec3f* center, Vec3f* extent, Mat3f* axes) {
    box->center = *center;
    box->extent = *extent;
    box->axes.m[0][0] = axes->m[0][0];
    box->axes.m[0][1] = axes->m[0][1];
    box->axes.m[0][2] = axes->m[0][2];
    box->axes.m[1][0] = axes->m[1][0];
    box->axes.m[1][1] = axes->m[1][1];
    box->axes.m[1][2] = axes->m[1][2];
    box->axes.m[2][0] = axes->m[2][0];
    box->axes.m[2][1] = axes->m[2][1];
    box->axes.m[2][2] = axes->m[2][2];
}

s32 WorldObject::collideSphere(GolWorldEntity* other, f32* depth, Vec3f* normal, Vec3f* point) {
    return obj->entity->overlaps(other);
}

// Sets the material table every object's entity draws with.
void WorldObject::setMaterialTable(void* materials) {
    GolModelEntity* shown = obj->entity;
    s32 i;

    if (shown != NULL) {
        shown->overrideAnim[0] = (GolModelBase*)materials;
    }
    for (i = 0; i < 2; i++) {
        TrackObj* o = objs[i];
        if (o != NULL && o->entity != NULL && o->entity != shown) {
            o->entity->overrideAnim[0] = (GolModelBase*)materials;
        }
    }
}

// Shows objs[index] in place of the current object, at its place and orientation.
void WorldObject::showPart(s32 index) {
    Vec3f pos;
    Vec3f dir;
    Vec3f up;
    GolModelEntity* entity = obj->entity;

    if (entity != NULL) {
        entity->getPosition(&pos);
        entity->getAxes(&dir, &up);
    }
    if (objs[index] != NULL) {
        obj = objs[index];
        entity = obj->entity;
        if (entity != NULL) {
            entity->setPosition(&pos);
            entity->setOrientation(&dir, &up);
        }
    }
}

s32 WorldObject::draw() {
    return Visual::draw();
}

s32 WorldObject::update(s32 steps) {
    obj->update(steps);
    return Visual::update(steps);
}

void WorldObject::release() {
    Visual::release();
}

s32 WorldObject::load(ObjectDesc* desc, u8 variant, s32 binary) {
    this->desc = desc;
    this->variant = variant;
    cur = 0;
    Visual::init();
    return 0;
}

WorldObject::~WorldObject() {
}

WorldObject::WorldObject() {
    for (s32 i = 1; i >= 0; i--) {
        objs[i] = NULL;
    }
}

s32 WorldObject::isAnimated() {
    return 0;
}

