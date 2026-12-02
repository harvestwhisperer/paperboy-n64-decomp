#ifndef UNK_800BC480_H
#define UNK_800BC480_H

#include "common.h"
#include "types/unk_800BC580.h"

// A world object of one track object (tu_DE740), drawn as a model entity (GolRenderDevice::vfunc35).
class Unk_800BC480 : public Unk_800BC580 {
  public:
    Unk_800BC480() asm("__12Unk_800BC480");
    s32 vfunc4() asm("func_80116360");
    s32 vfunc3(s32 steps) asm("func_801163A4");
    void vfunc2() asm("func_801163AC");
    ~Unk_800BC480();
    s32 vfunc6(Unk_800C79C0* desc, u8 variant, s32 binary) asm("func_801163F4");
};
SIZE_ASSERT(Unk_800BC480, 0x18);

#endif
