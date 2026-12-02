#ifndef UNK_800B55D8_H
#define UNK_800B55D8_H

#include "common.h"
#include "types/util/unk_80004458.h"

// Two words a Unk_800B55D8 keeps per slot of its tables at 0x1C, 0x34 and 0x44, set from
// arrays in .bss by the game state that builds it (tu_86D20).
struct Unk_800B55D8_Sub {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ s32 unk4;
};
SIZE_ASSERT(Unk_800B55D8_Sub, 0x8);

// An input handler: a queue of input events (Unk_80004458; InputDevice pushes into it) that a
// subclass drains in vfunc3, mapping each event's button through the device's button map.
// Abstract; tu_86D20 builds the subclasses Unk_800B56C8 (tu_9CD20, the rider), Unk_800B57B8
// (tu_9E2B0, the menus) and tu_9E530's.
class Unk_800B55D8 {
  public:
    /* 0x00 */ Unk_80004458 queue;
    /* 0x1C */ Unk_800B55D8_Sub unk1C[3];
    /* 0x34 */ Unk_800B55D8_Sub unk34[2];
    /* 0x44 */ Unk_800B55D8_Sub unk44[2];
    /* 0x54 */ f32 unk54[2];
    /* 0x5C */ s32 unk5C;
    /* 0x60 */ s32 unk60;
    /* 0x64 */ // vtable

    virtual void vfunc1() = 0;
    virtual void vfunc2() = 0;
    virtual s32 vfunc3() = 0;
    virtual void vfunc4(s32 a) = 0;
    virtual void vfunc5() = 0;

    Unk_800B55D8();
    ~Unk_800B55D8();
    void func_800D4690(Unk_800B55D8_Sub* src) asm("func_800D4690");
    void func_800D46D8(s32 i, Unk_800B55D8_Sub v) asm("func_800D46D8");
    void func_800D46F8(Unk_800B55D8_Sub* src) asm("func_800D46F8");
    void func_800D4740(s32 i, Unk_800B55D8_Sub v) asm("func_800D4740");
    void func_800D4760(Unk_800B55D8_Sub* src) asm("func_800D4760");
    void func_800D47B0(s32 i, s32 a, s32 b) asm("func_800D47B0");
    void func_800D47C8(Unk_80004458_Entry* e, u16 value) asm("func_800D47C8");
    u16 func_800D4808(Unk_80004458_Entry* e) asm("func_800D4808");
    s32 func_800D483C(Unk_80004458_Entry* e) asm("func_800D483C");
    u16* func_800D4868(Unk_80004458_Entry* e) asm("func_800D4868");
};
SIZE_ASSERT(Unk_800B55D8, 0x68);

#endif
