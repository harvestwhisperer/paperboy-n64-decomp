#ifndef UNK_800CEAC0_H
#define UNK_800CEAC0_H

#include "common.h"

// What the level sections' vfunc1 (Unk_800B47B0) is handed: tu_96EA0's reads two bytes at
// 0x4C, tu_98090's passes it on to func_800DCA68 (tu_A2C70), which switches on unk4->0x64.
struct Unk_800CEAC0 {
    /* 0x00 */ u8 pad0[0x4];
    /* 0x04 */ void* unk4;
    /* 0x08 */ u8 pad8[0x44];
    /* 0x4C */ u8 unk4C;
    /* 0x4D */ u8 unk4D;
};

#endif
