#ifndef UNK_800B78B0_H
#define UNK_800B78B0_H

// The vtable stays asm (INCLUDE_RODATA in tu_B13E0): compiled, it would follow literals that
// come after it in the ROM. This keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/unk_800B5BF0.h"

// tu_B13E0's menu item (vtable _vt.12Unk_800B78B0, constructor __12Unk_800B78B0, destructor _._12Unk_800B78B0):
// an option that steps through its list when chosen; "Paperboy" and "Papergirl" select the
// player's character (func_800CE8AC). Its properties block is type 2
// (Unk_800F1B78_Props2).
class Unk_800B78B0 : public Unk_800B5BF0 {
  public:
    Unk_800B78B0() asm("__12Unk_800B78B0");
    virtual ~Unk_800B78B0();
    void vfunc62() asm("func_800E9000");
    void vfunc57() asm("func_800E9190");
    s32 vfunc27() asm("func_800E91AC");
    void vfunc26(s32 dt) asm("func_800E9248");
    void vfunc24() asm("func_800E9278");
};

#endif
