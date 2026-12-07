#include "common.h"
#include "types/world_collision.h"
#include "types/collide_object.h"
#include "types/world_object.h"
#include "types/track_obj.h"
#include "types/gol_bounded_entity.h"
#include "types/gol_material.h"
#include "src/main/math.h"
#include "src/seg2/world_collision.h"

// Moves p's ground point under its position: on the triangle it stood on if it is still above
// it, else along a ray from 8 above to 128 below; returns whether it stands on the ground.
#ifdef NON_MATCHING
s32 WorldCollision::followGround(GroundProbe* p) {  // differs: saved registers shifted by one, frame 8 bytes larger
    Vec3f local;
    Vec3f* pos = &p->pos;
    Vec3f* ground = &p->ground;
    Vec3f saved = *ground;
    Vec3f* prev = &p->prev;
    GolBoundedEntity* geo = world->carried->obj->bounded;
    GolTriangle* tri = &p->tri;

    if (p->onGround) {
        geo->worldToLocal(&p->pos, &local);
        if (tri_contains_point(&local, &tri->v0)) {
            p->ground.x = p->pos.x;
            ground->y = p->pos.y;
            ground->z = -((p->pos.x * tri->normal.x + p->pos.y * tri->normal.y + tri->d) / tri->normal.z);
            p->prev = p->pos;
            return 1;
        }
    }
    Vec3f a = ClearedVec3(pos->x, pos->y, pos->z + 8.0f);
    Vec3f b = ClearedVec3(pos->x, pos->y, pos->z - 128.0f);
    s32 mat = 0;
    if (geo->rayTest(&a, &b, tri, ground, &mat)) {
        if (tri->normal.x == 0.0f && tri->normal.y == 0.0f && tri->normal.z == 0.0f) {
            tri->normal.z = 1.0f;
        }
        p->onGround = 1;
        geo->localToWorld(ground, &local);
        *ground = local;
        p->surface = (GroundSurface*)((GolMaterial*)mat)->unk10;
        local.x = tri->normal.x;
        local.y = tri->normal.y;
        local.z = tri->normal.z;
        geo->localToWorldDir(&local, &p->normal);
    } else {
        if (p->onGround) {
            ground->x = pos->x;
            ground->y = pos->y;
            ground->z = saved.z;
        } else {
            *ground = *pos;
        }
        p->onGround = 0;
    }
    *prev = *pos;
    return p->onGround;
}
#else
INCLUDE_ASM("src/seg2/world_collision", followGround__14WorldCollisionP11GroundProbe);
#endif

// Puts out on the ground under pos: on tri if useTri and pos is above it, else along a ray
// (4 above to 64 below, or 512 both ways if far).
void WorldCollision::snapToGround(Vec3f* pos, GolTriangle* tri, Vec3f* out, s32 useTri, s32 far) {
    GolBoundedEntity* geo = world->carried->obj->bounded;
    Vec3f local;

    if (useTri) {
        if (pos->x == out->x && pos->y == out->y && pos->z == out->z) {
            return;
        }
        geo->worldToLocal(pos, &local);
        if (tri_contains_point(&local, &tri->v0)) {
            out->x = pos->x;
            out->y = pos->y;
            out->z = -((pos->x * tri->normal.x + pos->y * tri->normal.y + tri->d) / tri->normal.z);
            return;
        }
    }
    Vec3f a = ClearedVec3(pos->x, pos->y, pos->z);
    Vec3f b = ClearedVec3(pos->x, pos->y, pos->z);
    if (far) {
        a.z += 512.0f;
        b.z -= 512.0f;
    } else {
        a.z += 4.0f;
        b.z -= 64.0f;
    }
    s32 mat = 0;
    if (!geo->rayTest(&a, &b, tri, out, &mat)) {
        if (tri->normal.x == 0.0f && tri->normal.y == 0.0f && tri->normal.z == 0.0f) {
            tri->normal.z = 1.0f;
        }
        out->x = pos->x;
        out->y = pos->y;
        out->z = pos->z;
        return;
    }
    geo->localToWorld(out, &local);
    *out = local;
}

