#include "common.h"
#include "types/particle_emitter.h"
#include "types/emitter_desc.h"
#include "types/material_anim.h"
#include "src/main/name_utils.h"

static inline void vec3_cross(Vec3f* a, Vec3f* b, Vec3f* out) {
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

// Orients the emitter: forward along `forward`, up along the part of `up` normal to it.
void ParticleEmitter::orient(Vec3f* forward, Vec3f* up) {
    Vec3f f;
    Vec3f side;
    Vec3f u;
    Vec3f n;
    Vec3f proj;
    f32 d;

    vec3_normalize(forward, &f);
    vec3_normalize(forward, &n);
    d = up->x * n.x + up->y * n.y + up->z * n.z;
    proj.x = n.x * d;
    proj.y = n.y * d;
    proj.z = n.z * d;
    u.x = up->x - proj.x;
    u.y = up->y - proj.y;
    u.z = up->z - proj.z;
    vec3_normalize(&u, &u);
    vec3_cross(&u, &f, &side);
    basis.m[0][0] = f.x;
    basis.m[0][1] = f.y;
    basis.m[0][2] = f.z;
    basis.m[1][0] = side.x;
    basis.m[1][1] = side.y;
    basis.m[1][2] = side.z;
    basis.m[2][0] = u.x;
    basis.m[2][1] = u.y;
    basis.m[2][2] = u.z;
}

static inline s32 mafKeys(MaterialAnim* maf) {
    return (s32)maf->keys;
}

static inline s32 mafKeyCount(MaterialAnim* maf) {
    return maf->keyCount;
}

// Starts running `desc`: sets the particle system up with its look and acceleration.
void ParticleEmitter::start(EmitterDesc* desc) {
    Vec3f accel;

    this->desc = desc;
    desc->getAccel(&accel);
    EmitterDesc* d = this->desc;
    if (d->getFrame() != NULL) {
        particles.setShapeAndColors((s32)d->getFrame(), mafKeys(d->getMaf()), mafKeyCount(d->getMaf()), d->getWidth(),
                                d->getHeight(), d->getWidthGrowth(), d->getHeightGrowth(), d->getRadius(),
                                &accel);
    } else {
        particles.setShapeAndMaterial(d->getMaterial(), d->getWidth(), d->getHeight(), d->getWidthGrowth(),
                                d->getHeightGrowth(), d->getRadius(), &accel);
    }
    vel.x = 0.0f;
    vel.y = 0.0f;
    vel.z = 0.0f;
    timer = this->desc->interval;
    age = 0;
}

static inline s32 descExpired(EmitterDesc* d, u32 age) {
    s32 expired = FALSE;
    if (d->duration >= 0) {
        expired = age >= d->duration;
    }
    return expired;
}

static inline u16 nextRandom() {
    gRandIndex = (gRandIndex + 1) & 0x3FF;
    return gRandTable[gRandIndex];
}

static inline s32 rollChance(EmitterDesc* d) {
    return (u8)nextRandom() >= d->chance;
}

#ifdef NON_MATCHING
// Advances the emitter by `dt` ms: ends it after the description's duration, else spawns a
// particle every interval (by chance) and moves the particles.
void ParticleEmitter::update(s32 dt) {  // differs: the random table's address is in $a0, not $a2
    Vec3f v;
    Vec3f w;
    EmitterDesc* d;

    timer += dt;
    age += dt;
    d = desc;
    if (d != NULL) {
        if (descExpired(d, age)) {
            desc = NULL;
            particles.stop();
            slot = NULL;
            return;
        }
        if (d->interval > timer) {
            goto update;
        }
        if (rollChance(d)) {
            desc->getSpawnVelocity(&v, nextRandom() % desc->pointCount);
            w.x = basis.m[0][0] * v.x + basis.m[1][0] * v.y + basis.m[2][0] * v.z;
            w.y = basis.m[0][1] * v.x + basis.m[1][1] * v.y + basis.m[2][1] * v.z;
            w.z = basis.m[0][2] * v.x + basis.m[1][2] * v.y + basis.m[2][2] * v.z;
            w.x += vel.x;
            w.y += vel.y;
            w.z += vel.z;
            particles.spawn(&pos, &w, desc->lifetime);
        }
        timer = 0;
    }
update:
    particles.update(dt);
}
#else
INCLUDE_ASM("src/seg3/particle_emitter", update__15ParticleEmitterl);
#endif

void ParticleEmitter::draw(GolRenderDevice* dev) {
    particles.draw(dev);
}

void ParticleEmitter::drawLate(GolRenderDevice* dev) {
}

void ParticleEmitter::finish() {
    desc = NULL;
    particles.stop();
    slot = NULL;
}

void ParticleEmitter::kill() {
    desc = NULL;
    particles.reset();
    slot = NULL;
}

static inline void vec3_scale(Vec3f* out, Vec3f* v, f32 s) {
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

// The velocity added to every spawned particle, per ms (`v` is per second).
void ParticleEmitter::setVelocity(Vec3f* v) {
    vec3_scale(&vel, v, 1000.0f);
}

void ParticleEmitter::getPosition(Vec3f* out) {
    out->x = pos.x;
    out->y = pos.y;
    out->z = pos.z;
}

void ParticleEmitter::setPosition(Vec3f* p) {
    pos.x = p->x;
    pos.y = p->y;
    pos.z = p->z;
}

void ParticleEmitter::getBasis(Mat3f* out) {
    out->m[0][0] = basis.m[0][0];
    out->m[0][1] = basis.m[0][1];
    out->m[0][2] = basis.m[0][2];
    out->m[1][0] = basis.m[1][0];
    out->m[1][1] = basis.m[1][1];
    out->m[1][2] = basis.m[1][2];
    out->m[2][0] = basis.m[2][0];
    out->m[2][1] = basis.m[2][1];
    out->m[2][2] = basis.m[2][2];
}

void ParticleEmitter::setup(N64Platform* platform, GolRenderDevice* dev) {
    particles.init((Unk_80123340*)platform, (s32)dev, 12, 16);
}

void ParticleEmitter::reset() {
    pos.z = 0.0f;
    desc = NULL;
    slot = NULL;
    timer = 0;
    age = 0;
    basis.m[0][1] = 0.0f;
    basis.m[0][2] = 0.0f;
    basis.m[1][0] = 0.0f;
    basis.m[1][2] = 0.0f;
    basis.m[2][0] = 0.0f;
    basis.m[2][1] = 0.0f;
    pos.x = 0.0f;
    pos.y = 0.0f;
    basis.m[0][0] = 1.0f;
    basis.m[1][1] = 1.0f;
    basis.m[2][2] = 1.0f;
    vel.x = vel.y = vel.z = pos.z;
}

void ParticleEmitter::release() {
    reset();
}

ParticleEmitter::~ParticleEmitter() {
    release();
}

ParticleEmitter::ParticleEmitter() {
    reset();
}

EmitterSlot::~EmitterSlot() {
    emitter = NULL;
    flags = 0;
}

EmitterSlot::EmitterSlot() {
    emitter = NULL;
    flags = 0;
}
