#ifndef UNK_801133E8_H
#define UNK_801133E8_H

#include "common.h"

// One 0x2C-byte record of tu_DB5B0's table (constructor func_801131D0), as tu_8F360's reader
// fills it; only the fields it sets.
struct Unk_801131D0 {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ char unk10[8];
    /* 0x18 */ char unk18[8];
    /* 0x20 */ s32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
};
SIZE_ASSERT(Unk_801131D0, 0x2C);

// tu_DB5B0's record table (S3's; constructor func_801133E8, instance D_80129050): a count and
// the records. Only what tu_8F360 calls is declared here.
struct Unk_801133E8 {
    /* 0x0 */ u32 count;
    /* 0x4 */ Unk_801131D0* records;

    Unk_801131D0* func_80113210(u32 i) asm("func_80113210");
    void func_8011330C(u32 count) asm("func_8011330C");
};

#endif
