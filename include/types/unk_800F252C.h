#ifndef UNK_800F252C_H
#define UNK_800F252C_H

#include "common.h"

// The object func_800F252C (tu_BA380) returns; tu_96EA0 tests bit 5 of 0x94 before passing it
// to func_80100878 (tu_C2F00).
struct Unk_800F252C {
    /* 0x00 */ u8 pad0[0x94];
    /* 0x94 */ u32 unk94;
};

#endif
