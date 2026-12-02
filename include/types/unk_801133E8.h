#ifndef UNK_801133E8_H
#define UNK_801133E8_H

#include "common.h"

// One entry of the D_80129050 table, read by func_800C6F80 (tu_8F360): two names and
// parameters the file's tags 40-47 set; materials are linked to the entry of their name
// (tu_E0080).
struct Unk_801131D0 {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ char name[8];
    /* 0x18 */ char name2[8];
    /* 0x20 */ s32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;

    Unk_801131D0() asm("__12Unk_801131D0");
};
SIZE_ASSERT(Unk_801131D0, 0x2C);

// A table of `count` Unk_801131D0 entries, found by index or by name; one instance
// (D_80129050).
class Unk_801133E8 {
  public:
    /* 0x00 */ u32 count;
    /* 0x04 */ Unk_801131D0* entries;

    Unk_801133E8();
    ~Unk_801133E8();
    Unk_801131D0* func_80113210(u32 index) asm("func_80113210");
    Unk_801131D0* func_80113244(const char* name) asm("func_80113244");
    void func_801132D0() asm("func_801132D0");
    void func_8011330C(u32 count) asm("func_8011330C");
    void func_801133A0(const char* path) asm("func_801133A0");
};
SIZE_ASSERT(Unk_801133E8, 0x8);

#endif
