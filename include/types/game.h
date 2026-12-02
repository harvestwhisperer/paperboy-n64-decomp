#ifndef GAME_H
#define GAME_H

#include "common.h"
#include "PR/os.h"
#include "types/unk_80000680.h"

class Unk_80000B78;
class Unk_80000830;
class Unk_80003278;

// Forward declarations of file-local types used by GameSubContext as pointers
class Unk_800CAFA0;
class Unk_800E84B4;
class Unk_800E69AC;
class Unk_800DA834;
class Unk_800CE964;
class Unk_800E3F40;

class GameSubContext {
  public:
    GameSubContext();
    ~GameSubContext();

    void func_8000843C() asm("func_8000843C");
    void func_800085B8() asm("func_800085B8");
    u32 func_8000872C(s32) asm("func_8000872C");
    void func_8000884C(s32) asm("func_8000884C");
    void func_80008938() asm("func_80008938");
    void func_80008B88() asm("func_80008B88");
    void func_80008BCC() asm("func_80008BCC");
    void func_80008C58() asm("func_80008C58");
    s32 func_80008C68() asm("func_80008C68");
    s32 func_80008C74() asm("func_80008C74");
    void func_80008C80(s32) asm("func_80008C80");
    void func_80008C88() asm("func_80008C88");
    void func_80008C94() asm("func_80008C94");
    void func_80008CA0() asm("func_80008CA0");
    void func_80008CC4() asm("func_80008CC4");
    void func_80008CE4(s8) asm("func_80008CE4");
    s32 func_80008D3C(s8) asm("func_80008D3C");
    s32 func_80008D78(s8, s8) asm("func_80008D78");
    void func_80008DB8() asm("func_80008DB8");
    void func_80008E80(s32) asm("func_80008E80");
    void func_80008E90() asm("func_80008E90");
    void func_80008EA0() asm("func_80008EA0");
    void func_80008EAC() asm("func_80008EAC");
    void func_80008EB8(s32) asm("func_80008EB8");
    void func_80008F48(s32) asm("func_80008F48");
    u8 func_80008F50(u8) asm("func_80008F50");
    void func_80008FA8() asm("func_80008FA8");
    void func_800090BC() asm("func_800090BC");

