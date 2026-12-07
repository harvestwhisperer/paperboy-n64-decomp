#ifndef UNK_800BCA78_H
#define UNK_800BCA78_H

// The vtable stays asm (INCLUDE_RODATA in tu_E50C0) until its rename.
#pragma interface

#include "common.h"
#include "types/unk_80119048.h"
#include "types/unk_800BC6D0.h"

// tu_E50C0: the effect for Master.EDB records of type 0x70000 (Unk_8011C34C): a resource from
// list 5 of D_80129590 driven through tu_E0240 (func_80117E60 and the rest).
class Unk_800BCA78 : public Unk_800BC6D0 {
  public:
    /* 0x20 */ u8 pad20[0xC];
    /* 0x2C */ Unk_80119048_Params params;  // the trail it builds
    /* 0x80 */ f32* jitter;       // jitterCount random offsets, refilled one at a time
    /* 0x84 */ void* unk84;       // an array deleted by slot 2
    /* 0x88 */ u8 pad88[0x24];
    /* 0xAC */ u32 jitterIndex;
    /* 0xB0 */ u32 jitterCount;
    /* 0xB4 */ f32 jitterScale;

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

    void func_8011D234() asm("func_8011D234");
    void func_8011D2D8() asm("func_8011D2D8");
    void func_8011D410() asm("func_8011D410");
};
SIZE_ASSERT(Unk_800BCA78, 0xB8);

#endif
