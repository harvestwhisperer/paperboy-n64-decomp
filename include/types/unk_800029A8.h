#ifndef UNK_800029A8_H
#define UNK_800029A8_H

#include "common.h"
#include "types/unk_80001498.h"
#include "types/unk_80002A08.h"

// The font table with its own fonts (Unk_80002A08) and character set arrays (tu_2CD50).
class Unk_800029A8 : public Unk_80001498 {
  public:
    /* 0x24 */ Unk_80002A08* fonts;

    Unk_800029A8() asm("__12Unk_800029A8");
    virtual ~Unk_800029A8();
    virtual void vfunc3() asm("func_8002C3FC");
    virtual void vfunc4() asm("func_8002C150");
    virtual void vfunc5(s32 idx) asm("func_8002C49C");
    virtual void vfunc6() asm("func_8002C2F0");
    virtual GolFontBase* vfunc10(s32 idx) asm("func_8002C2D8");
};
SIZE_ASSERT(Unk_800029A8, 0x28);

#endif
