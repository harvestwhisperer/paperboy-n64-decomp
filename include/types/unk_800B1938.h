#ifndef UNK_800B1938_H
#define UNK_800B1938_H

// The vtable stays asm (INCLUDE_RODATA in tu_86D20): compiled, it would follow literals that
// come after it in the ROM.
#pragma interface

#include "common.h"
#include "types/unk_80000680.h"

class GameContext;
class GameSubContext;
class Unk_80000B78;
class Unk_8004B74C;
class Unk_800CB930;
class Unk_800BFDA4;
class Unk_800B4860;
class Unk_800B46D8;
class Unk_800CFBA0;
class Unk_800B5308;
class Unk_800B55D8;
class Unk_800B8730;
class Unk_800BC3F0;
class Unk_800CB588;
class Unk_800CBF94;
class Unk_800D4674;
class Unk_800D5E54;
class Unk_800EB370;
class Unk_800F1F80;
class Unk_800F537C;
class Unk_8010D22C;
class Unk_80111504;
class Unk_801133E8;
class Unk_801198C8;

// The game session (paperboy-n64 `GameData`): made by Unk_800BFF2C for each game state, it
// creates and owns the subsystems of a level or a menu (vfunc16), runs a frame (vfunc13, then
// vfunc14) and destroys them (vfunc17). Its one instance is D_80125894. Methods in tu_85BC0,
// tu_86D20 and tu_87F00.
class Unk_800B1938 : public Unk_80000680 {
  public:
    /* 0x10 */ Unk_800CB930* unk10;  // directory stack ("GAMEDATA")
    /* 0x14 */ Unk_8004B74C* unk14;  // sound front end
    /* 0x18 */ Unk_800B46D8* unk18;
    /* 0x1C */ Unk_800BFDA4* unk1C;  // debug text ("game.fdb")
    /* 0x20 */ Unk_800CBF94* unk20;
    /* 0x24 */ Unk_800EB370* unk24;
    /* 0x28 */ Unk_800CFBA0* unk28;
    /* 0x2C */ Unk_80111504* unk2C;
    /* 0x30 */ Unk_801133E8* unk30;  // "LEVELS\GROUND.PGB"
    /* 0x34 */ Unk_800B8730* unk34;
    /* 0x38 */ Unk_800BC3F0* unk38;
    /* 0x3C */ Unk_800F537C* unk3C;  // the `.OCB` object definitions
    /* 0x40 */ Unk_800F1F80* unk40;
    /* 0x44 */ Unk_8010D22C* unk44;
    /* 0x48 */ Unk_800B4860* unk48;  // the level table (`LEVELS\*.UDB`)
    /* 0x4C */ Unk_800D5E54* unk4C;
    /* 0x50 */ Unk_800B55D8* unk50;
    /* 0x54 */ Unk_800B55D8* unk54;
    /* 0x58 */ Unk_800B55D8* unk58;
    /* 0x5C */ Unk_800B55D8* unk5C;
    /* 0x60 */ Unk_800D4674* unk60;
    /* 0x64 */ Unk_800B5308* unk64;
    /* 0x68 */ void* unk68;
    /* 0x6C */ Unk_800CB588* unk6C;  // the demo being played
    /* 0x70 */ Unk_801198C8* unk70;
    /* 0x74 */ GameContext* game;
    /* 0x78 */ Unk_80000B78* app;
    /* 0x7C */ s32 unk7C;
    /* 0x80 */ GameSubContext* sub;
    /* 0x84 */ s32 unk84;
    /* 0x88 */ s32 unk88;
    /* 0x8C */ s32 unk8C;  // time (ms) since the last ...
    /* 0x90 */ s32 unk90;  // pause menu state

    Unk_800B1938() asm("__12Unk_800B1938");
    virtual ~Unk_800B1938();
    virtual void vfunc13() asm("func_800BD7E0");
    virtual void vfunc14() asm("func_800BDC7C");
    // Called with ("paperboy.udb", 1), which it ignores.
    virtual void vfunc16(const char* name, s32 arg) asm("func_800BE9EC");
    virtual void vfunc17() asm("func_800BF568");
    virtual void vfunc18() asm("func_800BE8EC");

    void func_800BE768() asm("func_800BE768");
    void func_800BE914(s32 v) asm("func_800BE914");
    s32 func_800BE91C() asm("func_800BE91C");
    void func_800BFA74(s32, s32) asm("func_800BFA74");
    void func_800BFA7C() asm("func_800BFA7C");
    void func_800BFA84() asm("func_800BFA84");
    void func_800BFA8C() asm("func_800BFA8C");
    void func_800BFB20() asm("func_800BFB20");
};
SIZE_ASSERT(Unk_800B1938, 0x94);

#endif
