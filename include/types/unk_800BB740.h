#ifndef UNK_800BB740_H
#define UNK_800BB740_H

#pragma interface

#include "common.h"
#include "types/vector.h"
#include "types/unk_800BB200.h"

// tu_D67B0's behaviour (kind 0x2B): spins its object about the vertical axis at `rate` radians
// a second (key 0x33 in sixteenths of pi, else 2 pi) from the direction it had on start.
class Unk_800BB740 : public Unk_800BB200 {
  public:
    /* 0x0C */ f32 rate;
    /* 0x10 */ f32 angle;
    /* 0x14 */ Vec3f dir0;

    ~Unk_800BB740();
    Unk_800BB740();
    virtual void vfunc4(s32 dt) asm("func_8010E440");
    virtual void vfunc3() asm("func_8010E55C");
    void func_8010E608(f32 rate) asm("func_8010E608");
};
SIZE_ASSERT(Unk_800BB740, 0x20);

#endif
