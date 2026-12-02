#ifndef UNK_800BC880_H
#define UNK_800BC880_H

// The vtable stays asm (INCLUDE_RODATA in tu_E2430) until its rename.
#pragma interface

#include "common.h"
#include "types/unk_800BC6D0.h"

// tu_E2430: the effect for Master.EDB records of type 0x60000 (Unk_801198C8::func_80119430).
class Unk_800BC880 : public Unk_800BC6D0 {
  public:
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ s32 unk38;
    /* 0x3C */ s32 unk3C;

    Unk_800BC880() asm("func_8011A3A4");
    void vfunc2() asm("func_8011A2C0");
    s32 vfunc3(s32 dt) asm("func_8011A214");
    s32 vfunc4() asm("func_8011A1F4");
    ~Unk_800BC880();
    void vfunc6(s32 type, void* owner, Unk_8011AFC4* record) asm("func_8011A2DC");
    void vfunc7() asm("func_8011A3EC");
    void vfunc8() asm("func_8011A3E4");
    void vfunc9() asm("func_8011A1D8");
    void vfunc10() asm("func_8011A1BC");
    void vfunc11(s32 active) asm("func_8011A1A0");
    void vfunc12() asm("func_8011A184");
};
SIZE_ASSERT(Unk_800BC880, 0x40);

#endif
