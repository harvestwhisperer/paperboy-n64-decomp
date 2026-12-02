#ifndef UNK_800BC740_H
#define UNK_800BC740_H

// The vtable stays asm (INCLUDE_RODATA in tu_E16D0) until its rename.
#pragma interface

#include "common.h"
#include "types/unk_800BC6D0.h"

// tu_E16D0: the effect for Master.EDB records of type 0x40000 (Unk_801198C8::func_80119430).
// Every slot it overrides only calls the base's.
class Unk_800BC740 : public Unk_800BC6D0 {
  public:
    Unk_800BC740() asm("func_801193F8");
    void vfunc2() asm("func_8011939C");
    s32 vfunc3(s32 dt) asm("func_80119380");
    s32 vfunc4() asm("func_80119360");
    ~Unk_800BC740();
    void vfunc6(s32 type, Unk_800BC6D0_Owner* owner, Unk_8011AFC4* record) asm("func_801193B8");
    void vfunc9() asm("func_80119344");
    void vfunc10() asm("func_80119328");
    void vfunc11(Unk_800CAA20* handle) asm("func_8011930C");
    void vfunc12() asm("func_801192F0");
};
SIZE_ASSERT(Unk_800BC740, 0x20);

#endif
