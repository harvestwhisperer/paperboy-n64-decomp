#ifndef UNK_800BBAA0_H
#define UNK_800BBAA0_H

// The vtable stays asm (INCLUDE_RODATA in tu_DBDA0) until its rename: this keeps the compiler
// from emitting it.
#pragma interface

#include "common.h"

// tu_DBDA0's polymorphic base (S3's TU; defined here for tu_E1460's family, which derives from
// it): one word before the vptr, two empty slots and two that return 0.
class Unk_800BBAA0 {
  public:
    /* 0x00 */ s32 unk0;
    /* 0x04 */ // vtable

    Unk_800BBAA0() asm("func_80113A10");
    virtual void vfunc1() asm("func_801139D8");
    virtual void vfunc2() asm("func_801139D0");
    virtual s32 vfunc3(s32 dt) asm("func_801139C8");
    virtual s32 vfunc4() asm("func_801139C0");
    virtual ~Unk_800BBAA0();

    s32 func_80113A28() asm("func_80113A28");
};
SIZE_ASSERT(Unk_800BBAA0, 0x8);

#endif
