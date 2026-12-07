#ifndef UNK_800BB7B8_H
#define UNK_800BB7B8_H

#include "common.h"
#include "types/unk_800BB200.h"
#include "types/unk_800EFF10.h"

// tu_D69F0's behaviour (kind 0x35): its object falls (gravity 16) and bounces on the ground its probe
// finds, losing the velocity into the ground and 5% a frame; landing on ground flatter than
// about 63 degrees sends key 0x88 (and 0x87 when falling fast). Each update it also drives the
// player's effect `effect` (key 0x42) on it.
class Unk_800BB7B8 : public Unk_800BB200 {
  public:
    /* 0x0C */ Unk_800EFEBC probe;
    /* 0x78 */ s8 effect;

    virtual void vfunc3() asm("func_8010EAA4"); // first: the key function
    virtual void vfunc4(s32 dt) asm("func_8010E610");
    ~Unk_800BB7B8();
    Unk_800BB7B8() asm("__12Unk_800BB7B8");
};
SIZE_ASSERT(Unk_800BB7B8, 0x7C);

#endif
