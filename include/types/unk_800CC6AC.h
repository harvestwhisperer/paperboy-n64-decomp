#ifndef UNK_800CC6AC_H
#define UNK_800CC6AC_H

#include "common.h"

// tu_949E0: ten words (cleared by func_800CC64C) and a short list of ids (at least three);
// its instance is D_80127320. Nothing calls its functions.
class Unk_800CC6AC {
  public:
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ u8 pad28[0x10];
    /* 0x38 */ s32 idCount;
    /* 0x3C */ s32 ids[3];

    s32 func_800CC600(s32 id) asm("func_800CC600");
    void func_800CC62C(s32 id) asm("func_800CC62C");
    void func_800CC64C() asm("func_800CC64C");
    ~Unk_800CC6AC();
    Unk_800CC6AC() asm("func_800CC6AC");
};

#endif