// Casts a ray from a to b: the hit point, the triangle, its normal (in world space) and the
// hit triangle's material index (unk10); returns whether it hit.
s32 WorldCollision::rayCast(Vec3f* a, Vec3f* b, GolTriangle* tri, Vec3f* hit, Vec3f* normal, s32* index) {
    GolBoundedEntity* geo = world->carried->obj->bounded;
    Vec3f local;
    s32 mat;

    if (geo->rayTest(a, b, tri, hit, &mat)) {
        geo->localToWorld(hit, &local);
        *hit = local;
        if (tri->normal.x == 0.0f && tri->normal.y == 0.0f && tri->normal.z == 0.0f) {
            tri->normal.z = 1.0f;
        }
        normal->x = tri->normal.x;
        normal->y = tri->normal.y;
        normal->z = tri->normal.z;
        geo->localToWorldDir(normal, &local);
        *normal = local;
        if (index != NULL) {
            *index = ((GolMaterial*)mat)->unk10;
        }
        return 1;
    }
    return 0;
}

// Casts a ray from a to b in the geometry's own space.
#ifdef NON_MATCHING
s32 WorldCollision::rayCastLocal(Vec3f* a, Vec3f* b, GolTriangle* tri, Vec3f* hit) {  // differs: the copy of tri is scheduled after the call setup
    s32 r;
    r = world->carried->obj->bounded->rayTest(a, b, tri, hit, NULL);
    if (tri->normal.x == 0.0f && tri->normal.y == 0.0f && tri->normal.z == 0.0f) {
        tri->normal.z = 1.0f;
    }
    return r;
}
#else
INCLUDE_ASM("src/seg2/world_collision", rayCastLocal__14WorldCollisionP5Vec3fT1P11GolTriangleT1);
#endif

void WorldCollision::setWorld(CollideObject* w) {
    world = w;
}

void WorldCollision::onFrame() {
}

void WorldCollision::onReset() {
}

// Lifts pos onto the ground if the ground (searched 4 above to 96 below) is above it.
#ifdef NON_MATCHING
s32 WorldCollision::liftToGround(Vec3f* pos) {  // differs: z + 4 / z - 96 computed before memset
    GolTriangle tri;
    Vec3f hit;
    Vec3f local;
    Vec3f a = ClearedVec3(pos->x, pos->y, pos->z + 4.0f);
    Vec3f b = ClearedVec3(pos->x, pos->y, pos->z - 96.0f);
    GolBoundedEntity* geo = world->carried->obj->bounded;
    s32 mat;

    if (geo->rayTest(&a, &b, &tri, &hit, &mat)) {
        geo->localToWorld(&hit, &local);
        if (pos->z < local.z) {
            pos->z = hit.z;
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("src/seg2/world_collision", liftToGround__14WorldCollisionP5Vec3f);
#endif

static inline void zero(Vec3f* v) {
    v->z = 0.0f;
    v->y = 0.0f;
    v->x = 0.0f;
}

void GroundProbe::reset() {
    surface = NULL;
    zero(&pos);
    zero(&prev);
    zero(&ground);
    normal.x = 0.0f;
    normal.y = 0.0f;
    normal.z = 1.0f;
    zero(&tri.v0);
    zero(&tri.v1);
    zero(&tri.v2);
    tri.normal.x = 0.0f;
    tri.normal.y = 0.0f;
    tri.normal.z = 0.0f;
    tri.d = 0.0f;
    onGround = 0;
}

GroundProbe::GroundProbe() {
    reset();
}

WorldCollision::~WorldCollision() {
    gWorldCollision = NULL;
}

WorldCollision::WorldCollision() {
    gWorldCollision = this;
}
