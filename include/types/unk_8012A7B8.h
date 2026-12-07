#ifndef UNK_8012A7B8_H
#define UNK_8012A7B8_H

// The vtable stays asm (INCLUDE_RODATA in tu_FF430): it keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/unk_80129F60.h"

// tu_FF430's slider (vtable D_8012A7B8, constructor func_801374D4, destructor func_801374B0;
// 0x190 bytes, made by the UI hub's func_800DF36C): the sound menu's "SDSE" and "SDM" sliders,
// placed on the skeleton root of the "SDRD" element ("SDM" also draws "BACK" there). Action 3
// moves the value up and action 1 down (`step` +1/-1, reported every update as event 0x5D/0x5E
// with the value); the other actions stop it and play D_80076D50's func_8004CE60.
class Unk_8012A7B8 : public Unk_80129F60 {
  public:
    Unk_8012A7B8() asm("func_801374D4");
    virtual ~Unk_8012A7B8();
    void vfunc24() asm("func_80137508");
    void vfunc26(s32 dt) asm("func_80137524");
    s32 vfunc27() asm("func_80137100");
    void vfunc57() asm("func_801375BC");
    void vfunc60() asm("func_8013739C");
    void vfunc61() asm("func_8013734C");
    s32 vfunc63() asm("func_80137410");
    void vfunc64() asm("func_801373E8");
    s32 vfunc65() asm("func_801374A0");
    void vfunc66() asm("func_80137420");
    s32 vfunc67() asm("func_80137474");
    s32 vfunc69() asm("func_80137448");
};
SIZE_ASSERT(Unk_8012A7B8, 0x190);

#endif
