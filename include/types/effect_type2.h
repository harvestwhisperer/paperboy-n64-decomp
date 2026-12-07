#ifndef EFFECT_TYPE2_H
#define EFFECT_TYPE2_H

#include "common.h"
#include "types/effect.h"

// effect_type2: the effect for Master.EDB records of type 0x20000 (EffectMaster::create).
// Every slot it overrides only calls the base's.
class EffectType2 : public Effect {
  public:
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;

    EffectType2();
    void release();
    s32 update(s32 dt);
    s32 draw();
    ~EffectType2();
    void setup(s32 type, GameObject* owner, EffectRecord* record);
    void activate();
    void deactivate();
    void takeResource(Unk_800CAA20* handle);
    void releaseResource();
};
SIZE_ASSERT(EffectType2, 0x28);

#endif
