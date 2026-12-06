#ifndef UNK_800F0B74_H
#define UNK_800F0B74_H

// Owned by tu_B8300 (R1, phase 7 pass 4). R2 defines what tu_C2F00 uses, so the merge shows both
// definitions.

#include "common.h"

struct Unk_800B8BC8_Group;
class Unk_800B8BC8;

// An iterator over the round objects of a group's descriptions (a local object).
class Unk_800F0B74 {
  public:
    /* 0x00 */ Unk_800B8BC8_Group* group;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ u32 index;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ u32 total;   // objects of the group
    /* 0x18 */ Unk_800B8BC8* cur;

    Unk_800F0B74() asm("func_800F0B74");
    ~Unk_800F0B74(); // func_800F0B50
    void func_800F0A64(Unk_800B8BC8_Group* group) asm("func_800F0A64");
    Unk_800B8BC8* func_800F0994() asm("func_800F0994"); // the next object not hidden (flag 2)
    Unk_800B8BC8* func_800F05E4(u32 i) asm("func_800F05E4");
};
SIZE_ASSERT(Unk_800F0B74, 0x1C);

#endif
