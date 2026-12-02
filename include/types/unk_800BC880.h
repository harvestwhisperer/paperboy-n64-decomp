#ifndef UNK_800BC880_H
#define UNK_800BC880_H

// The vtable stays asm (INCLUDE_RODATA in tu_E2430) until its rename.
#pragma interface

#include "common.h"
#include "types/unk_800BC6D0.h"

class GolSurface;

// tu_E2430: the effect for Master.EDB records of type 0x60000 (Unk_8011C13C): cycles the
// palette entries first..last of one of the owner's textures by one place every `period`
// time units while `enabled` (slots 7/8 set and clear it).
class Unk_800BC880 : public Unk_800BC6D0 {
  public:
    /* 0x20 */ s32 first;
    /* 0x24 */ s32 last;
    /* 0x28 */ u32 rate;      // steps per 1000 time units
    /* 0x2C */ u32 period;    // 1000 / rate
    /* 0x30 */ s32 texture;   // index in the owner's texture table
    /* 0x34 */ u32 elapsed;
    /* 0x38 */ GolSurface* surface;
    /* 0x3C */ s32 enabled;

    Unk_800BC880() asm("func_8011A3A4");
    void vfunc2() asm("func_8011A2C0");
    s32 vfunc3(s32 dt) asm("func_8011A214");
    s32 vfunc4() asm("func_8011A1F4");
    ~Unk_800BC880();
    void vfunc6(s32 type, Unk_800BC6D0_Owner* owner, Unk_8011AFC4* record) asm("func_8011A2DC");
    void vfunc7() asm("func_8011A3EC");
    void vfunc8() asm("func_8011A3E4");
    void vfunc9() asm("func_8011A1D8");
    void vfunc10() asm("func_8011A1BC");
    void vfunc11(Unk_800CAA20* handle) asm("func_8011A1A0");
    void vfunc12() asm("func_8011A184");

    void func_8011A050() asm("func_8011A050");
};
SIZE_ASSERT(Unk_800BC880, 0x40);

#endif
