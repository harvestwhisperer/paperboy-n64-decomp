#ifndef GAME_H
#define GAME_H

#include "common.h"
#include "PR/os.h"
#include "types/unk_80000680.h"
#include "types/unk_8004a6ac.h"
#include "types/unk_800CB950.h"

class Unk_80000B78;
class Unk_80000830;
class Unk_80003278;

// Objects GameSubContext creates (paperboy-n64 `Entry98`, `ObjA8`, `ObjA`..`ObjE`); only their
// sizes and the fields it touches are known.

// A named entry of Unk_800CAFA0 ("NONE" when built).
struct Unk_800CAFA0_Entry {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ char name[0x14];
};
SIZE_ASSERT(Unk_800CAFA0_Entry, 0x18);

// One of the 0x1C entries of GameSubContext::unk98 (tu_932C0).
class Unk_800CAFA0 {
  public:
    /* 0x000 */ s32 unk0;
    /* 0x004 */ u32* unk4; // a flag word: bit n is func_800CB040/func_800CB080's flag n
    /* 0x008 */ s32 unk8;
    /* 0x00C */ s32 unkC;
    /* 0x010 */ s32 unk10;
    /* 0x014 */ s32 unk14;
    /* 0x018 */ s32 unk18;
    /* 0x01C */ s32 unk1C;
    /* 0x020 */ s32 unk20;
    /* 0x024 */ s32 unk24;
    /* 0x028 */ u8 pad28[0xC];
    /* 0x034 */ Unk_800CAFA0_Entry entries[5];
    /* 0x0AC */ s32 unkAC;
    /* 0x0B0 */ s32 unkB0;
    /* 0x0B4 */ s32 unkB4;
    /* 0x0B8 */ Unk_8004A6AC slots;
    /* 0x13C */ u8 unk13C; // bit flags
    /* 0x13D */ u8 pad13D[3];
    /* 0x140 */ u32 unk140;

    s32 func_800CAEE0() asm("func_800CAEE0");
    s32 func_800CAF14() asm("func_800CAF14");
    s32 func_800CAF48() asm("func_800CAF48");
    ~Unk_800CAFA0();
    Unk_800CAFA0();
    void func_800CB040(s32 bit, s32 set) asm("func_800CB040");
    s32 func_800CB080(s32 bit) asm("func_800CB080");
};
SIZE_ASSERT(Unk_800CAFA0, 0x144);

class Unk_800CE964 {
  public:
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ u32 unk20[0x1C];
    /* 0x90 */ u8 unk90[0x30];

    Unk_800CE964();
    ~Unk_800CE964();
};
SIZE_ASSERT(Unk_800CE964, 0xC0);

class Unk_800E84B4 {
  public:
    /* 0x000 */ u8 pad0[0x284];

    Unk_800E84B4();
    ~Unk_800E84B4();
};

// The save image tu_AC440 writes to and reads from the Controller Pak file "PBOY.1": the
// options, the high scores and the progress of the routes; 12345 at the end marks it valid.
struct Unk_800E69AC_Save {
    /* 0x000 */ u8 pad0[0xB08];
    /* 0xB08 */ s32 magic;
};
SIZE_ASSERT(Unk_800E69AC_Save, 0xB0C);

class Unk_800050C0;
class Unk_800051A0;

// tu_AC440: the Controller Pak menus' saving and loading (constructor func_800E69AC, one
// instance D_80127954, GameSubContext::unkA0): finds the first controller with a pak, saves the
// game to "PBOY.1" or loads it, and picks the screen (Unk_800B6950::func_800DE8F4) that tells
// the player how it went.
class Unk_800E69AC {
  public:
    /* 0x000 */ Unk_800050C0* paks;
    /* 0x004 */ char screen[5];  // the screen to return to
    /* 0x009 */ u8 save[0xC00];  // an Unk_800E69AC_Save, then padding
    /* 0xC0C */ s32 unkC0C;
    /* 0xC10 */ s32 mode;        // 1..5: what the menu is doing
    /* 0xC14 */ s32 lastStatus;  // the pak's status when last checked
    /* 0xC18 */ s32 busy;
    /* 0xC1C */ s32 unkC1C;
    /* 0xC20 */ s32 unkC20;

