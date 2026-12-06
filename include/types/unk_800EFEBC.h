#ifndef UNK_800EFEBC_H
#define UNK_800EFEBC_H

#include "common.h"
#include "types/vector.h"

// What an Unk_800EFEBC found (its unk68): a kind word, and a word at 0x20.
struct Unk_800EFEBC_Hit {
    /* 0x00 */ s32 kind;
    /* 0x04 */ u8 pad4[0x20 - 0x4];
    /* 0x20 */ s32 unk20;
};

// tu_B78F0's 0x6C-byte object (constructor func_800EFEBC, cleared by func_800EFE30; the player
// holds six). This definition holds what the player's code (tu_CA860) uses; tu_B78F0's owner
// holds the rest.
class Unk_800EFEBC {
  public:
    /* 0x00 */ Vec3f unk0;
    /* 0x0C */ Vec3f unkC;
    /* 0x18 */ Vec3f unk18;
    /* 0x24 */ Vec3f unk24;
    /* 0x30 */ Vec3f unk30;
    /* 0x3C */ Vec3f unk3C;
    /* 0x48 */ s32 unk48;
    /* 0x4C */ s32 unk4C;
    /* 0x50 */ s32 unk50;
    /* 0x54 */ s32 unk54;
    /* 0x58 */ Vec3f unk58; // (0, 0, 1) when built
    /* 0x64 */ s32 unk64;
    /* 0x68 */ Unk_800EFEBC_Hit* unk68;

    Unk_800EFEBC() asm("func_800EFEBC");
};
SIZE_ASSERT(Unk_800EFEBC, 0x6C);

#endif
