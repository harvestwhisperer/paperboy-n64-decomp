#ifndef CHEAT_CODES_H
#define CHEAT_CODES_H

// The inline members are emitted (global) in cheat_codes only.
#pragma interface

#include "common.h"

#define UNK_800E84B4_CHEATS 23

// One cheat code of the table gCheatTable (cheat_codes): its name and the function that turns it on
// or off.
struct CheatCodes_Cheat {
    /* 0x0 */ char name[0xC];
    /* 0xC */ void (*apply)(s32 on);
};
SIZE_ASSERT(CheatCodes_Cheat, 0x10);

// A cheat the player has entered (constructor __10CheatEntry): its index in the table.
class CheatEntry {
  public:
    /* 0x00 */ s32 index; // -1: none
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 enabled;
    /* 0x0C */ char name[0xC];

    CheatEntry() {
        name[0] = '\0';
        index = -1;
        unk4 = 0;
        enabled = 0;
    }
    ~CheatEntry() {
    }
    void setName(const char* name);
};
SIZE_ASSERT(CheatEntry, 0x18);

// cheat_codes: the cheat codes (its one instance is gCheatCodes, GameSubContext::unk9C): the
// entered cheats and the flags the cheat functions set, named after the cheats of the table.
class CheatCodes {
  public:
    /* 0x000 */ u32 count;
    /* 0x004 */ CheatEntry entries[UNK_800E84B4_CHEATS];
    /* 0x22C */ s32 unk22C;
    /* 0x230 */ s32 unk230;
    /* 0x234 */ s32 unk234;
    /* 0x238 */ s32 noBundle;
    /* 0x23C */ s32 unk23C;
    /* 0x240 */ s32 invinc;
    /* 0x244 */ s32 pwrBst;
    /* 0x248 */ s32 jumble;   // sound effects use the index before their own (sfx_voice)
    /* 0x24C */ s32 scream;   // srb_reader replaces the sounds of kind 0
    /* 0x250 */ s32 thunk;    // srb_reader replaces the sounds of kind 1
    /* 0x254 */ s32 moon;
    /* 0x258 */ s32 waking;
    /* 0x25C */ s32 rush;
    /* 0x260 */ s32 allJump;
    /* 0x264 */ s32 goFast;
    /* 0x268 */ s32 sides;
    /* 0x26C */ s32 fronts;
    /* 0x270 */ s32 backward;
    /* 0x274 */ s32 random;
    /* 0x278 */ s32 little;
    /* 0x27C */ s32 magoo;
    /* 0x280 */ s32 sunday;

    s32 enterCheat(const char* name, const char* text);
    void showCodes();
    CheatCodes_Cheat* getCheat(s32 index);
    void resetCheats();
    s32 isEntered(const char* name);
    void release();
    void init();
    ~CheatCodes();
    CheatCodes();
    s32 findIndex(const char* name);
    CheatEntry* getEntry(s32 index);
    CheatEntry* findEntry(const char* name);
    CheatCodes_Cheat* cheatAt(s32 index);
    CheatCodes_Cheat* findCheat(const char* name);
    CheatCodes_Cheat* findCheatByName(const char* name);
    CheatCodes_Cheat* getCheatByName(const char* name);
    CheatCodes_Cheat* lookupCheat(const char* name);
    s32 hasEntered(const char* name);
    s32 isCheat(const char* name);
    s32 isCheatName(const char* name);

    // The cheat functions of the table gCheatTable (turn a cheat on or off). Inline, defined in
    // cheat_codes and emitted there after its ordinary functions (#pragma implementation), so they
    // keep their mangled names; cheatBackward and cheatRandom are ordinary.
    static void cheatBackward(s32 on);
    static void cheatRandom(s32 on);
    static void cheatHeadline(s32 on);
    static void cheatObvious(s32 on);
    static void func_800E89A4(s32 on);
    static void func_800E89B4(s32 on);
    static void func_800E89C4(s32 on);
    static void func_800E89D4(s32 on);
    static void func_800E89E4(s32 on);
    static void func_800E89F4(s32 on);
    static void func_800E8A04(s32 on);
    static void cheatUntimed(s32 on);
    static void cheatNoBundle(s32 on);
    static void cheatMaxSubs(s32 on);
    static void cheatInvinc(s32 on);
    static void cheatPwrBst(s32 on);
    static void func_800E8A80(s32 on);
    static void cheatSunday(s32 on);
    static void cheatMagoo(s32 on);
    static void cheatLittle(s32 on);
    static void cheatFronts(s32 on);
    static void cheatSides(s32 on);
    static void cheatGoFast(s32 on);
    static void cheatAllJump(s32 on);
    static void cheatRush(s32 on);
    static void cheatWaking(s32 on);
    static void cheatMoon(s32 on);
    static void cheatThunk(s32 on);
    static void cheatScream(s32 on);
    static void cheatJumble(s32 on);
    static void cheatNoFps(s32 on);
};
SIZE_ASSERT(CheatCodes, 0x284);

#endif
