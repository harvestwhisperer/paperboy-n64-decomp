#ifndef PALETTE_CYCLE_EFFECT_H
#define PALETTE_CYCLE_EFFECT_H

// The vtable stays asm (INCLUDE_RODATA in palette_cycle_effect) until its rename.
#pragma interface

#include "common.h"
#include "types/effect.h"

class GolSurface;

// palette_cycle_effect: the effect for Master.EDB records of type 0x60000 (PaletteCycleRecord): cycles the
// palette entries first..last of one of the owner's textures by one place every `period`
// time units while `enabled` (slots 7/8 set and clear it).
class PaletteCycleEffect : public Effect {
  public:
    /* 0x20 */ s32 first;
    /* 0x24 */ s32 last;
    /* 0x28 */ u32 rate;      // steps per 1000 time units
    /* 0x2C */ u32 period;    // 1000 / rate
    /* 0x30 */ s32 texture;   // index in the owner's texture table
    /* 0x34 */ u32 elapsed;
    /* 0x38 */ GolSurface* surface;
    /* 0x3C */ s32 enabled;

    PaletteCycleEffect();
    void release();
    s32 update(s32 dt);
    s32 draw();
    ~PaletteCycleEffect();
    void setup(s32 type, GameObject* owner, EffectRecord* record);
    void enable();
    void disable();
    void activate();
    void deactivate();
    void takeResource(Unk_800CAA20* handle);
    void releaseResource();

    void cycle();
};
SIZE_ASSERT(PaletteCycleEffect, 0x40);

#endif