    Unk_800E69AC();
    ~Unk_800E69AC();

    void func_800E4060() asm("func_800E4060");
    s32 func_800E4184(s32 result) asm("func_800E4184");
    s32 func_800E45B0() asm("func_800E45B0");
    s32 func_800E46D0() asm("func_800E46D0");
    s32 func_800E47AC() asm("func_800E47AC");
    void func_800E4898() asm("func_800E4898");
    void func_800E4A34() asm("func_800E4A34");
    void func_800E4BD4() asm("func_800E4BD4");
    void func_800E4DF8() asm("func_800E4DF8");
    void func_800E5044() asm("func_800E5044");
    void func_800E5684() asm("func_800E5684");
    s32 func_800E5B98() asm("func_800E5B98");
    void func_800E5BB8() asm("func_800E5BB8");
    void func_800E5CE8() asm("func_800E5CE8");
    void func_800E5F1C() asm("func_800E5F1C");
    void func_800E605C(s32 dt) asm("func_800E605C");
    void func_800E623C() asm("func_800E623C");
    void func_800E6330() asm("func_800E6330");
    Unk_800051A0* func_800E641C() asm("func_800E641C");
    u8 func_800E64A8() asm("func_800E64A8");
    s32 func_800E6510() asm("func_800E6510");
    s32 func_800E6520(Unk_800051A0* pak) asm("func_800E6520");
    s32 func_800E65C4(s32* status) asm("func_800E65C4");
    s32 func_800E6750() asm("func_800E6750");
    void func_800E67E4(s32 a) asm("func_800E67E4");
    void func_800E6830() asm("func_800E6830");
    void func_800E686C() asm("func_800E686C");
    void func_800E68C4() asm("func_800E68C4");
    void func_800E6964(const char* name) asm("func_800E6964");
};
SIZE_ASSERT(Unk_800E69AC, 0xC24);

// tu_93B60: the game's working directory (its one instance is D_801272F0): a path, pushed and
// popped one component at a time, each change copied to GolStream's current directory.
class Unk_800CB930 {
  public:
    /* 0x000 */ char path[0x100];

    void func_800CB780() asm("func_800CB780");
    void func_800CB804(const char* name) asm("func_800CB804");
    void func_800CB874() asm("func_800CB874");
    void func_800CB8BC() asm("func_800CB8BC");
    void func_800CB8D8(const char* s) asm("func_800CB8D8");
    ~Unk_800CB930();
    Unk_800CB930();
};
SIZE_ASSERT(Unk_800CB930, 0x100);

class Unk_800DA834 {
  public:
    /* 0x000 */ u8 pad0[0x84];
    /* 0x084 */ s32 unk84;
    /* 0x088 */ u8 pad88[0xC4 - 0x88];
    /* 0x0C4 */ char unkC4[8];   // a level name
    /* 0x0CC */ u8 padCC[0x104 - 0xCC];

    Unk_800DA834();
    ~Unk_800DA834();
};

class Unk_800E3F40 {
  public:
    /* 0x000 */ u8 pad0[0x60];
    /* 0x060 */ s32 unk60;  // tested by Unk_800BC810::vfunc4
    /* 0x064 */ u8 pad64[0x658 - 0x64];

    Unk_800E3F40();
    ~Unk_800E3F40();

    void func_800E1BDC() asm("func_800E1BDC");
    void func_800E207C() asm("func_800E207C");
    void func_800E29B8() asm("func_800E29B8");
    void func_800E2AC0() asm("func_800E2AC0");
    void func_800E3824(s32) asm("func_800E3824");
    void func_800E3BCC(s32) asm("func_800E3BCC");
    void func_800DFE00() asm("func_800DFE00");
    void func_800E2F54(u32 dt) asm("func_800E2F54");
};

// The object at D_801274A0 (paperboy-n64 `ObjF`); full size unknown.
struct Unk_801274A0 {
    /* 0x00 */ u8 pad0[0x1];
    /* 0x01 */ u8 musicVolume; // 0..150
    /* 0x02 */ u8 pad2[0x1B];
    /* 0x1D */ u8 unk1D;
    /* 0x1E */ u8 unk1E;
};

