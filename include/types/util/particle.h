#ifndef UTIL_PARTICLE_H
#define UTIL_PARTICLE_H

#include "types/gol_world_entity.h"

struct GolMaterial;

// One particle of a ParticleSystem.
struct Particle : GolWorldEntity {
    /* 0x34 */ u32 age;               // same unit as lifetime
    /* 0x38 */ u32 lifetime;
    /* 0x3C */ GolMaterial* material; // NULL until the system gives it its own
    /* 0x40 */ Particle* next;        // next in the free or the active list

    Particle();
    void step(f32 dt, Vec3f* accel);

    void getVel(Vec3f* out) {
        out->x = vel.x;
        out->y = vel.y;
        out->z = vel.z;
    }
    void setVel(Vec3f* v) {
        vel.x = v->x;
        vel.y = v->y;
        vel.z = v->z;
    }
    u32 getAge() { return age; }
    void addAge(s32 dt) { age += dt; }
    s32 isExpired() { return age > lifetime; }
    u32 getLifetime() { return lifetime; }
    GolMaterial* getMaterial() { return material; }
    void setMaterial(GolMaterial* m) { material = m; }
    Particle* getNext() { return next; }
    void setNext(Particle* p) { next = p; }
};
SIZE_ASSERT(Particle, 0x44);

#endif
