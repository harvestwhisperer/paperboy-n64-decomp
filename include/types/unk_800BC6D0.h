#ifndef UNK_800BC6D0_H
#define UNK_800BC6D0_H

// The vtable stays asm (INCLUDE_RODATA in tu_E1460) until its rename: this keeps the compiler
// from emitting it, and every body is an ordinary definition in ROM order.
#pragma interface

#include "common.h"
#include "types/unk_800BBAA0.h"

struct Unk_8011AFC4;
class Unk_800BC6D0_Owner;
struct Unk_800CAA20;

// tu_E1460: the base of the seven effect classes built from Master.EDB records
// (Unk_801198C8::func_80119430, one class per record type 0x10000..0x70000). Effects of one
// owner form a list through `next`; slots 3/4 pass on down the list. `active` (the base's
// unk0) and `unk1C` drive the start/stop calls to the master (func_801195D8/func_801195E0).
class Unk_800BC6D0 : public Unk_800BBAA0 {
  public:
    /* 0x08 */ Unk_800BC6D0* next;
    /* 0x0C */ Unk_800BC6D0_Owner* owner;
    /* 0x10 */ Unk_8011AFC4* record;      // the Master.EDB record it was made from
    /* 0x14 */ s32 type;                  // the record's type word
    /* 0x18 */ s8 priority;               // orders the slots of a Unk_8011C9A4 list
    /* 0x1C */ s32 unk1C;

    Unk_800BC6D0() asm("func_80119238");
    void vfunc2() asm("func_801191D4");
    s32 vfunc3(s32 dt) asm("func_80119138");
    s32 vfunc4() asm("func_80119100");
    virtual ~Unk_800BC6D0();
    virtual void vfunc6(s32 type, Unk_800BC6D0_Owner* owner, Unk_8011AFC4* record) asm("func_801191F0");
    virtual void vfunc7() asm("func_801192E8");
    virtual void vfunc8() asm("func_801192E0");
    virtual void vfunc9() asm("func_801190F4");
    virtual void vfunc10() asm("func_801190EC");
    virtual void vfunc11(Unk_800CAA20* handle) asm("func_801190B4");
    virtual void vfunc12() asm("func_80119080");

    s8 func_80119280() asm("func_80119280");
    s32 func_8011928C() asm("func_8011928C");
    s32 func_801192A8() asm("func_801192A8");
    s32 func_801192B4() asm("func_801192B4");
    Unk_800BC6D0* func_801192C0() asm("func_801192C0");
    void func_801192CC(Unk_800BC6D0* next) asm("func_801192CC");
    Unk_8011AFC4* func_801192D4() asm("func_801192D4");
};
SIZE_ASSERT(Unk_800BC6D0, 0x20);

#endif
