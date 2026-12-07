#ifndef UNK_8012C538_H
#define UNK_8012C538_H

// The vtable stays asm (INCLUDE_RODATA in tu_107570): it keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/unk_80129F60.h"

// tu_107570's slider (vtable D_8012C538, constructor func_8013F3F4, destructor func_8013F3D0;
// 0x190 bytes, made by the UI hub's func_800DF2E4): action 5 moves the value up and action 7
// down (`step` +1/-1); actions 6 and 8 stop it and report the value (events 0x5B/0x5C).
class Unk_8012C538 : public Unk_80129F60 {
  public:
    Unk_8012C538() asm("func_8013F3F4");
    virtual ~Unk_8012C538();
    void vfunc24() asm("func_8013F428");
    void vfunc26(s32 dt) asm("func_8013F444");
    s32 vfunc27() asm("func_8013F344");
    void vfunc57() asm("func_8013F460");
    void vfunc60() asm("func_8013F28C");
    void vfunc61() asm("func_8013F240");
    s32 vfunc67() asm("func_8013F334");
    void vfunc68() asm("func_8013F2D8");
    s32 vfunc69() asm("func_8013F3C0");
    void vfunc70() asm("func_8013F364");
};
SIZE_ASSERT(Unk_8012C538, 0x190);

#endif
