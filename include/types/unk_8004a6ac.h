#ifndef UNK_8004A6AC_H
#define UNK_8004A6AC_H

#include "common.h"

/* One of Unk_8004A6AC's 32 slots: two flags on top of a 30-bit value. */
struct Unk_8004A6AC_Slot {
    u32 unkBit31 : 1;
    s32 unkBit30 : 1;
    u32 unkBits : 30;
};
SIZE_ASSERT(Unk_8004A6AC_Slot, 0x4);

/* 32 flagged slots (tu_4B220); seg2's Unk_800CAFA0 holds one at 0xB8. */
class Unk_8004A6AC {
  public:
    /* 0x00 */ u32 unk0;
    /* 0x04 */ Unk_8004A6AC_Slot slots[32];

    u32 func_8004A620() asm("func_8004A620");
    u32 func_8004A650() asm("func_8004A650");
    u32 func_8004A67C() asm("func_8004A67C");
    Unk_8004A6AC() asm("__12Unk_8004A6AC");
};
SIZE_ASSERT(Unk_8004A6AC, 0x84);

#endif
