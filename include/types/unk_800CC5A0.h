#ifndef UNK_800CC5A0_H
#define UNK_800CC5A0_H

#include "common.h"

// One entry of Unk_800CC5A0 (found by name, func_800CC3B8); layout unknown here.
struct Unk_800CC5A0_Item;

// tu_94390's named table (constructor func_800CC5A0: 200 entries of 4 bytes, then
// func_800CBFB0(this, "NULL", 0)); its instance is D_80127310. Owned by S2; only the fields the
// constructor sets are here.
class Unk_800CC5A0 {
  public:
    /* 0x00 */ void* items;
    /* 0x04 */ s32 count;
    /* 0x08 */ s32 capacity;

    Unk_800CC5A0() asm("func_800CC5A0");
};
SIZE_ASSERT(Unk_800CC5A0, 0xC);

#endif
