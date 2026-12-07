#ifndef UNK_800B8DA0_H
#define UNK_800B8DA0_H

// The vtable stays asm (INCLUDE_RODATA in tu_C2E50) until its rename.
#pragma interface

#include "common.h"
#include "types/unk_800B9300.h"

// tu_C2E50: a subclass of tu_C2F00's game object that adds nothing: its three overrides only
// call the base's (vfunc24 release, vfunc26 advance, vfunc57).
class Unk_800B8DA0 : public Unk_800B9300 {
  public:
    virtual ~Unk_800B8DA0();
    Unk_800B8DA0() asm("__12Unk_800B8DA0");
    void vfunc24() asm("func_800FAAC8");
    void vfunc26(s32 steps) asm("func_800FAAE4");
    void vfunc57() asm("func_800FAB00");
};

#endif
