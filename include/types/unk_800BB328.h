#ifndef UNK_800BB328_H
#define UNK_800BB328_H

#pragma interface

#include "common.h"
#include "types/unk_800BB200.h"
#include "types/unk_800EFF10.h"

// tu_D0BF0's behaviour (kind 0x32): steers its object toward its target (away from it for kind
// 0x31), around the nearest other object in the way (not for kind 0x33), and keeps it on the
// ground found by its probe, `height` (key 0x28) above it.
class Unk_800BB328 : public Unk_800BB200 {
  public:
    /* 0x0C */ void* unkC;
    /* 0x10 */ Unk_800EFEBC probe;
    /* 0x7C */ f32 height;

    virtual void vfunc2(Unk_800BB200_Arg arg) asm("func_80109450");
    virtual void vfunc3() asm("func_801093F4");
    virtual void vfunc4(s32 dt) asm("func_80108810");
    ~Unk_800BB328();
    Unk_800BB328();
};
SIZE_ASSERT(Unk_800BB328, 0x80);

// tu_D0BF0's Unk_800BB328 of kind 0x33 (no virtuals of its own: it stores its base's vtable).
class Unk_80109328 : public Unk_800BB328 {
  public:
    ~Unk_80109328();
    Unk_80109328();
};

#endif
