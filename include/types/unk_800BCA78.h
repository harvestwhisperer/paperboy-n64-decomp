#ifndef UNK_800BCA78_H
#define UNK_800BCA78_H

// The vtable stays asm (INCLUDE_RODATA in tu_E50C0) until its rename.
#pragma interface

#include "common.h"
#include "types/unk_800BC6D0.h"

// tu_E50C0: the effect for Master.EDB records of type 0x70000 (Unk_801198C8::func_80119430).
class Unk_800BCA78 : public Unk_800BC6D0 {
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
    /* 0x6C */ s32 unk6C;
    /* 0x70 */ s32 unk70;
    /* 0x74 */ s32 unk74;
    /* 0x78 */ s32 unk78;
    /* 0x7C */ s32 unk7C;
    /* 0x80 */ s32 unk80;
    /* 0x84 */ s32 unk84;
    /* 0x88 */ s32 unk88;
    /* 0x8C */ s32 unk8C;
    /* 0x90 */ s32 unk90;
    /* 0x94 */ s32 unk94;
    /* 0x98 */ s32 unk98;
    /* 0x9C */ s32 unk9C;
    /* 0xA0 */ s32 unkA0;
    /* 0xA4 */ s32 unkA4;
    /* 0xA8 */ s32 unkA8;
    /* 0xAC */ s32 unkAC;
    /* 0xB0 */ s32 unkB0;
    /* 0xB4 */ s32 unkB4;

    Unk_800BCA78() asm("func_8011D500");
    void vfunc2() asm("func_8011D49C");
    s32 vfunc3(s32 dt) asm("func_8011D418");
    s32 vfunc4() asm("func_8011CE3C");
    ~Unk_800BCA78();
    void vfunc6(s32 type, Unk_800BC6D0_Owner* owner, Unk_8011AFC4* record) asm("func_8011CCE0");
    void vfunc7() asm("func_8011D53C");
    void vfunc8() asm("func_8011D534");
    void vfunc9() asm("func_8011D3F4");
    void vfunc10() asm("func_8011D3D8");
    void vfunc11(Unk_800CAA20* handle) asm("func_8011D37C");
    void vfunc12() asm("func_8011D360");
};
SIZE_ASSERT(Unk_800BCA78, 0xB8);

#endif
