#ifndef UNK_800E4044_H
#define UNK_800E4044_H

#include "common.h"

// One entry of tu_AC370's screen table (D_801282C0): a screen id and its four-letter name;
// the table ends with id 0x39.
struct Unk_800E4044_Entry {
    /* 0x0 */ s32 id;
    /* 0x4 */ const char* name;
};
SIZE_ASSERT(Unk_800E4044_Entry, 0x8);

// tu_AC370's screen-name table: the front-end state makes the one instance (D_80128480 points
// at it while it lives); it counts the table and maps screen ids to names.
class Unk_800E4044 {
  public:
    /* 0x0 */ s32 count;

    Unk_800E4044() asm("__12Unk_800E4044");
    ~Unk_800E4044();

    void func_800E3F90() asm("func_800E3F90");
    void func_800E3F98() asm("func_800E3F98");
    void func_800E3FA0() asm("func_800E3FA0");
    const char* func_800E3FD4(s32 id) asm("func_800E3FD4");
};
SIZE_ASSERT(Unk_800E4044, 0x4);

#endif
