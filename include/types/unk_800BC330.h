#ifndef UNK_800BC330_H
#define UNK_800BC330_H

#include "common.h"
#include "types/unk_800BC580.h"

// A world object of one track object (tu_DDCC0), drawn as the track object's unk24 entity (GolRenderDevice::vfunc36).
class Unk_800BC330 : public Unk_800BC580 {
  public:
    Unk_800BC330() asm("__12Unk_800BC330");
    s32 vfunc4() asm("func_801158E0");
    s32 vfunc3(s32 steps) asm("func_80115924");
    void vfunc2() asm("func_8011592C");
    ~Unk_800BC330();
    s32 vfunc6(Unk_800C79C0* desc, u8 variant, s32 binary) asm("func_80115974");
};
SIZE_ASSERT(Unk_800BC330, 0x18);

#endif
