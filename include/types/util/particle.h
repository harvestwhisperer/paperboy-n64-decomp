#ifndef UTIL_PARTICLE_H
#define UTIL_PARTICLE_H

#include "types/gol_world_entity.h"

struct GolMaterial;

// One particle of a ParticleSystem.
struct Particle : GolWorldEntity {
    /* 0x34 */ u32 unk34;          // age
    /* 0x38 */ u32 unk38;          // lifetime
    /* 0x3C */ GolMaterial* unk3C; // NULL until the system gives it its own
    /* 0x40 */ Particle* unk40;    // next in the free or the active list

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
    u32 getAge() { return unk34; }
    void addAge(s32 dt) { unk34 += dt; }
    s32 isExpired() { return unk34 > unk38; }
    u32 getLifetime() { return unk38; }
    GolMaterial* getMaterial() { return unk3C; }
    void setMaterial(GolMaterial* m) { unk3C = m; }
    Particle* getNext() { return unk40; }
    void setNext(Particle* p) { unk40 = p; }
};
SIZE_ASSERT(Particle, 0x44);

#endif
