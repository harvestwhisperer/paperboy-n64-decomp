#ifndef UNK_800BC5E0_H
#define UNK_800BC5E0_H

#include "common.h"
#include "types/unk_800BC580.h"

// A world object of one track object (tu_DFF10), drawn as a billboard (GolRenderDevice::vfunc45).
class Unk_800BC5E0 : public Unk_800BC580 {
  public:
    Unk_800BC5E0() asm("__12Unk_800BC5E0");
    s32 vfunc4() asm("func_80117B30");
    s32 vfunc3(s32 steps) asm("func_80117B74");
    void vfunc2() asm("func_80117B7C");
    ~Unk_800BC5E0();
    s32 vfunc6(Unk_800C79C0* desc, u8 variant, s32 binary) asm("func_80117BC4");
};
SIZE_ASSERT(Unk_800BC5E0, 0x18);

#endif
