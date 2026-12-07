#ifndef GAME_H
#define GAME_H

#include "common.h"
#include "PR/os.h"
#include "types/unk_80000680.h"
#include "types/unk_8004a6ac.h"
#include "types/unk_800CB950.h"
#include "types/unk_800CE964.h"
#include "types/unk_800DA834.h"
#include "types/unk_800E84B4.h"
#include "types/unk_800BA688.h"

class Unk_80000B78;
class Unk_80000830;
class Unk_80003278;
struct Unk_800051A0;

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
    /* 0x028 */ s32 unk28;
    /* 0x02C */ s32 unk2C;
    /* 0x030 */ s32 unk30;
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


// The save image tu_AC440 writes to and reads from the Controller Pak file "PBOY.1": the
// options, the high scores and the progress of the routes; 12345 at the end marks it valid.
struct Unk_800E69AC_Save {
    /* 0x000 */ u8 pad0[0xB08];
    /* 0xB08 */ s32 magic;
};
SIZE_ASSERT(Unk_800E69AC_Save, 0xB0C);

class Unk_800050C0;
class Unk_800051A0;

// tu_AC440: the Controller Pak menus' saving and loading (constructor __12Unk_800E69AC, one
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

// tu_A80B0: the round's map of the route (one instance, D_801282B0; GameSubContext::unkAC):
// the subscribers' houses (`houses`, from D_80128720 or the "HVhers3" object), their states,
// the objects that mark them (`markers`), the house nearest the player (`nearest`), and the map
// screen's projection (`width`/`height`, `originX`/`originY`).
class Unk_800E3F40 {
  public:
    /* 0x000 */ u8 pad0[0x4];
    /* 0x004 */ Unk_800B8BC8* unk4;  // its model's entity is drawn with the map camera
    /* 0x008 */ Unk_800B8BC8* unk8;
    /* 0x00C */ u8 padC[0x24 - 0xC];
    /* 0x024 */ u32 unk24;           // width of a marker
    /* 0x028 */ u32 unk28;           // height of a marker
    /* 0x02C */ u8 count;            // houses
    /* 0x02D */ u8 pad2D[3];
    /* 0x030 */ f32 unk30;           // from LEVELS\<level>.scb
    /* 0x034 */ f32 unk34;
    /* 0x038 */ f32 unk38;
    /* 0x03C */ void* unk3C;         // the "HVhers3" object
    /* 0x040 */ s32 unk40;           // blinks every 100 ms
    /* 0x044 */ s32 unk44;
    /* 0x048 */ s32 unk48;
    /* 0x04C */ s32 unk4C;           // blinks every 500 ms while unk44
    /* 0x050 */ s32 unk50;           // blinks every 500 ms while unk48
    /* 0x054 */ s32 unk54;
    /* 0x058 */ s32 unk58;           // blinks every 500 ms while unk54
    /* 0x05C */ s32 nearest;         // index into houses, -1 if none
    /* 0x060 */ s32 unk60;           // tested by Unk_800BC810::vfunc4
    /* 0x064 */ u8 pad64[4];
    /* 0x068 */ s32 unk68;
    /* 0x06C */ s32 unk6C;
    /* 0x070 */ s32 unk70[30];
    /* 0x0E8 */ s32 unkE8[30];
    /* 0x160 */ Vec3f houses[50];
    /* 0x3B8 */ s32 shown[50];
    /* 0x480 */ s32 unk480[30];
    /* 0x4F8 */ s32 unk4F8[30];
    /* 0x570 */ Unk_800B9300* markers[50];
    /* 0x638 */ s32 markerCount;
    /* 0x63C */ s32 shownCount;
    /* 0x640 */ u8 pad640[4];
    /* 0x644 */ u8 unk644;
    /* 0x645 */ u8 unk645;
    /* 0x646 */ u8 unk646;
    /* 0x647 */ u8 pad647[0x650 - 0x647];
    /* 0x650 */ u32 originX;
    /* 0x654 */ u32 originY;

    Unk_800E3F40();
    ~Unk_800E3F40();

    void func_800E1BDC() asm("func_800E1BDC");
    void func_800E207C() asm("func_800E207C");
    void func_800E29B8() asm("func_800E29B8");
    void func_800E2AC0() asm("func_800E2AC0");
    void func_800E3824(s32) asm("func_800E3824");
    void func_800E3BCC(s32) asm("func_800E3BCC");
    void func_800E32B0() asm("func_800E32B0");
    void func_800E334C() asm("func_800E334C");
    void func_800DFE00() asm("func_800DFE00");
    void func_800E2F54(u32 dt) asm("func_800E2F54");
    void func_800E3260() asm("func_800E3260");
    void func_800E33F8(s32 dt) asm("func_800E33F8");
    void func_800E3774() asm("func_800E3774");
    void func_800E38A8() asm("func_800E38A8");
    void func_800E38B0(Vec3f* in, Vec3f* out) asm("func_800E38B0");
    s32 func_800E3A58(Vec3f* out) asm("func_800E3A58");
    void func_800E3AD0(Vec3f* pos) asm("func_800E3AD0");
    void func_800E3C90() asm("func_800E3C90");
    void func_800E35A4() asm("func_800E35A4");
    void func_800E3620() asm("func_800E3620");
    void func_800E39A4() asm("func_800E39A4");
    void func_800DFCD0(s32 arg) asm("func_800DFCD0");
    void func_800E3E6C() asm("func_800E3E6C");
};
SIZE_ASSERT(Unk_800E3F40, 0x658);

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
    /* 0x12C */ u32 unk12C; // set: the next level start renames unk110 to "LV1" and clears it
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
