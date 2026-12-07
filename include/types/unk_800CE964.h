#ifndef UNK_800CE964_H
#define UNK_800CE964_H

#include "common.h"

// A class tu_967F0 defines only an empty destructor of (_._12Unk_800CE8FC); nothing in the ROM
// constructs or deletes one.
struct Unk_800CE8FC {
    ~Unk_800CE8FC();
};

// The 0x14-byte member at Unk_800CE964::unk90 (built by __12Unk_800CE920, cleared by
// func_800CE944).
struct Unk_800CE920 {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ u8 unk10;

    Unk_800CE920() asm("__12Unk_800CE920");
    void func_800CE944() asm("func_800CE944");
};
SIZE_ASSERT(Unk_800CE920, 0x14);

// tu_967F0: the game's settings (paperboy-n64 `ObjA8`/`ObjF`), GameSubContext::unkA8 and the one
// instance D_801274A0: sound and music volumes, the difficulty (its LEVELS\<difficulty>.UDB),
// the player's name, and a per-level byte (unk1C, with overrides in D_801274A4).
class Unk_800CE964 {
  public:
    /* 0x00 */ u8 sfxVolume;   // 0x55; to the sound player (func_8004CEF4)
    /* 0x01 */ u8 musicVolume; // 0x5A; to the music player (func_8004B898)
    /* 0x04 */ s32 difficulty; // 0..2: LEVELS\EASY.UDB, MEDIUM.UDB, HARD.UDB
    /* 0x08 */ s32 unk8;
    /* 0x0C */ char name[0xC]; // "PLAYER"
    /* 0x18 */ s32 unk18;      // 0 or 1: picks the "BY"/"BYWV" animations
    /* 0x1C */ u8 unk1C;
    /* 0x1D */ u8 unk1D;
    /* 0x1E */ u8 unk1E;
    /* 0x20 */ u32 unk20[0x1C];
    /* 0x90 */ Unk_800CE920 unk90;
    /* 0xA4 */ s32 unkA4;
    /* 0xA8 */ s32 unkA8;
    /* 0xAC */ s32 unkAC;
    /* 0xB0 */ s32 unkB0;
    /* 0xB4 */ s32 unkB4;
    /* 0xB8 */ s32 unkB8;
    /* 0xBC */ s32 unkBC;

    void func_800CE410() asm("func_800CE410");
    void func_800CE538() asm("func_800CE538");
    void func_800CE758(u8 volume) asm("func_800CE758");
    void func_800CE780(u8 volume) asm("func_800CE780");
    u8 func_800CE7A8() asm("func_800CE7A8");
    void func_800CE81C(s32 difficulty) asm("func_800CE81C");
    void func_800CE8AC(s32 v) asm("func_800CE8AC");
    ~Unk_800CE964();
    void func_800CE8E0(const char* name) asm("func_800CE8E0");
    Unk_800CE964();
    void func_800CEA3C(u8 v, s8 index) asm("func_800CEA3C");
    s32 func_800CEA74(s8 index) asm("func_800CEA74");
};
SIZE_ASSERT(Unk_800CE964, 0xC0);

#endif
