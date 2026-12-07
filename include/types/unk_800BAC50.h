#ifndef UNK_800BAC50_H
#define UNK_800BAC50_H

#include "common.h"
#include "types/unk_800B9300.h"

// tu_D0250's subclass of Unk_800B9300 with a start point (made by tu_BA380's func_800F386C);
// tu_C2F00 reads how far it is from there.
class Unk_800BAC50 : public Unk_800B9300 {
  public:
    /* 0x14C */ Vec3f start;

    f32 func_80107E70() asm("func_80107E70");
    Unk_800BAC50() asm("__12Unk_800BAC50");
    virtual ~Unk_800BAC50();
    virtual void vfunc24() asm("func_80107F64");
    virtual void vfunc26(s32 dt) asm("func_80107F80");
    virtual void vfunc57() asm("func_80107F9C");
    void func_80107FCC(Vec3f* out) asm("func_80107FCC");
    void func_80107FEC(Vec3f* v) asm("func_80107FEC");
};
SIZE_ASSERT(Unk_800BAC50, 0x158);

#endif
