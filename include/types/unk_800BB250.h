#ifndef UNK_800BB250_H
#define UNK_800BB250_H

#include "common.h"
#include "types/unk_800BB200.h"

struct GolWorldEntity;

// tu_D07B0's behaviour (kind 0x2C): turns its object toward `target` each update, keeping the
// direction within 30 degrees of level.
class Unk_800BB250 : public Unk_800BB200 {
  public:
    /* 0xC */ GolWorldEntity* target;

    virtual void vfunc4(s32 dt) asm("func_801083D0");
    ~Unk_800BB250();
    Unk_800BB250() asm("__12Unk_800BB250");
    virtual void vfunc3() asm("func_801085B4");
    virtual void vfunc2(Unk_800BB200_Arg target) asm("func_80108614"); // sets `target`
};
SIZE_ASSERT(Unk_800BB250, 0x10);

#endif
