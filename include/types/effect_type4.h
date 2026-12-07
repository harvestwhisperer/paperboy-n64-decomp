#ifndef EFFECT_TYPE4_H
#define EFFECT_TYPE4_H

// The vtable stays asm (INCLUDE_RODATA in effect_type4) until its rename.
#pragma interface

#include "common.h"
#include "types/effect.h"

// effect_type4: the effect for Master.EDB records of type 0x40000 (EffectMaster::create).
// Every slot it overrides only calls the base's.
class EffectType4 : public Effect {
  public:
    EffectType4();
    void release();
    s32 update(s32 dt);
    s32 draw();
    ~EffectType4();
    void setup(s32 type, GameObject* owner, EffectRecord* record);
    void activate();
    void deactivate();
    void takeResource(Unk_800CAA20* handle);
    void releaseResource();
};
SIZE_ASSERT(EffectType4, 0x20);

#endif
