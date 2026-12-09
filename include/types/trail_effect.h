#ifndef TRAIL_EFFECT_H
#define TRAIL_EFFECT_H

// The vtable stays asm (INCLUDE_RODATA in trail_effect) until its rename.
#pragma interface

#include "common.h"
#include "types/trail.h"
#include "types/effect.h"

// trail_effect: the effect for Master.EDB records of type 0x70000 (TrailEffectRecord): a resource from
// list 5 of gEffectResources driven through trail (build and the rest).
class TrailEffect : public Effect {
  public:
    /* 0x20 */ s32 unk20;      // 50 (setup)
    /* 0x24 */ s32 unk24;
    /* 0x28 */ f32 step;       // 1 / the record's section count
    /* 0x2C */ TrailParams params;  // the trail it builds
    /* 0x80 */ f32* jitter;       // jitterCount random offsets, refilled one at a time
    /* 0x84 */ void* unk84;       // an array deleted by slot 2
    /* 0x88 */ u8 pad88[0x24];
    /* 0xAC */ u32 jitterIndex;
    /* 0xB0 */ u32 jitterCount;
    /* 0xB4 */ f32 jitterScale;

    TrailEffect();
    void release();
    s32 update(s32 dt);
    s32 draw();
    ~TrailEffect();
    void setup(s32 type, GameObject* owner, EffectRecord* record);
    void enable();
    void disable();
    void activate();
    void deactivate();
    void takeResource(Unk_800CAA20* handle);
    void releaseResource();

    void refillJitter();
    void nextJitter();
    void func_8011D410() asm("func_8011D410");
};
SIZE_ASSERT(TrailEffect, 0xB8);

#endif
