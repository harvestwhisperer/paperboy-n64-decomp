#ifndef UNK_800CFC7C_H
#define UNK_800CFC7C_H

#include "common.h"

// tu_97030's 0x1C-byte element (the `.OBB` holders' unk28 array): a timer of a round object
// (Unk_800B9300::timers). Only what tu_B38C0 and tu_C2F00 use.
class Unk_800CFC7C {
  public:
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ void* owner;

    Unk_800CFC7C() asm("func_800CFC7C");
    ~Unk_800CFC7C();
    void func_800CFC24(void* src) asm("func_800CFC24");
};
SIZE_ASSERT(Unk_800CFC7C, 0x1C);

#endif