    /* 0x000 */ u32 unk0;
    /* 0x004 */ u32 unk4;
    /* 0x008 */ u32 unk8;
    /* 0x00C */ u32 unkC;
    /* 0x010 */ u32 unk10;
    /* 0x014 */ u32 unk14;
    /* 0x018 */ u32 unk18;
    /* 0x01C */ u32 unk1C;
    /* 0x020 */ u32 unk20;
    /* 0x024 */ u32 unk24[0x1C]; // 0x24..0x94
    /* 0x094 */ u32 unk94;
    /* 0x098 */ Unk_800CAFA0* unk98;
    /* 0x09C */ Unk_800E84B4* unk9C;
    /* 0x0A0 */ Unk_800E69AC* unkA0;
    /* 0x0A4 */ Unk_800DA834* unkA4;
    /* 0x0A8 */ Unk_800CE964* unkA8;
    /* 0x0AC */ Unk_800E3F40* unkAC;
    /* 0x0B0 */ s32 unkB0;
    /* 0x0B4 */ s32 unkB4;
    /* 0x0B8 */ f32 unkB8;
    /* 0x0BC */ f32 unkBC;
    /* 0x0C0 */ f32 unkC0;
    /* 0x0C4 */ u32 unkC4;
    /* 0x0C8 */ s32 unkC8;
    /* 0x0CC */ s32 unkCC;
    /* 0x0D0 */ s32 unkD0;
    /* 0x0D4 */ s32 unkD4;
    /* 0x0D8 */ u32 unkD8;
    /* 0x0DC */ u32 unkDC;
    /* 0x0E0 */ u32 unkE0;
    /* 0x0E4 */ u32 unkE4;
    /* 0x0E8 */ u32 unkE8;
    /* 0x0EC */ u32 unkEC;
    /* 0x0F0 */ u32 unkF0;
    /* 0x0F4 */ u8 unkF4;
    /* 0x0F5 */ u8 padF5[3];
    /* 0x0F8 */ u32 unkF8;
    /* 0x0FC */ u8 unkFC;
    /* 0x0FD */ u8 unkFD;
    /* 0x0FE */ s8 unkFE;
    /* 0x0FF */ s8 unkFF;
    /* 0x100 */ u32 unk100;
    /* 0x104 */ u32 unk104;
    /* 0x108 */ u32 unk108;
    /* 0x10C */ u32 unk10C;
    /* 0x110 */ char unk110[5]; // "NULL"
    /* 0x115 */ u8 pad115[7];
    /* 0x11C */ u32 unk11C;
    /* 0x120 */ u32 unk120;
    /* 0x124 */ u32 unk124;
    /* 0x128 */ u32 unk128;
    /* 0x12C */ u32 pad12C;
    /* 0x130 */ u32 unk130;
    /* 0x134 */ u32 unk134;
    /* 0x138 */ u32 unk138;
    /* 0x13C */ u32 unk13C;
    /* 0x140 */ u8 unk140[20]; // 0x140..0x154 (12 byte file read + padding)
    /* 0x154 */ u32 unk154;
    /* 0x158 */ u32 unk158;
    /* 0x15C */ u32 pad15C;
    /* 0x160 */ u32 unk160;
    /* 0x164 */ u32 unk164;
    /* 0x168 */ u32 unk168;
    /* 0x16C */ u8 pad16C[12];
    /* 0x178 */ u32 unk178;
    /* 0x17C */ u8 pad17C[12];
    /* 0x188 */ u32 unk188;
    /* 0x18C */ u32 unk18C;
    /* 0x190 */ u32 unk190;
    /* 0x194 */ u32 unk194;
    /* 0x198 */ u8 pad198[12];
    /* 0x1A4 */ u32 unk1A4;
    /* 0x1A8 */ u32 unk1A8;
    /* 0x1AC */ u32 unk1AC;
    /* 0x1B0 */ char unk1B0[7]; // "TITLES"
    /* 0x1B7 */ u8 pad1B7;
    /* 0x1B8 */ u8 pad1B8[0x3F8];
    /* 0x5B0 */ u32 unk5B0;
    /* 0x5B4 */ u32 unk5B4;
    /* 0x5B8 */ u32 unk5B8;
    /* 0x5BC */ u32 unk5BC;
    /* 0x5C0 */ u32 unk5C0;
    /* 0x5C4 */ u32 unk5C4;
    /* 0x5C8 */ u32 unk5C8;
    /* 0x5CC */ u32 unk5CC;
    /* 0x5D0 */ s32 unk5D0;
    /* 0x5D4 */ u32 unk5D4;
    /* 0x5D8 */ u32 unk5D8;
    /* 0x5DC */ u32 unk5DC;
    /* 0x5E0 */ u32 unk5E0;
    /* 0x5E4 */ u32 unk5E4;
    /* 0x5E8 */ u32 unk5E8;
    /* 0x5EC */ s32 unk5EC;
    /* 0x5F0 */ u32 pad5F0;
    /* 0x5F4 */ u32 pad5F4;
    /* 0x5F8 */ u32 unk5F8;
};

extern GameSubContext* D_8006AB10;

// The game object (paperboy-n64 `GameContext`, a behaviour name): owns the app, the audio
// manager and the game state; its one instance is D_8006A480.
class GameContext : public Unk_800009F0 {
  public:
    /* 0x004 */ s32 unk4;
    /* 0x008 */ s32 unk8;
    /* 0x00C */ s32 unkC;
    /* 0x010 */ s32 unk10;
    /* 0x014 */ OSMesgQueue unk14;
    /* 0x02C */ OSMesg unk2C;
    /* 0x030 */ OSIoMesg unk30;
    /* 0x048 */ Unk_80000B78* unk48;
    /* 0x04C */ Unk_80000830* unk4C;
    /* 0x050 */ s32 unk50;
    /* 0x054 */ GameSubContext unk54;

    GameContext();
    virtual ~GameContext();

    void func_80007A60() asm("func_80007A60");
    void func_80007D70() asm("func_80007D70");
    void func_80007DE0() asm("func_80007DE0");
    void func_80007EC4() asm("func_80007EC4");
    void func_80007F10() asm("func_80007F10");
    s32 func_80007F54(s32, u8**) asm("func_80007F54");

    GameSubContext* func_800080F8() asm("func_800080F8");
    void func_80008100() asm("func_80008100");
    Unk_80000B78* func_8000812C() asm("func_8000812C");
    s32 func_80008138() asm("func_80008138");
    Unk_80003278* func_80008148() asm("func_80008148");
    Unk_80000B78* func_80008158() asm("func_80008158");
    s32 func_80008164() asm("func_80008164");
    static s32 func_80008174() asm("func_80008174");
    static GameContext* func_80008184() asm("func_80008184");
    s32 func_80008194() asm("func_80008194");
};
SIZE_ASSERT(GameContext, 0x650);

#endif
