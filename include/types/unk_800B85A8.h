#ifndef UNK_800B85A8_H
#define UNK_800B85A8_H

#include "common.h"
#include "types/vector.h"
#include "types/unk_800B48A8.h"

class Unk_800B8BC8;
class Unk_800BC3F0;

// tu_B38C0: a name table (Unk_800B48A8) that also keeps a growing array of game objects and
// runs per-object virtuals over it. Base of the UI hub's screen object (Unk_800B6950, tu_A2C70)
// and of tu_BA380's object manager (Unk_800B8730).
class Unk_800B85A8 : public Unk_800B48A8 {
  public:
    /* 0x0C */ Unk_800B8BC8** items;
    /* 0x10 */ u32 capacity;
    /* 0x14 */ u32 count;
    /* 0x18 */ Unk_800BC3F0* unk18; // the world-object factory (D_801294E0)
    /* 0x1C */ void* unk1C;         // D_80127670

    Unk_800B85A8() asm("__12Unk_800B85A8");
    virtual ~Unk_800B85A8();
    virtual void vfunc4(s32 arg) = 0;
    virtual void vfunc5() asm("func_800EB700");
    virtual void vfunc6() asm("func_800EB858");

    void func_800EB4E0() asm("func_800EB4E0");
    void func_800EB57C() asm("func_800EB57C");
    void func_800EB5F0() asm("func_800EB5F0");
    Unk_800B8BC8* func_800EB6CC(u32 i) asm("func_800EB6CC");
    u32 func_800EB6E4() asm("func_800EB6E4");
    void func_800EB6F0() asm("func_800EB6F0");
    void func_800EB708() asm("func_800EB708");
    void func_800EB710(s32 arg) asm("func_800EB710");
    s32 func_800EB794(Vec3f* pos, f32 radius) asm("func_800EB794");
    void func_800EB834() asm("func_800EB834");
    void func_800EB83C() asm("func_800EB83C");
};
SIZE_ASSERT(Unk_800B85A8, 0x20);

#endif
