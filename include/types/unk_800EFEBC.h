#ifndef UNK_800EFEBC_H
#define UNK_800EFEBC_H

#include "common.h"
#include "types/vector.h"

// tu_B78F0's 0x6C-byte ground probe (worker G owns it), defined here only as far as the
// behaviours of tu_D0BF0 .. tu_D9020 (which embed one) use it: a point (`pos`) for which the
// effect system (`Unk_800EFF10::func_800EF510`) finds the ground below (`ground`, `normal`).
class Unk_800EFEBC {
  public:
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ u8 padC[0x18 - 0xC];
    /* 0x18 */ Vec3f ground;
    /* 0x24 */ u8 pad24[0x58 - 0x24];
    /* 0x58 */ Vec3f normal;
    /* 0x64 */ u8 pad64[0x6C - 0x64];

    Unk_800EFEBC() asm("func_800EFEBC");
    void func_800EFCCC(s32 arg) asm("func_800EFCCC");
    void func_800EFE30() asm("func_800EFE30"); // clears it
};
SIZE_ASSERT(Unk_800EFEBC, 0x6C);

#endif
