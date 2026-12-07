#ifndef UNK_800E84B4_H
#define UNK_800E84B4_H

// The inline members are emitted (global) in tu_B00E0 only.
#pragma interface

#include "common.h"

#define UNK_800E84B4_CHEATS 23

// One cheat code of the table D_801284B0 (tu_B00E0): its name and the function that turns it on
// or off.
struct Unk_800E84B4_Cheat {
    /* 0x0 */ char name[0xC];
    /* 0xC */ void (*apply)(s32 on);
};
SIZE_ASSERT(Unk_800E84B4_Cheat, 0x10);

// A cheat the player has entered (constructor __12Unk_800E8FE4): its index in the table.
class Unk_800E8FE4 {
  public:
    /* 0x00 */ s32 index; // -1: none
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 enabled;
    /* 0x0C */ char name[0xC];

    Unk_800E8FE4() {
        name[0] = '\0';
        index = -1;
        unk4 = 0;
        enabled = 0;
    }
    ~Unk_800E8FE4() {
    }
    void func_800E8448(const char* name) asm("func_800E8448");
};
SIZE_ASSERT(Unk_800E8FE4, 0x18);

// tu_B00E0: the cheat codes (its one instance is D_80128620, GameSubContext::unk9C): the
// entered cheats and the flags the cheat functions set, named after the cheats of the table.
class Unk_800E84B4 {
  public:
    /* 0x000 */ u32 count;
    /* 0x004 */ Unk_800E8FE4 entries[UNK_800E84B4_CHEATS];
    /* 0x22C */ s32 unk22C;
    /* 0x230 */ s32 unk230;
    /* 0x234 */ s32 unk234;
    /* 0x238 */ s32 noBundle;
    /* 0x23C */ s32 unk23C;
    /* 0x240 */ s32 invinc;
    /* 0x244 */ s32 pwrBst;
    /* 0x248 */ s32 jumble;   // sound effects use the index before their own (tu_4C630)
    /* 0x24C */ s32 scream;   // tu_4EE50 replaces the sounds of kind 0
    /* 0x250 */ s32 thunk;    // tu_4EE50 replaces the sounds of kind 1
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

    s32 func_800E7E90(const char* name, const char* text) asm("func_800E7E90");
    void func_800E801C() asm("func_800E801C");
    Unk_800E84B4_Cheat* func_800E82D0(s32 index) asm("func_800E82D0");
    void func_800E82E4() asm("func_800E82E4");
    s32 func_800E83A4(const char* name) asm("func_800E83A4");
    void func_800E8438() asm("func_800E8438");
    void func_800E8440() asm("func_800E8440");
    ~Unk_800E84B4();
    Unk_800E84B4();
    s32 func_800E8550(const char* name) asm("func_800E8550");
    Unk_800E8FE4* func_800E85B8(s32 index) asm("func_800E85B8");
    Unk_800E8FE4* func_800E85D0(const char* name) asm("func_800E85D0");
    Unk_800E84B4_Cheat* func_800E8674(s32 index) asm("func_800E8674");
    Unk_800E84B4_Cheat* func_800E8688(const char* name) asm("func_800E8688");
    Unk_800E84B4_Cheat* func_800E86F0(const char* name) asm("func_800E86F0");
    Unk_800E84B4_Cheat* func_800E8758(const char* name) asm("func_800E8758");
    Unk_800E84B4_Cheat* func_800E8774(const char* name) asm("func_800E8774");
    s32 func_800E8790(const char* name) asm("func_800E8790");
    s32 func_800E8824(const char* name) asm("func_800E8824");
    s32 func_800E888C(const char* name) asm("func_800E888C");

    // The cheat functions of the table D_801284B0 (turn a cheat on or off). Inline, defined in
    // tu_B00E0 and emitted there after its ordinary functions (#pragma implementation), so they
    // keep their mangled names; func_800E7D00 and func_800E7DC8 are ordinary.
    static void func_800E7D00(s32 on) asm("func_800E7D00");
    static void func_800E7DC8(s32 on) asm("func_800E7DC8");
    static void func_800E88F4(s32 on);
    static void func_800E893C(s32 on);
    static void func_800E89A4(s32 on);
    static void func_800E89B4(s32 on);
    static void func_800E89C4(s32 on);
    static void func_800E89D4(s32 on);
    static void func_800E89E4(s32 on);
    static void func_800E89F4(s32 on);
    static void func_800E8A04(s32 on);
    static void func_800E8A14(s32 on);
    static void func_800E8A28(s32 on);
    static void func_800E8A38(s32 on);
    static void func_800E8A60(s32 on);
    static void func_800E8A70(s32 on);
    static void func_800E8A80(s32 on);
    static void func_800E8A90(s32 on);
    static void func_800E8AA0(s32 on);
    static void func_800E8AB0(s32 on);
    static void func_800E8AC0(s32 on);
    static void func_800E8B80(s32 on);
    static void func_800E8C40(s32 on);
    static void func_800E8CA8(s32 on);
    static void func_800E8D10(s32 on);
    static void func_800E8D78(s32 on);
    static void func_800E8DE0(s32 on);
    static void func_800E8DF0(s32 on);
    static void func_800E8E84(s32 on);
    static void func_800E8F18(s32 on);
    static void func_800E8FAC(s32 on);
};
SIZE_ASSERT(Unk_800E84B4, 0x284);

#endif
