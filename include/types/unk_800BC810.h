#ifndef UNK_800BC810_H
#define UNK_800BC810_H

// The vtable stays asm (INCLUDE_RODATA in tu_E1CC0): compiled, it lands 8 bytes later than
// in the ROM.
#pragma interface

#include "common.h"
#include "types/unk_800BC6D0.h"

// tu_E1CC0: the effect for Master.EDB records of type 0x50000 (Unk_8011C0CC): takes the
// model resource the record names from list 1 of D_80129590 and keeps it at the owner,
// drawing it while `enabled` (slots 7/8).
class Unk_800BC810 : public Unk_800BC6D0 {
  public:
    /* 0x20 */ s32 enabled;

    Unk_800BC810() asm("func_8011A014");
    void vfunc2() asm("func_80119FAC");
    s32 vfunc3(s32 dt) asm("func_801198E0");
    s32 vfunc4() asm("func_80119E04");
    ~Unk_800BC810();
    void vfunc6(s32 type, Unk_800BC6D0_Owner* owner, Unk_8011AFC4* record) asm("func_80119FC8");
    void vfunc7() asm("func_80119EDC");
    void vfunc8() asm("func_80119ED4");
    void vfunc9() asm("func_80119F90");
    void vfunc10() asm("func_80119F74");
    void vfunc11(Unk_800CAA20* handle) asm("func_80119F58");
    void vfunc12() asm("func_80119F3C");
};
SIZE_ASSERT(Unk_800BC810, 0x24);

#endif
