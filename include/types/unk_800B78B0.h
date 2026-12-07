#ifndef UNK_800B78B0_H
#define UNK_800B78B0_H

// The vtable stays asm (INCLUDE_RODATA in tu_B13E0) until the class's constructor, destructor
// and vtable carry their mangled names: this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/unk_800B5BF0.h"

// What an Unk_800B78B0's unk6C points to: the names of its objects, then the options it
// cycles through.
struct Unk_800B78B0_Desc {
    /* 0x00 */ char names[11][5];
    /* 0x37 */ u8 pad37[0x54 - 0x37];
    /* 0x54 */ u8 count;
    /* 0x55 */ u8 index;
    /* 0x56 */ char options[1][0x14];
};

// tu_B13E0's menu item (vtable _vt.12Unk_800B78B0, constructor __12Unk_800B78B0, destructor _._12Unk_800B78B0):
// an option that steps through its list when chosen; "Paperboy" and "Papergirl" select the
// player's character (func_800CE8AC).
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
