#ifndef EFFECT_TYPE1_H
#define EFFECT_TYPE1_H

// The vtable stays asm (INCLUDE_RODATA in effect_type1) until its rename.
#pragma interface

#include "common.h"
#include "types/effect.h"

// effect_type1: the effect for Master.EDB records of type 0x10000 (EffectMaster::create).
// Every slot it overrides only calls the base's.
class EffectType1 : public Effect {
  public:
    EffectType1();
    void release();
    s32 update(s32 dt);
    s32 draw();
    ~EffectType1();
    void setup(s32 type, GameObject* owner, EffectRecord* record);
    void activate();
    void deactivate();
    void takeResource(Unk_800CAA20* handle);
    void releaseResource();
};
SIZE_ASSERT(EffectType1, 0x20);

#endif
