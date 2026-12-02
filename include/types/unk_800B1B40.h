#ifndef UNK_800B1B40_H
#define UNK_800B1B40_H

// The vtables stay asm (INCLUDE_RODATA) until they carry their mangled names: this keeps the
// compiler from emitting them.
#pragma interface

#include "common.h"

// A game state (title, level, ...): func_800BFF50 creates one for the state it enters, runs it
// (vfunc3), ends it (vfunc4) and deletes it. Its one instance is D_801258D0. A state that runs
// seg3's code (vfunc1) has the overlay loaded; otherwise the overlay's memory is a heap
// (func_800C04E8). Subclasses: tu_88A80, tu_89500, tu_89A50, tu_89D80, tu_8A2A0, tu_8A720.
class Unk_800B1B40 {
  public:
    /* 0x00 */ s32 unk0; // set by the base vfunc3
    /* 0x04 */ s32 unk4; // set by the base vfunc4
    /* 0x08 */ s32 state;
    /* 0x0C */ // vtable

    Unk_800B1B40() asm("__12Unk_800B1B40");
    // Whether the state runs seg3's code.
    virtual s32 vfunc1() asm("func_800C068C");
    virtual ~Unk_800B1B40();
    virtual void vfunc3() asm("func_800C05E4");
    virtual void vfunc4() asm("func_800C05D8");
    // Each frame: draw (vfunc5), then update by dt (vfunc6).
    virtual void vfunc5() asm("func_800C043C");
    virtual void vfunc6(s32 dt) asm("func_800C0434");
    virtual s32 vfunc7() asm("func_800C0654");
    virtual s32 vfunc8() asm("func_800C064C");

    void func_800C01F0() asm("func_800C01F0");
    void func_800C0444() asm("func_800C0444");
    void func_800C04A0() asm("func_800C04A0");
    void func_800C04DC() asm("func_800C04DC");
    void func_800C04E8() asm("func_800C04E8");
};
SIZE_ASSERT(Unk_800B1B40, 0x10);

#endif
