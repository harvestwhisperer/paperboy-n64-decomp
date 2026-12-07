#ifndef PARTICLE_EFFECT_SET_H
#define PARTICLE_EFFECT_SET_H

// The vtable stays asm (INCLUDE_RODATA in particle_effect_set) while the constructor and destructor wait
// for their names: this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/vector.h"
#include "types/gol_name_table.h"
#include "types/particle_emitter.h"

class N64Platform;
class MaterialAnim;
class EmitterDesc;
class GolRenderDevice;

#define UNK_80129ED0_SLOTS 100

// A particle-effect set loaded from an `.emb` file (particle_effect_set): a GolNameTable of named
// emitter descriptions (EmitterDesc) and a pool of emitters (ParticleEmitter) that run them;
// startEffect starts the named effect on a free emitter (or the lowest-priority one) and, for
// one that runs until stopped, returns the slot that holds it.
class ParticleEffectSet : public GolNameTable {
  public:
    /* 0x00C */ ParticleEmitter* emitters;
    /* 0x010 */ EmitterDesc* descs;
    /* 0x014 */ EmitterSlot slots[UNK_80129ED0_SLOTS];
    /* 0x334 */ u32 descCount;
    /* 0x338 */ u32 emitterCount;

    ParticleEffectSet();
    virtual ~ParticleEffectSet();                         // func_801356B0
    virtual void clear();      // frees the descriptions and emitters

    void load(u32 count, N64Platform* platform, GolRenderDevice* dev, MaterialAnim* maf, const char* path,
                       s32 binary);
    EmitterSlot* startEffect(const char* name, Vec3f* pos, Vec3f* forward, Vec3f* up);
    void draw(GolRenderDevice* dev);
    void drawLate(GolRenderDevice* dev);
    void update(s32 dt);
    void stopAll();
    void endEffect(EmitterSlot* slot);
    void stopEffect(EmitterSlot* slot);
    s32 hasEffect(const char* name);
    ParticleEmitter* getEmitter(u32 index);
    static s32 getHeapId();
    s32 isLoaded();
    u32 getEmitterCount();
    u32 getEffectCount();
};
SIZE_ASSERT(ParticleEffectSet, 0x33C);

#endif
