#include "common.h"
#include "types/animation_motion.h"
#include "types/scripted_object.h"
#include "types/world_object.h"
#include "types/track_obj.h"
#include "types/gol_animated_entity.h"
#include "types/gol_model_base.h"
#include "src/main/math.h"
#include "src/seg2/world_collision.h"
#include "types/game_object.h"
#include "ultra_gu.h"
#include "ids/tokens/obb.h"

static inline void vec3_add(Vec3f* v, Vec3f* d) {
    v->x += d->x;
    v->y += d->y;
    v->z += d->z;
}

static inline void vec3_sub(Vec3f* v, Vec3f* d) {
    v->x -= d->x;
    v->y -= d->y;
    v->z -= d->z;
}

static inline void vec3_scale(Vec3f* v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void vec3_scaleTo(Vec3f* out, Vec3f* v, f32 s) {
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static inline void vec3_sum(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline f32 vec3_dot(Vec3f* a, Vec3f* b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void vec3_diff(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline f32 vec3_length(Vec3f* v) {
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

// Puts v's part along `normal` into out, the unit normal into n.
static inline void vec3_project(Vec3f* out, Vec3f* v, Vec3f* normal, Vec3f* n) {
    vec3_normalize(normal, n);
    vec3_scaleTo(out, n, vec3_dot(v, n));
}

AnimationMotion::AnimationMotion() {
    kind = OBB_MS_Animation;
    obj = NULL;
}

AnimationMotion::~AnimationMotion() {
}

// Falls under gravity and follows the ground: on ground flat enough (normal within 60
// degrees of the vertical) it moves along its animation's velocity turned to the world, the
// facing flattened onto the ground; on a steep slope it slides down it. Objects with bit 9 of
// their flags stop at walls (rays at the old and new positions, and two units ahead and behind).
void AnimationMotion::update(s32 dt) {
    Vec3f pos;
    Vec3f vel;
    Vec3f dir;
    Vec3f up;
    Vec3f step;
    GolTriangle tri;
    Vec3f gravity;
    Vec3f vertical;
    Vec3f start;
    Vec3f hit;
    Vec3f hitNormal;
    Vec3f n;     // the ground normal of length 1, then a ray's start
    Vec3f proj;  // the part along it, then the rays' end
    Vec3f from;
    Vec3f off;
    f32 s;
    s32 index;
    f32 t = dt * 0.001f;

    fall += t * -16.0f;
    gravity.x = 0.0f;
    gravity.y = 0.0f;
    gravity.z = fall;
    vertical = (Vec3f){ 0.0f, 0.0f, 1.0f };
    obj->getOrientation(&dir, &up);
    pos = obj->pos;
    start = pos;
    obj->getMotion(&vel, &s);
    vec3_add(&vel, &gravity);
    vec3_scaleTo(&step, &vel, t);
    vec3_add(&pos, &step);
    probe.pos = pos;
    gWorldCollision->followGround(&probe);
    if (probe.ground.z > pos.z || obj->followsGround()) {
        fall = 0.0f;
        if (vec3_dot(&vertical, &probe.normal) > 0.5f) {
            pos.z = probe.ground.z;
            up = probe.normal;
            obj->obj->obj->animEntity->localToWorldDir(&velocity, &vel);
            vec3_normalize(&vel, &vel);
            vec3_project(&proj, &dir, &up, &n);
            vec3_sub(&dir, &proj);
        } else {
            vec3_sub(&pos, &step);
            vec3_project(&proj, &gravity, &probe.normal, &n);
            vec3_diff(&vel, &gravity, &proj);
            vec3_scaleTo(&step, &vel, t);
            vec3_project(&proj, &step, &probe.normal, &n);
            vec3_sub(&step, &proj);
            vec3_normalize(&step, &step);
            vec3_scaleTo(&n, &step, 0.5f);
            vec3_add(&pos, &n);
        }
    } else {
        vec3_normalize(&vel, &vel);
    }
    s = speed;
    vec3_scale(&vel, s);
    if (obj->isPlayerObject()) {
        n = start;
        proj = pos;
        index = 0;
        n.z += 0.5f;
        proj.z += 0.5f;
        if (gWorldCollision->rayCast(&n, &proj, &tri, &hit, &hitNormal, &index)) {
            pos = start;
        }
        from = pos;
        vec3_scaleTo(&off, &dir, 2.0f);
        vec3_add(&from, &off);
        if (gWorldCollision->rayCast(&from, &proj, &tri, &hit, &hitNormal, &index)) {
            vec3_scaleTo(&off, &dir, -2.0f);
            vec3_sum(&pos, &hit, &off);
        }
        from = pos;
        vec3_scaleTo(&off, &dir, -2.0f);
        vec3_add(&from, &off);
        if (gWorldCollision->rayCast(&from, &proj, &tri, &hit, &hitNormal, &index)) {
            vec3_scaleTo(&off, &dir, 2.0f);
            vec3_sum(&pos, &hit, &off);
        }
    }
    obj->setMotion(&vel, s);
    obj->turnTo(&dir, &up);
    obj->moveTo(&pos, 1);
}

// Clears the probe and starts moving: with the velocity of the model's current
// animation (blend target if blending), turned to the world and scaled by the model's scale and
// animation rate; without an animation table, along the object's direction at key 0x32's speed.
void AnimationMotion::begin() {
    Vec3f v;
    Vec3f dir;
    Vec3f up;
    Vec3f world;
    GolAnimatedEntity* e;
    GolAnimationTable* table;

    probe.reset();
    e = obj->obj->obj->animEntity;
    table = NULL;
    if (e != NULL) {
        table = e->animSet[0];
    }
    if (table == NULL) {
        f32 s;

        obj->getOrientation(&dir, &up);
        vec3_normalize(&dir, &v);
        s = obj->getVar(OBB_VAR_SPEED);
        vec3_scale(&v, s);
        obj->setMotion(&v, s);
        velocity = v;
    } else {
        u32 anim;

        if (e->flags & ENTITY_BLENDING) {
            anim = e->blendAnim;
        } else {
            anim = e->animIndex;
        }
        table->getVelocity(anim, &v);
        velocity = v;
        speed = vec3_length(&velocity);
        fall = 0.0f;
        e->localToWorldDir(&v, &world);
        f32 rate = e->scale * ((GolModelBase*)e->models[0])->scale;
        speed = speed * 30.0f * rate;
        vec3_normalize(&world, &v);
        vec3_scale(&v, speed);
        obj->setMotion(&v, speed);
    }
}
