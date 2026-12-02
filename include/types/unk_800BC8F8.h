#ifndef UNK_800BC8F8_H
#define UNK_800BC8F8_H

// The vtable stays asm (INCLUDE_RODATA in tu_E27E0) until its rename.
#pragma interface

#include "common.h"
#include "types/unk_800BC6D0.h"
#include "types/unk_8011B00C.h"
#include "types/vector.h"

// tu_E27E0: the effect for Master.EDB records of type 0x30000 (Unk_8011C19C). It takes a
// resource from list 2 of D_80129590 (the record's unk6C) and drives it every `period` time
// units while `enabled`; func_8011A580 lays out a string through func_8011A760, one
// character at a time, along the owner's facing. The floats come from the record.
class Unk_800BC8F8 : public Unk_800BC6D0 {
  public:
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ Unk_8011B00C_Sub unk38;
    /* 0x44 */ s32 unk44;
    /* 0x48 */ s32 enabled;
    /* 0x4C */ s32 unk4C;
    /* 0x50 */ u32 elapsed;
    /* 0x54 */ Unk_8011B00C_Sub offset; // added to the owner's position
    /* 0x60 */ s32 unk60;
    /* 0x64 */ f32 unk64;
    /* 0x68 */ f32 unk68;

    Unk_800BC8F8() asm("func_8011ADE0");
    void vfunc2() asm("func_8011AD0C");
    s32 vfunc3(s32 dt) asm("func_8011A400");
    s32 vfunc4() asm("func_8011ACB4");
    ~Unk_800BC8F8();
    void vfunc6(s32 type, Unk_800BC6D0_Owner* owner, Unk_8011AFC4* record) asm("func_8011AD28");
    void vfunc7() asm("func_8011AE24");
    void vfunc8() asm("func_8011AE1C");
    void vfunc9() asm("func_8011AC98");
    void vfunc10() asm("func_8011AC7C");
    void vfunc11(Unk_800CAA20* handle) asm("func_8011ABF4");
    void vfunc12() asm("func_8011ABD8");

    void func_8011A580(const char* str, s32 arg) asm("func_8011A580");
    void func_8011A760(s32 arg, Vec3f* pos, s32 ch) asm("func_8011A760");
    f32 func_8011AE30() asm("func_8011AE30");
    f32 func_8011AE3C() asm("func_8011AE3C");
    void func_8011AE48(f32 v) asm("func_8011AE48");
    void func_8011AE50(f32 v) asm("func_8011AE50");
};
SIZE_ASSERT(Unk_800BC8F8, 0x6C);

#endif
