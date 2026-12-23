#include "common.h"
#include "types/bbb_record.h"
#include "types/world_object.h"
#include "types/track_obj.h"
#include "types/gol_model_entity.h"
#include "src/seg2/world_object.h"
#include "src/main/math.h"
#include "types/gol_skeleton_base.h"

s32 WorldObject::isAnimated() {
    return 0;
}

WorldObject::WorldObject() {
    for (s32 i = 1; i >= 0; i--) {
        objs[i] = NULL;
    }
}

WorldObject::~WorldObject() {
}

s32 WorldObject::load(ObjectDesc* desc, u8 variant, s32 binary) {
    this->desc = desc;
    this->variant = variant;
    cur = 0;
    Visual::init();
    return 0;
}

void WorldObject::release() {
    Visual::release();
}

s32 WorldObject::update(s32 steps) {
    obj->update(steps);
    return Visual::update(steps);
}

s32 WorldObject::draw() {
    return Visual::draw();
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

// TRUE if all three components are 0.
static inline s32 vec3_isZero(Vec3f* v) {
    s32 zero = FALSE;
    if (v->x == 0.0f && v->y == 0.0f && v->z == 0.0f) {
        zero = TRUE;
    }
    return zero;
}

// Whether this object meets `other`: their bounding spheres, then their boxes (an object
// without extents always meets), then collideParts of whichever has a BBB file. `normal` points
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

static inline f32 modelScale(GolModelEntity* e) {
    return e->models[0]->scale;
}

// The entity's placement as an affine matrix, the axes times `scale`.
static inline void getAffine(GolModelEntity* e, f32 (*m)[3], f32 scale) {
    m[0][0] = e->rotation.m[0][0];
    m[1][0] = e->rotation.m[1][0];
    m[2][0] = e->rotation.m[2][0];
    m[0][1] = e->rotation.m[0][1];
    m[1][1] = e->rotation.m[1][1];
    m[2][1] = e->rotation.m[2][1];
    m[0][2] = e->rotation.m[0][2];
    m[1][2] = e->rotation.m[1][2];
    m[2][2] = e->rotation.m[2][2];
    m[3][0] = e->translation.x;
    m[3][1] = e->translation.y;
    m[3][2] = e->translation.z;
    m[0][0] *= scale;
    m[1][0] *= scale;
    m[2][0] *= scale;
    m[0][1] *= scale;
    m[1][1] *= scale;
    m[2][1] *= scale;
    m[0][2] *= scale;
    m[1][2] *= scale;
    m[2][2] *= scale;
}

// `v` turned by the axes of `m`.
static inline void rotate(Vec3f v, f32 (*m)[3], Vec3f* out) {
    out->x = v.x * m[0][0] + v.y * m[1][0] + v.z * m[2][0];
    out->y = v.x * m[0][1] + v.y * m[1][1] + v.z * m[2][1];
    out->z = v.x * m[0][2] + v.y * m[1][2] + v.z * m[2][2];
}

// The point `p` of the frame `m`.
static inline void transformPoint(Vec3f p, f32 (*m)[3], Vec3f* out) {
    rotate(p, m, out);
    out->x += m[3][0];
    out->y += m[3][1];
    out->z += m[3][2];
}

// The axes of `m` times `scale`.
static inline void getAxes(f32 (*m)[3], f32 scale, Mat3f* axes) {
    axes->m[0][0] = m[0][0] * scale;
    axes->m[1][0] = m[1][0] * scale;
    axes->m[2][0] = m[2][0] * scale;
    axes->m[0][1] = m[0][1] * scale;
    axes->m[1][1] = m[1][1] * scale;
    axes->m[2][1] = m[2][1] * scale;
    axes->m[0][2] = m[0][2] * scale;
    axes->m[1][2] = m[1][2] * scale;
    axes->m[2][2] = m[2][2] * scale;
}

// The finer test of an object with a BBB file: one box per skeleton part (its bounds in the
// BBB data, posed by the part's transform) against `other`'s box.
s32 WorldObject::collideParts(WorldObject* other, f32* depth, Vec3f* normal, Vec3f point, s32 useZ) {
    f32 root[4][3];
    f32 part[4][3];
    OrientedBox partBox;
    OrientedBox otherBox;
    Vec3f center;
    Vec3f extent;
    Mat3f axes;
    GolModelEntity* entity = obj->entity;

    entity->poseSkeleton(0);
    getAffine(entity, root, entity->scale * entity->models[0]->scale);
    GolSkeletonBase* skeleton = obj->skeleton;
    skeleton->poseAffine(&root[0][0]);
    f32 scale = entity->scale * modelScale(entity);

    TrackObj* otherObj = other->obj;
    otherObj->getPos(&center);
    otherObj->getExtents(&extent);
    otherObj->entity->getRotation(&axes);
    Obb_Make(&otherBox, &center, &extent, &axes);

    for (u32 i = 0; i < (u32)skeleton->count; i++) {
        Vec3f pos;

        skeleton->getNodeMatrix(i, &part[0][0]);
        BbbRecord* bounds = &obj->bbb[i];
        extent.x = (bounds->max.x - bounds->min.x) * 0.5f;
        extent.y = (bounds->max.y - bounds->min.y) * 0.5f;
        extent.z = (bounds->max.z - bounds->min.z) * 0.5f;
        center.x = (bounds->max.x + bounds->min.x) * 0.5f;
        center.y = (bounds->max.y + bounds->min.y) * 0.5f;
        center.z = (bounds->max.z + bounds->min.z) * 0.5f;
        f32 s = obj->entity->scale * modelScale(obj->entity);
        extent.x *= s;
        extent.y *= s;
        extent.z *= s;
        transformPoint(center, part, &pos);
        getAxes(part, 1.0f / scale, &axes);
        Obb_Make(&partBox, &pos, &extent, &axes);
        if (Obb_Intersect(&partBox, &otherBox, depth, normal, &point, useZ)) {
            return 1;
        }
    }
    return 0;
}

// |x|.
static inline f32 absf(f32 x) {
    if (x < 0.0f) {
        return -x;
    }
    return x;
}

static inline void vec3_sub(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void vec3_add(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void vec3_scaleBy(Vec3f* v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

// Whether boxes that reach `reach` along an axis leave a gap there.
static inline s32 isApart(f32 dist, f32 reach) {
    return reach < dist;
}

// Whether two oriented boxes overlap (the separating-axis test on the 15 axes). On a hit,
// *depth is the smallest overlap along a face axis (the third axes only count with useZ),
// `normal` that axis turned from a towards b, and `point` the midpoint of the centres.
// The reach along a's third axis takes the last row of abs_r, where the other two take columns.
s32 Obb_Intersect(OrientedBox* a, OrientedBox* b, f32* depth, Vec3f* normal, Vec3f* point, s32 useZ) {
    Vec3f t;      // from a's centre to b's, in a's frame
    Vec3f be;     // b's extents
    f32 r[9];     // b's axes in a's frame
    f32 abs_r[9]; // |r| + epsilon
    Vec3f d;
    f32 reach;
    f32 dist;
    f32 overlap;
    f32 minOverlap;
    s32 axis;

    vec3_sub(&d, &b->center, &a->center);
    vec3_add(point, &a->center, &b->center);
    vec3_scaleBy(point, 0.5f);
    vec3_sub(&t, &b->center, &a->center);
    {
        Vec3f v = t;
        vec3_mul_mat3(v, a->axes.m[0], &t.x);
    }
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
    minOverlap = -1.0f;
    normal->x = normal->y = normal->z = 0.0f;
    *depth = minOverlap;

    // a's axes
    {
        f32 gap = absf(t.x);
        reach = a->extent.x + be.x * abs_r[0] + be.y * abs_r[3] + be.z * abs_r[6];
        overlap = gap;
        if (isApart(overlap, reach)) {
            return 0;
        }
        minOverlap = reach - overlap;
    }
    axis = 0;
    {
        f32 gap = absf(t.y);
        reach = a->extent.y + be.x * abs_r[1] + be.y * abs_r[4] + be.z * abs_r[7];
        overlap = gap;
        if (isApart(overlap, reach)) {
            return 0;
        }
        overlap = reach - overlap;
    }
    if (overlap < minOverlap) {
        minOverlap = overlap;
        axis = 1;
    }
    {
        f32 gap = absf(t.z);
        reach = a->extent.z + be.x * abs_r[6] + be.y * abs_r[7] + be.z * abs_r[8];
        overlap = gap;
        if (isApart(overlap, reach)) {
            return 0;
        }
        overlap = reach - overlap;
    }
    if (overlap < minOverlap && useZ) {
        minOverlap = overlap;
        axis = 2;
    }

    // b's axes
    {
        f32 gap = absf(t.x * r[0] + t.y * r[1] + t.z * r[2]);
        reach = be.x + a->extent.x * abs_r[0] + a->extent.y * abs_r[1] + a->extent.z * abs_r[2];
        overlap = gap;
        if (isApart(overlap, reach)) {
            return 0;
        }
        overlap = reach - overlap;
    }
    if (overlap < minOverlap) {
        minOverlap = overlap;
        axis = 3;
    }
    {
        f32 gap = absf(t.x * r[3] + t.y * r[4] + t.z * r[5]);
        reach = be.y + a->extent.x * abs_r[3] + a->extent.y * abs_r[4] + a->extent.z * abs_r[5];
        overlap = gap;
        if (isApart(overlap, reach)) {
            return 0;
        }
        overlap = reach - overlap;
    }
    if (overlap < minOverlap) {
        minOverlap = overlap;
        axis = 4;
    }
    {
        f32 gap = absf(t.x * r[6] + t.y * r[7] + t.z * r[8]);
        reach = be.z + a->extent.x * abs_r[6] + a->extent.y * abs_r[7] + a->extent.z * abs_r[8];
        overlap = gap;
        if (isApart(overlap, reach)) {
            return 0;
        }
        overlap = reach - overlap;
    }
    if (overlap < minOverlap && useZ) {
        minOverlap = overlap;
        axis = 5;
    }

    // the edge pairs
    dist = absf(t.z * r[1] - t.y * r[2]);
    if (a->extent.y * abs_r[2] + a->extent.z * abs_r[1] + be.y * abs_r[6] + be.z * abs_r[3] < dist) {
        return 0;
    }
    dist = absf(t.z * r[4] - t.y * r[5]);
    if (a->extent.y * abs_r[5] + a->extent.z * abs_r[4] + be.x * abs_r[6] + be.z * abs_r[0] < dist) {
        return 0;
    }
    dist = absf(t.z * r[7] - t.y * r[8]);
    if (a->extent.y * abs_r[8] + a->extent.z * abs_r[7] + be.x * abs_r[3] + be.y * abs_r[0] < dist) {
        return 0;
    }
    dist = absf(t.x * r[2] - t.z * r[0]);
    if (a->extent.x * abs_r[2] + a->extent.z * abs_r[0] + be.y * abs_r[7] + be.z * abs_r[4] < dist) {
        return 0;
    }
    dist = absf(t.x * r[5] - t.z * r[3]);
    if (a->extent.x * abs_r[5] + a->extent.z * abs_r[3] + be.x * abs_r[7] + be.z * abs_r[1] < dist) {
        return 0;
    }
    dist = absf(t.x * r[8] - t.z * r[6]);
    if (a->extent.x * abs_r[8] + a->extent.z * abs_r[6] + be.x * abs_r[4] + be.y * abs_r[1] < dist) {
        return 0;
    }
    dist = absf(t.y * r[0] - t.x * r[1]);
    if (a->extent.x * abs_r[1] + a->extent.y * abs_r[0] + be.y * abs_r[8] + be.z * abs_r[5] < dist) {
        return 0;
    }
    dist = absf(t.y * r[3] - t.x * r[4]);
    if (a->extent.x * abs_r[4] + a->extent.y * abs_r[3] + be.x * abs_r[8] + be.z * abs_r[2] < dist) {
        return 0;
    }
    dist = absf(t.y * r[6] - t.x * r[7]);
    if (a->extent.x * abs_r[7] + a->extent.y * abs_r[6] + be.x * abs_r[5] + be.y * abs_r[2] < dist) {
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

// Sets the material table every object's entity draws with.
void WorldObject::setMaterialTable(void* materials) {
    GolModelEntity* shown = obj->entity;
    s32 i;

    if (shown != NULL) {
        shown->overrideModels[0] = (GolModelMaterialTable*)materials;
    }
    for (i = 0; i < 2; i++) {
        TrackObj* o = objs[i];
        if (o != NULL && o->entity != NULL && o->entity != shown) {
            o->entity->overrideModels[0] = (GolModelMaterialTable*)materials;
        }
    }
}

s32 WorldObject::collideSphere(GolWorldEntity* other, f32* depth, Vec3f* normal, Vec3f* point) {
    return obj->entity->overlaps(other);
}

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
