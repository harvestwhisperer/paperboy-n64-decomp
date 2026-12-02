#ifndef UNK_800EAEE4_H
#define UNK_800EAEE4_H

#include "common.h"

// tu_B31D0's script holder as tu_8D9F0's compiler fills it: a token, two bytes and a byte-code
// buffer that func_800EAEE4 allocates. Only these members are known here.
struct Unk_800EAEE4 {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ u8 unk4;
    /* 0x5 */ u8 unk5;
    /* 0x8 */ u8* code;

    void func_800EAEE4(u32 size) asm("func_800EAEE4");
};

#endif
