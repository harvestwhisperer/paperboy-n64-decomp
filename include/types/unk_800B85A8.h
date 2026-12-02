#ifndef UNK_800B85A8_H
#define UNK_800B85A8_H

#include "common.h"
#include "types/unk_800B48A8.h"

class Unk_800B8BC8;
class Unk_800BC3F0;

// tu_B38C0's name table of world objects (constructor func_800EB688, destructor func_800EB664):
// an Unk_800B48A8 with a growing array of the objects it made. tu_B38C0 owns it; this is only
// what tu_A2C70's Unk_800B6950 uses, with every slot of the vtable.
class Unk_800B85A8 : public Unk_800B48A8 {
  public:
    /* 0x0C */ Unk_800B8BC8** objects;
    /* 0x10 */ u32 capacity;
    /* 0x14 */ u32 count;
    /* 0x18 */ Unk_800BC3F0* unk18; // D_801294E0
    /* 0x1C */ void* unk1C;         // D_80127670

    Unk_800B85A8() asm("func_800EB688");
    virtual ~Unk_800B85A8();
    virtual void vfunc4(u32 dt) = 0;
    virtual void vfunc5() asm("func_800EB700");
    virtual void vfunc6() asm("func_800EB858");

    void func_800EB4E0() asm("func_800EB4E0");
    void func_800EB6F0() asm("func_800EB6F0");
    void func_800EB83C() asm("func_800EB83C");
};
SIZE_ASSERT(Unk_800B85A8, 0x20);

#endif
