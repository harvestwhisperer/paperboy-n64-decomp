#ifndef UNK_800BC960_H
#define UNK_800BC960_H

// The vtable stays asm (INCLUDE_RODATA in tu_E3240) until its rename.
#pragma interface

#include "common.h"
#include "types/unk_800BC6D0.h"

// tu_E3240: the effect for Master.EDB records of type 0x20000 (Unk_801198C8::func_80119430).
// Every slot it overrides only calls the base's.
class Unk_800BC960 : public Unk_800BC6D0 {
  public:
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;

    Unk_800BC960() asm("func_8011AF68");
    void vfunc2() asm("func_8011AF0C");
    s32 vfunc3(s32 dt) asm("func_8011AEF0");
    s32 vfunc4() asm("func_8011AED0");
    ~Unk_800BC960();
    void vfunc6(s32 type, Unk_800BC6D0_Owner* owner, Unk_8011AFC4* record) asm("func_8011AF28");
    void vfunc9() asm("func_8011AEB4");
    void vfunc10() asm("func_8011AE98");
    void vfunc11(Unk_800CAA20* handle) asm("func_8011AE7C");
    void vfunc12() asm("func_8011AE60");
};
SIZE_ASSERT(Unk_800BC960, 0x28);

#endif
