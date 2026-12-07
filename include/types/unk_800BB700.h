#ifndef UNK_800BB700_H
#define UNK_800BB700_H

#pragma interface

#include "common.h"
#include "types/unk_800BB200.h"

// tu_D6680's behaviour (kind 0x3B): moves its object's target (or the object itself) up at
// `speed` (key 0x32).
class Unk_800BB700 : public Unk_800BB200 {
  public:
    /* 0xC */ f32 speed;

    ~Unk_800BB700();
    Unk_800BB700() asm("__12Unk_800BB700");
    virtual void vfunc4(s32 dt) asm("func_8010E304");
    virtual void vfunc3() asm("func_8010E384");
};
SIZE_ASSERT(Unk_800BB700, 0x10);

#endif
