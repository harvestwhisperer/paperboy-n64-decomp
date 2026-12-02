#ifndef UNK_800BC8F8_H
#define UNK_800BC8F8_H

// The vtable stays asm (INCLUDE_RODATA in tu_E27E0) until its rename.
#pragma interface

#include "common.h"
#include "types/unk_800BC6D0.h"

// tu_E27E0: the effect for Master.EDB records of type 0x30000 (Unk_801198C8::func_80119430).
class Unk_800BC8F8 : public Unk_800BC6D0 {
  public:
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ s32 unk38;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ s32 unk40;
    /* 0x44 */ s32 unk44;
    /* 0x48 */ s32 unk48;
    /* 0x4C */ s32 unk4C;
    /* 0x50 */ s32 unk50;
    /* 0x54 */ s32 unk54;
    /* 0x58 */ s32 unk58;
    /* 0x5C */ s32 unk5C;
    /* 0x60 */ s32 unk60;
    /* 0x64 */ s32 unk64;
    /* 0x68 */ s32 unk68;

    Unk_800BC8F8() asm("func_8011ADE0");
    void vfunc2() asm("func_8011AD0C");
    s32 vfunc3(s32 dt) asm("func_8011A400");
    s32 vfunc4() asm("func_8011ACB4");
    ~Unk_800BC8F8();
    void vfunc6(s32 type, void* owner, Unk_8011AFC4* record) asm("func_8011AD28");
    void vfunc7() asm("func_8011AE24");
    void vfunc8() asm("func_8011AE1C");
    void vfunc9() asm("func_8011AC98");
    void vfunc10() asm("func_8011AC7C");
    void vfunc11(s32 active) asm("func_8011ABF4");
    void vfunc12() asm("func_8011ABD8");
};
SIZE_ASSERT(Unk_800BC8F8, 0x6C);

#endif
