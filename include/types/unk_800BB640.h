#ifndef UNK_800BB640_H
#define UNK_800BB640_H

#include "common.h"
#include "types/unk_800BB200.h"
#include "types/unk_800EFF10.h"

// tu_D5D70's behaviour (kind 0x3C): its object rolls along the ground at the speed it was given
// on start (key 0x32), standing on the ground's normal unless that is steeper than 60 degrees
// (then it steps back, up to five times its last step) or its flags say not to; in the air it
// falls.
class Unk_800BB640 : public Unk_800BB200 {
  public:
    /* 0x0C */ Unk_800EFEBC probe;

    virtual void vfunc3() asm("func_8010DE90"); // first: the key function
    virtual void vfunc4(s32 dt) asm("func_8010D990");
    ~Unk_800BB640();
    Unk_800BB640() asm("__12Unk_800BB640");
};
SIZE_ASSERT(Unk_800BB640, 0x78);

#endif