// The object at D_80128620.
struct Unk_80128620 {
    /* 0x000 */ u8 pad0[0x240];
    /* 0x240 */ u32 unk240;
    /* 0x244 */ u32 unk244;
    /* 0x248 */ u32 unk248; // set: sound effects use the index before their own
    /* 0x24C */ u32 unk24C; // set: tu_4EE50 replaces the sounds of kind 0
    /* 0x250 */ u32 unk250; // set: tu_4EE50 replaces the sounds of kind 1
};

// Places the vptr of the object at D_80128FD8 after its first 0x30 bytes of data.
class Unk_80128FD8_Base {
  public:
    /* 0x00 */ u8 pad0[0x30];
    /* 0x30 */ // vtable

    virtual void vfunc1() = 0;
    virtual void vfunc2() = 0;
    virtual void vfunc3() = 0;
    virtual void vfunc4() = 0;
    virtual void vfunc5() = 0;
    virtual void vfunc6() = 0;
    virtual void vfunc7() = 0;
    virtual void vfunc8() = 0;
    virtual void vfunc9() = 0;
    virtual void vfunc10() = 0;
    virtual void vfunc11() = 0;
    virtual void vfunc12() = 0;
    virtual void vfunc13() = 0;
    virtual void vfunc14() = 0;
    virtual void vfunc15() = 0;
    virtual void vfunc16() = 0;
    virtual void vfunc17() = 0;
    virtual void vfunc18() = 0;
    virtual void vfunc19() = 0;
    virtual void vfunc20() = 0;
    virtual void vfunc21() = 0;
    virtual void vfunc22() = 0;
    virtual void vfunc23() = 0;
    virtual void vfunc24() = 0;
    virtual void vfunc25() = 0;
    virtual void vfunc26() = 0;
    virtual void vfunc27() = 0;
    virtual void vfunc28() = 0;
    virtual void vfunc29() = 0;
    virtual void vfunc30() = 0;
    virtual void vfunc31() = 0;
    virtual void vfunc32() = 0;
    virtual void vfunc33() = 0;
    virtual void vfunc34() = 0;
    virtual void vfunc35() = 0;
    virtual void vfunc36() = 0;
    virtual void vfunc37() = 0;
    virtual void vfunc38() = 0;
    virtual void vfunc39() = 0;
    virtual void vfunc40() = 0;
    virtual void vfunc41() = 0;
    virtual void vfunc42() = 0;
    virtual void vfunc43() = 0;
    virtual void vfunc44(s32) = 0;
    virtual void vfunc45() = 0;
    virtual void vfunc46() = 0;
    virtual void vfunc47() = 0;
    virtual void vfunc48() = 0;
    virtual void vfunc49() = 0;
    virtual void vfunc50() = 0;
    virtual void vfunc51() = 0;
    virtual void vfunc52() = 0;
    virtual void vfunc53() = 0;
    virtual void vfunc54(Unk_80128FD8_Base*) = 0;
};

// The object at D_80128FD8 (paperboy-n64 `ObjDB8`).
class Unk_80128FD8 : public Unk_80128FD8_Base {
  public:
    /* 0x034 */ u8 pad34[0x1D8 - 0x34];
    /* 0x1D8 */ u32 unk1D8;
};

// Three words GameSubContext clears together (twice: 0x18C, 0x1A4).
struct GameSubContext_Sub {
    /* 0x0 */ u32 unk0;
    /* 0x4 */ u32 unk4;
    /* 0x8 */ u32 unk8;

    void clear() {
        unk8 = 0;
        unk4 = 0;
        unk0 = 0;
    }
};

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
    /* 0x17C */ char unk17C[12]; // the current level's name
    /* 0x188 */ u32 unk188;
    /* 0x18C */ GameSubContext_Sub unk18C;
    /* 0x198 */ u8 pad198[12];
    /* 0x1A4 */ GameSubContext_Sub unk1A4;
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
    /* 0x5F0 */ u32 unk5F0;
    /* 0x5F4 */ u32 unk5F4;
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
