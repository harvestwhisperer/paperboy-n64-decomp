#ifndef UNK_80113180_H
#define UNK_80113180_H

#include "common.h"

// tu_D9920 (worker E's): only what tu_BFF50 and tu_B8300 need. A 0x30-byte item the game
// objects and their records keep arrays of; func_80112E90 copies another one into it.
class Unk_80113180 {
  public:
    /* 0x00 */ s32 unk0;
    /* 0x04 */ f32 unk4; // 1.0 when built
    /* 0x08 */ f32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ u8* unk20;
    /* 0x24 */ u8* unk24;
    /* 0x28 */ u8* unk28;
    /* 0x2C */ u8* unk2C;

    Unk_80113180() asm("func_80113180");
    ~Unk_80113180();
    void func_80112E90(Unk_80113180* src) asm("func_80112E90");
};
SIZE_ASSERT(Unk_80113180, 0x30);

#endif
