#ifndef PARTICLE_EMITTER_H
#define PARTICLE_EMITTER_H

#include "common.h"
#include "types/vector.h"
#include "types/particle_system.h"

class EmitterDesc;
class N64Platform;
class GolRenderDevice;
struct EmitterSlot;

// A particle emitter (particle_emitter; no vtable, named after its constructor): runs an emitter
// description (EmitterDesc) on its particle system, spawning particles at `pos` with the
// description's spawn velocities turned by `basis` plus `vel`. The `.emb` set (particle_effect_set)
// owns an array of them and hands them out through its slots.
class ParticleEmitter {
  public:
    /* 0x000 */ EmitterDesc* desc;
    /* 0x004 */ EmitterSlot* slot;  // the slot that holds this emitter
    /* 0x008 */ ParticleSystem particles;
    /* 0x144 */ Vec3f vel;
    /* 0x150 */ Vec3f pos;
    /* 0x15C */ Mat3f basis;         // rows: forward, side, up
    /* 0x180 */ u32 timer;           // ms since the last spawn
    /* 0x184 */ u32 age;             // ms since the start

    void orient(Vec3f* forward, Vec3f* up);
    void start(EmitterDesc* desc);
    void update(s32 dt);
    void draw(GolRenderDevice* dev);
    void drawLate(GolRenderDevice* dev);
    void finish();
    void kill();
    void setVelocity(Vec3f* v);
    void getPosition(Vec3f* out);
    void setPosition(Vec3f* p);
    void getBasis(Mat3f* out);
    void setup(N64Platform* platform, GolRenderDevice* dev);
    void reset();
    void release();
    ~ParticleEmitter();  // func_80134CAC
    ParticleEmitter();
};
SIZE_ASSERT(ParticleEmitter, 0x188);

// A slot of the `.emb` set (particle_effect_set) that an emitter is handed out through (constructor and
// destructor in particle_emitter, named after the constructor).
struct EmitterSlot {
    /* 0x0 */ ParticleEmitter* emitter;
    /* 0x4 */ u8 flags;  // 1: in use

    ~EmitterSlot();  // func_80134D30
    EmitterSlot();
};
SIZE_ASSERT(EmitterSlot, 0x8);

#endif
