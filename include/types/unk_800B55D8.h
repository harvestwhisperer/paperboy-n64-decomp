#ifndef UNK_800B55D8_H
#define UNK_800B55D8_H

#include "common.h"
#include "types/util/unk_80004458.h"

// tu_9CA70's class (vtable D_800B55D8: five pure virtuals; constructor func_800D48F4): a queue of
// input events (Unk_80004458, 8 entries) with the data its two subclasses share, and its vptr
// at 0x64. Subclasses: Unk_800B5918 (tu_9E530, the player's controls) and tu_9CD20's
// (D_800B56C8). This definition holds what tu_9E530 uses; tu_9CA70's owner holds the rest.
class Unk_800B55D8 {
  public:
    /* 0x00 */ Unk_80004458 queue;
    /* 0x1C */ s32 unk1C[6];
    /* 0x34 */ u8 pad34[0x54 - 0x34];
    /* 0x54 */ f32 stick[2]; // passed to the player
    /* 0x5C */ s32 unk5C;
    /* 0x60 */ s32 unk60;
    /* 0x64 */ // vtable

    Unk_800B55D8() asm("func_800D48F4");
    virtual void vfunc1() = 0;
    virtual void vfunc2() = 0;
    virtual s32 vfunc3() = 0;
    virtual void vfunc4(s32) = 0;
    virtual void vfunc5() = 0;

    s32 func_800D483C(Unk_80004458_Entry* e) asm("func_800D483C");
};

#endif
