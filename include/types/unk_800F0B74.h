#ifndef UNK_800F0B74_H
#define UNK_800F0B74_H

#include "common.h"
#include "types/unk_800F0CF8.h"

class Unk_800B8BC8;

// tu_B8300: walks a group's objects, then the instances of its descriptions.
class Unk_800F0B74 {
  public:
    /* 0x00 */ Unk_800F0CF8* group;
    /* 0x04 */ u32 objectIndex;
    /* 0x08 */ u32 descIndex;
    /* 0x0C */ u32 base;       // instances of the descriptions before descIndex
    /* 0x10 */ u32 count;      // instances of description descIndex
    /* 0x14 */ u32 total;      // objects plus instances
    /* 0x18 */ Unk_800B8BC8* cur;

    Unk_800B8BC8* func_800F05E4(u32 index) asm("func_800F05E4");
    Unk_800B8BC8* func_800F0708() asm("func_800F0708");
    Unk_800B8BC8* func_800F0994() asm("func_800F0994");
    void func_800F0A64(Unk_800F0CF8* group) asm("func_800F0A64");
    // Empty; other TUs call them (__12Unk_800F0B74, _._12Unk_800F0B74), tu_B8300 inlines them.
    Unk_800F0B74() asm("__12Unk_800F0B74");
    ~Unk_800F0B74();
};
SIZE_ASSERT(Unk_800F0B74, 0x1C);

#endif
