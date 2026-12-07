#ifndef UNK_800BB5E0_H
#define UNK_800BB5E0_H

#include "common.h"
#include "types/unk_800BB200.h"

// tu_D5D00's behaviour (kind 0x38): does nothing.
class Unk_800BB5E0 : public Unk_800BB200 {
  public:
    ~Unk_800BB5E0();
    Unk_800BB5E0() asm("__12Unk_800BB5E0");
    virtual void vfunc4(s32 dt) asm("func_8010D984");
};

#endif
