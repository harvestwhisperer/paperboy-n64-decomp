#ifndef UNK_800D991C_H
#define UNK_800D991C_H

#include "common.h"

#define UNK_800D991C_ENTRIES 0x70

// One named command of Unk_800D991C (constructor func_800D8A54): its name, kind, key and the
// handler the key selects from D_80127974 (tu_9FDA0's table of 41 handlers).
class Unk_800D8A54 {
  public:
    /* 0x00 */ char name[8];
    /* 0x08 */ s32 kind;
    /* 0x0C */ s32 key;
    /* 0x10 */ void (*handler)(s32 arg);

    ~Unk_800D8A54();
    Unk_800D8A54() asm("func_800D8A54");
    void func_800D8C28(s32 key) asm("func_800D8C28");
    void func_800D8C70(s32 kind) asm("func_800D8C70");
    void func_800D8C78(const char* name) asm("func_800D8C78");
};
SIZE_ASSERT(Unk_800D8A54, 0x14);

// One handler of the table D_80127974.
struct Unk_800D8A54_Handler {
    /* 0x0 */ s32 key;
    /* 0x4 */ void (*handler)(s32 arg);
};
SIZE_ASSERT(Unk_800D8A54_Handler, 0x8);

// tu_9FDA0's 0x8D8-byte object every game state makes (constructor func_800D991C, its one
// instance D_80127970): the UI's named commands (up to 0x70), each run by name and kind.
class Unk_800D991C {
  public:
    /* 0x000 */ u8 count;
    /* 0x004 */ Unk_800D8A54 entries[UNK_800D991C_ENTRIES];
    /* 0x8C4 */ u8 unk8C4;
    /* 0x8C5 */ u8 pad8C5[0x8D8 - 0x8C5];

    s32 func_800D8A64(const char* name, s32 kind, s32 arg) asm("func_800D8A64");
    Unk_800D8A54* func_800D8B50(const char* name, s32 kind) asm("func_800D8B50");
    u8 func_800D8C08() asm("func_800D8C08");
    void func_800D9890() asm("func_800D9890");
    ~Unk_800D991C();
    Unk_800D991C() asm("func_800D991C");
};
SIZE_ASSERT(Unk_800D991C, 0x8D8);

// A high-score entry of tu_9FDA0's tables (compared by func_800D92D4, descending score).
struct Unk_800D92D4 {
    /* 0x00 */ u32 score;
    /* 0x04 */ u8 unk4;
    /* 0x05 */ char name[0x17];
};
SIZE_ASSERT(Unk_800D92D4, 0x1C);

#endif
