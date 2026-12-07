#ifndef UNK_800EAEE4_H
#define UNK_800EAEE4_H

#include "common.h"

// tu_B31D0: one compiled script of an `.OBB` file (tu_8D9F0's compiler fills it): a token
// (0x27: none), two bytes and a byte-code buffer of `size` bytes. Element of the script arrays
// of Unk_800EB370's nodes.
struct Unk_800EAEE4 {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ u8 unk4;
    /* 0x5 */ u8 unk5;
    /* 0x8 */ u8* code;
    /* 0xC */ u32 size;

    Unk_800EAEE4() asm("__12Unk_800EAEE4");
    ~Unk_800EAEE4();

    u8* func_800EADF0(s32 index, s32* out) asm("func_800EADF0");
    u8* func_800EAE40(s32* out) asm("func_800EAE40");
    void func_800EAE9C() asm("func_800EAE9C");
    void func_800EAEE4(u32 size) asm("func_800EAEE4");
};
SIZE_ASSERT(Unk_800EAEE4, 0x10);

#endif
