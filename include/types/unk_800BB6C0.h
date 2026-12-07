#ifndef UNK_800BB6C0_H
#define UNK_800BB6C0_H

#include "common.h"
#include "types/unk_800BB200.h"

// tu_D6590's behaviour (kind 0x37): on start it puts its object back at its home position and
// orientation, at rest; it does nothing on update.
class Unk_800BB6C0 : public Unk_800BB200 {
  public:
    ~Unk_800BB6C0();
    Unk_800BB6C0() asm("__12Unk_800BB6C0");
    virtual void vfunc4(s32 dt) asm("func_8010E214");
    virtual void vfunc3() asm("func_8010E21C");
};

#endif
