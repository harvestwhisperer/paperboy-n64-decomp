#ifndef UNK_800B6950_H
#define UNK_800B6950_H

#include "common.h"

class Unk_800B8BC8;

// Places Unk_800B6950's vptr after its first 8 bytes (its real base is constructed by
// func_800EB688); the six slots of its vtable.
class Unk_800B6950_Base {
  public:
    /* 0x00 */ u8 pad0[0x8];
    /* 0x08 */ // vtable

    virtual ~Unk_800B6950_Base();
    virtual void vfunc2() asm("func_800CE2A4");
    virtual void vfunc3() asm("func_800CE26C");
    virtual void vfunc4() asm("func_800DD6BC");
    virtual void vfunc5() asm("func_800DC5C0");
    virtual void vfunc6() asm("func_800DE6E8");
};

// The menu/HUD screen object of tu_A2C70 (the UI hub; constructor func_800DFA6C, one instance
// D_80128010): each game state makes one and selects its screens by four-letter names
// (func_800DCED4). Not assigned this pass; only what seg2's game states use is here. pal's is
// 4 bytes larger.
class Unk_800B6950 : public Unk_800B6950_Base {
  public:
    /* 0x0C */ u8 padC[0x4C - 0xC];
    /* 0x4C */ Unk_800B8BC8* unk4C; // the selected menu item
    /* 0x50 */ u8 pad50[0x70 - 0x50];
    /* 0x70 */ s32 unk70;
    /* 0x74 */ s32 unk74;
    /* 0x78 */ u8 pad78[0xB4 - 0x78];
    /* 0xB4 */ s32 unkB4;
#if defined(VERSION_PAL)
    /* 0xB8 */ u8 padB8[0x134 - 0xB8];
#else
    /* 0xB8 */ u8 padB8[0x130 - 0xB8];
#endif

    Unk_800B6950() asm("func_800DFA6C");
};
#if defined(VERSION_PAL)
SIZE_ASSERT(Unk_800B6950, 0x134);
#else
SIZE_ASSERT(Unk_800B6950, 0x130);
#endif

#endif
