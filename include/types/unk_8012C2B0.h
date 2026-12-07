#ifndef UNK_8012C2B0_H
#define UNK_8012C2B0_H

// The vtable stays asm (INCLUDE_RODATA in tu_1049B0): this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/unk_800B7570.h"

class GameSubContext;
class Unk_800CAFA0;
class Unk_800CC5A0;
class Unk_800D991C;
class Unk_800E3F40;

// tu_1049B0: the round's results screen (vtable D_8012C2B0, constructor func_8013EBE0, made by
// Unk_800B6950::func_800DF7AC). It runs the steps of D_801482A0 (3: the houses hit on the
// route map, "TRY AGAIN!".."PERFECT!", "YOU GOT %d OF %d", the secret code of the level
// (D_801482A4); 4: the round's other results ("NEW LEVEL!", "You've earned", the coins, the
// time left, the fireflies/brains/frogs, the points); 5: back to the screen manager), five
// seconds each, with the level's progress record (`stats`, GameSubContext::unk98[level]).
class Unk_8012C2B0 : public Unk_800B7570 {
  public:
    /* 0x184 */ s32 focused;
    /* 0x188 */ s32 timer;        // ms in the step
    /* 0x18C */ s32 unk18C;
    /* 0x190 */ s32 unk190;
    /* 0x194 */ s32 unk194;
    /* 0x198 */ s32 unk198;       // houses marked but not delivered to
    /* 0x19C */ s32 unk19C;
    /* 0x1A0 */ s32 hits;         // subscribers' houses hit
    /* 0x1A4 */ s32 unk1A4;
    /* 0x1A8 */ u8 houses;        // houses delivered to
    /* 0x1A9 */ u8 subscribers;   // subscribers' houses
    /* 0x1AA */ u8 pad1AA[2];
    /* 0x1AC */ s32 unk1AC;
    /* 0x1B0 */ s32 unk1B0;
    /* 0x1B4 */ s32 unk1B4;
    /* 0x1B8 */ s32 unk1B8;
    /* 0x1BC */ s32 counted;      // step 3's counts are made
    /* 0x1C0 */ s32 unk1C0;
    /* 0x1C4 */ GameSubContext* sub;   // D_8006AB10
    /* 0x1C8 */ Unk_800E3F40* map;     // D_801282B0
    /* 0x1CC */ Unk_800D991C* events;  // D_80127970
    /* 0x1D0 */ Unk_800CC5A0* names;   // D_80127310
    /* 0x1D4 */ Unk_800CAFA0* stats;   // the level's progress record

    Unk_8012C2B0() asm("func_8013EBE0");
    virtual ~Unk_8012C2B0();
    void vfunc24() asm("func_8013EC14");
    void vfunc26(s32 steps) asm("func_8013E7DC");
    s32 vfunc27() asm("func_8013E298");
    void vfunc57() asm("func_8013F15C");
    void vfunc60() asm("func_8013E958");
    void vfunc61() asm("func_8013EBB4");
    void vfunc62() asm("func_8013F22C");
    s32 vfunc63() asm("func_8013F224");
    void vfunc64() asm("func_8013F214");
    s32 vfunc65() asm("func_8013F21C");
    void vfunc66() asm("func_8013F20C");
    s32 vfunc67() asm("func_8013F1F4");
    void vfunc68() asm("func_8013F1EC");
    s32 vfunc69() asm("func_8013F204");
    void vfunc70() asm("func_8013F1FC");
    void vfunc71() asm("func_8013F1E4");
    void vfunc72() asm("func_8013F1DC");
    void vfunc73() asm("func_8013F1D4");
    void vfunc74() asm("func_8013F1CC");

    void func_8013C680(s32 arg) asm("func_8013C680");
    void func_8013C87C() asm("func_8013C87C");
    void func_8013CAC8() asm("func_8013CAC8");
    void func_8013CC74() asm("func_8013CC74");
    void func_8013D074() asm("func_8013D074");
    void func_8013D1A4() asm("func_8013D1A4");
    void func_8013D368() asm("func_8013D368");
    void func_8013D550() asm("func_8013D550");
    void func_8013DB3C() asm("func_8013DB3C");
    void func_8013DFEC() asm("func_8013DFEC");
    void func_8013E478(s32 steps) asm("func_8013E478");
    void func_8013E5B0(s32 steps) asm("func_8013E5B0");
    void func_8013EA88() asm("func_8013EA88");
    void func_8013EC30(s32 steps) asm("func_8013EC30");
    void func_8013ECE0() asm("func_8013ECE0");
    void func_8013ED44() asm("func_8013ED44");
    void func_8013EDEC() asm("func_8013EDEC");
    void func_8013EE4C() asm("func_8013EE4C");
    void func_8013EEA4() asm("func_8013EEA4");
    void func_8013EF14() asm("func_8013EF14");
    void func_8013EFB4() asm("func_8013EFB4");
    void func_8013EFBC() asm("func_8013EFBC");
    void func_8013F048() asm("func_8013F048");
    void func_8013F0BC() asm("func_8013F0BC");
};
SIZE_ASSERT(Unk_8012C2B0, 0x1D8);

#endif
