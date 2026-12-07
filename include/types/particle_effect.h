#ifndef PARTICLE_EFFECT_H
#define PARTICLE_EFFECT_H

// The vtable stays asm (INCLUDE_RODATA in particle_effect) until its rename.
#pragma interface

#include "common.h"
#include "types/effect.h"
#include "types/effect_type4_record.h"
#include "types/vector.h"

// particle_effect: the effect for Master.EDB records of type 0x30000 (ParticleEffectRecord). It takes a
// resource from list 2 of gEffectResources (the record's unk6C) and drives it every `period` time
// units while `enabled`; emitText lays out a string through emit, one
// character at a time, along the owner's facing. The floats come from the record.
class ParticleEffect : public Effect {
  public:
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ EffectRecordVec3 unk38;
    /* 0x44 */ s32 unk44;
    /* 0x48 */ s32 enabled;
    /* 0x4C */ s32 unk4C;
    /* 0x50 */ u32 elapsed;
    /* 0x54 */ EffectRecordVec3 offset; // added to the owner's position
    /* 0x60 */ s32 unk60;
    /* 0x64 */ f32 unk64;
    /* 0x68 */ f32 unk68;

    ParticleEffect();
    void release();
    s32 update(s32 dt);
    s32 draw();
    ~ParticleEffect();
    void setup(s32 type, GameObject* owner, EffectRecord* record);
    void enable();
    void disable();
    void activate();
    void deactivate();
    void takeResource(Unk_800CAA20* handle);
    void releaseResource();

    void emitText(const char* str, s32 arg);
    void emit(s32 arg, Vec3f* pos, s32 ch);
    f32 getHeight();
    f32 getWidth();
    void setHeight(f32 v);
    void setWidth(f32 v);
};
SIZE_ASSERT(ParticleEffect, 0x6C);

#endif
