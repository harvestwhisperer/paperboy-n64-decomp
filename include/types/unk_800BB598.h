#ifndef UNK_800BB598_H
#define UNK_800BB598_H

#pragma interface

#include "common.h"
#include "types/unk_800BB200.h"
#include "types/unk_800EFF10.h"

// tu_D5660's behaviour (kind 0x39): its object flies under `gravity` (key 0x34, else -16; a
// third of it with D_80128620's flag 0x254) and bounces off what the effect system's ray finds
// between its old and new position, turning about its direction as it goes; hitting ground
// flatter than about 41 degrees sends key 0x88. `effect` (key 0x42) is a player effect (>= 0)
// or, every other frame, one of the object's own (negative).
class Unk_800BB598 : public Unk_800BB200 {
  public:
    /* 0x0C */ Unk_800EFEBC probe;
    /* 0x78 */ f32 gravity;
    /* 0x7C */ s8 effect; // -0x7F: none

    virtual void vfunc3() asm("func_8010D7E8"); // first: the key function
    virtual void vfunc4(s32 dt) asm("func_8010D280");
    ~Unk_800BB598();
    Unk_800BB598() asm("__12Unk_800BB598");
};
SIZE_ASSERT(Unk_800BB598, 0x80);

#endif
