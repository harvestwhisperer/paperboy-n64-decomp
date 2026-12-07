#ifndef UNK_800BB840_H
#define UNK_800BB840_H

#include "common.h"
#include "types/unk_800BB200.h"

// tu_D6FC0's behaviour (kind 0x2A): stops its object; on start it also stands it upright (when
// its flags have bit 16), keeping its heading.
class Unk_800BB840 : public Unk_800BB200 {
  public:
    virtual void vfunc3() asm("func_8010EBE0");
    ~Unk_800BB840();
    Unk_800BB840() asm("__12Unk_800BB840");
    virtual void vfunc4(s32 dt) asm("func_8010ED6C");
};

#endif
