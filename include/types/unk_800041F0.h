#ifndef UNK_800041F0_H
#define UNK_800041F0_H

// Interface only: tu_40790 keeps the vtable as asm, so its functions keep their ROM order.
#pragma interface

#include "common.h"
#include "lib/libmus/src/libmus.h"

class Unk_80004100;

// Places Unk_800041F0's vptr before its data.
class Unk_800041F0_Base {
  public:
    /* 0x00 */ // vtable

    virtual void vfunc1(s32 loop) = 0;
    virtual void vfunc2() = 0;
    virtual s32 vfunc3() = 0;
    virtual void vfunc4(f32 volume) = 0;
    virtual void vfunc5(f32 pan) = 0;
    virtual void vfunc6(f32 pitch) = 0;
    virtual void vfunc7(s32 priority) = 0;
    virtual class Unk_80004100* vfunc8() = 0;
};

// A sound effect voice: one libmus effect handle of a sound bank (tu_40790).
class Unk_800041F0 : public Unk_800041F0_Base {
  public:
    /* 0x04 */ class Unk_80004100* bank;
    /* 0x08 */ Unk_800041F0* next;
    /* 0x0C */ s32 flags;  // 1 in use, 2 playing, 4 looping, 8 paused
    /* 0x10 */ s32 volume; // 0..0x100
    /* 0x14 */ s32 pan;    // 0..0x100
    /* 0x18 */ f32 freqOffset;
    /* 0x1C */ s32 priority;
    /* 0x20 */ s32 effect;
    /* 0x24 */ musHandle handle;

    Unk_800041F0() asm("__12Unk_800041F0");
    virtual void vfunc1(s32 loop) asm("func_8003FE8C");
    virtual void vfunc2() asm("func_8003FE40");
    virtual s32 vfunc3() asm("func_8003FE34");
    virtual void vfunc4(f32 volume) asm("func_8003FD90");
    virtual void vfunc5(f32 pan) asm("func_8003FD10");
    virtual void vfunc6(f32 pitch) asm("func_8003FCA4");
    virtual void vfunc7(s32 priority) asm("func_8003FC9C");
    virtual class Unk_80004100* vfunc8() asm("func_8003FB90");
    virtual ~Unk_800041F0();

    void func_8003FB9C() asm("func_8003FB9C");
    void func_8003FBD8() asm("func_8003FBD8");
    void func_8003FC3C() asm("func_8003FC3C");
    void func_8003FF80() asm("func_8003FF80");
    void func_8003FFC8(s32 effect) asm("func_8003FFC8");
    class Unk_80004100* func_80040080() asm("func_80040080");
    s32 func_8004008C() asm("func_8004008C");
    void func_80040098(class Unk_80004100*) asm("func_80040098");
    void func_800400A0(Unk_800041F0*) asm("func_800400A0");
    Unk_800041F0* func_800400A8() asm("func_800400A8");
};
SIZE_ASSERT(Unk_800041F0, 0x28);

#endif
