#ifndef UNK_800BC4E0_H
#define UNK_800BC4E0_H

#include "common.h"
#include "types/unk_800BC418.h"

// An Unk_800BC418 whose vfunc12 answers 1 (tu_DE8C0).
class Unk_800BC4E0 : public Unk_800BC418 {
  public:
    Unk_800BC4E0() asm("__12Unk_800BC4E0");
    void vfunc2() asm("func_801164E0");
    ~Unk_800BC4E0();
    s32 vfunc6(Unk_800C79C0* desc, u8 variant, s32 binary) asm("func_801164FC");
    s32 vfunc12() asm("func_80116570");
};
SIZE_ASSERT(Unk_800BC4E0, 0x2C);

#endif
