#ifndef UNK_800CFC7C_H
#define UNK_800CFC7C_H

#include "common.h"

// tu_97030's 0x1C-byte element (the `.OBB` holders' unk28 array); only what tu_B38C0 uses.
class Unk_800CFC7C {
  public:
    /* 0x00 */ u8 pad0[0x1C];

    Unk_800CFC7C() asm("func_800CFC7C");
    ~Unk_800CFC7C();
};
SIZE_ASSERT(Unk_800CFC7C, 0x1C);

#endif
