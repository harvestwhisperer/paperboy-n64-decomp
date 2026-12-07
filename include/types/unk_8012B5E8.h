#ifndef UNK_8012B5E8_H
#define UNK_8012B5E8_H

// The vtable stays asm (INCLUDE_RODATA in tu_103130): this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/game.h"
#include "types/unk_800B7570.h"

class Unk_800CDEF0;

// Two words of the route map (Unk_800E3F40, at 0x648) that the level intro keeps.
struct Unk_8012B5E8_Pair {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ s32 unk4;
};

// tu_103130: the level intro screen's element (vtable D_8012B5E8, constructor func_8013B890,
// made by Unk_800B6950::func_800DF834): draws the level's goal text (D_80148214, one per level;
// "RACE TIME!...", "Collect fireflies!", ...), the "BY" character's caption from the level
// table, the gold/silver/bronze targets with the level's unit ("SECONDS", "FIREFLIES", ...),
// "%VABT:GO", and the route map's houses still to hit ("HIT %d" by the "MBOX" object) or
// "LEVEL COMPLETE! PLAY FOR HIGH SCORES!". Gaining the focus keeps some of the round's state
// (GameSubContext 0x188..0x1AF, the map's 0x648) and shows the map; action 0 (slot 62) hides
// it and sets D_80148210, which makes the next draw set `started`.
class Unk_8012B5E8 : public Unk_800B7570 {
  public:
    /* 0x184 */ s32 focused;
    /* 0x188 */ s32 unk188;
    /* 0x18C */ s32 unk18C;              // 1000
    /* 0x190 */ s32 started;             // set by a draw after action 0
    /* 0x194 */ GameSubContext_Sub unk194; // GameSubContext::unk18C
    /* 0x1A0 */ f32 unk1A0;              // GameSubContext::unk188
    /* 0x1A4 */ Unk_8012B5E8_Pair unk1A4; // the map's 0x648
    /* 0x1AC */ GameSubContext_Sub unk1AC; // GameSubContext::unk1A4
    /* 0x1B8 */ GameSubContext_Sub unk1B8; // GameSubContext 0x198

    Unk_8012B5E8() asm("func_8013B890");
    virtual ~Unk_8012B5E8();
    void vfunc24() asm("func_8013B8D0");
    void vfunc26(s32 steps) asm("func_8013B6A4");
    s32 vfunc27() asm("func_8013AE00");
    void vfunc57() asm("func_8013B8EC");
    void vfunc60() asm("func_8013B790");
    void vfunc61() asm("func_8013B750");
    void vfunc62() asm("func_8013B6F4");
    s32 vfunc63() asm("func_8013B6BC");
    void vfunc64() asm("func_8013B970");
    s32 vfunc65() asm("func_8013B6B4");
    void vfunc66() asm("func_8013B968");
    s32 vfunc67() asm("func_8013B6EC");
    void vfunc68() asm("func_8013B958");
    s32 vfunc69() asm("func_8013B6E4");
    void vfunc70() asm("func_8013B960");
    void vfunc71() asm("func_8013B6D4");
    void vfunc72() asm("func_8013B6CC");
    void vfunc73() asm("func_8013B6C4");
    void vfunc74() asm("func_8013B6DC");

    void func_8013AFD0(Unk_800CDEF0* level) asm("func_8013AFD0");
    void func_8013B240() asm("func_8013B240");
    void func_8013B6AC() asm("func_8013B6AC");
    s32 func_8013B94C() asm("func_8013B94C");
};
SIZE_ASSERT(Unk_8012B5E8, 0x1C4);

#endif
