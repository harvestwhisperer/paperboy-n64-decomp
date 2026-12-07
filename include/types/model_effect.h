#ifndef MODEL_EFFECT_H
#define MODEL_EFFECT_H

// The vtable stays asm (INCLUDE_RODATA in model_effect): compiled, it lands 8 bytes later than
// in the ROM.
#pragma interface

#include "common.h"
#include "types/effect.h"

// model_effect: the effect for Master.EDB records of type 0x50000 (ModelEffectRecord): takes the
// model resource the record names from list 1 of gEffectResources and keeps it at the owner,
// drawing it while `enabled` (slots 7/8).
class ModelEffect : public Effect {
  public:
    /* 0x20 */ s32 enabled;

    ModelEffect();
    void release();
    s32 update(s32 dt);
    s32 draw();
    ~ModelEffect();
    void setup(s32 type, GameObject* owner, EffectRecord* record);
    void enable();
    void disable();
    void activate();
    void deactivate();
    void takeResource(Unk_800CAA20* handle);
    void releaseResource();
};
SIZE_ASSERT(ModelEffect, 0x24);

#endif
