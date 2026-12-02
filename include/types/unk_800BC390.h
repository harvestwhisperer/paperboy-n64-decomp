#ifndef UNK_800BC390_H
#define UNK_800BC390_H

#include "common.h"
#include "types/unk_800BC580.h"

// A world object of one track object (tu_DDE30), not drawn.
class Unk_800BC390 : public Unk_800BC580 {
  public:
    Unk_800BC390() asm("__12Unk_800BC390");
    s32 vfunc4() asm("func_80115A50");
    s32 vfunc3(s32 steps) asm("func_80115A58");
    void vfunc2() asm("func_80115A60");
    ~Unk_800BC390();
    s32 vfunc6(Unk_800C79C0* desc, u8 variant, s32 binary) asm("func_80115AA8");
};
SIZE_ASSERT(Unk_800BC390, 0x18);

#endif
