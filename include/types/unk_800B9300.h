#ifndef UNK_800B9300_H
#define UNK_800B9300_H

// tu_C2F00 (worker R2's): only what tu_C2E50 needs. The vtable is still asm there.
#pragma interface

#include "common.h"
#include "types/unk_800B8BC8.h"

// The game object of tu_C2F00 (vtable D_800B9300, constructor func_80101E00): an
// Unk_800B8BC8 with fields up to at least 0x148 (its constructor clears them) and three more
// virtuals.
class Unk_800B9300 : public Unk_800B8BC8 {
  public:
    /* 0xD4 */ u8 padD4[0x14C - 0xD4];

    Unk_800B9300() asm("func_80101E00");
    virtual ~Unk_800B9300();
    void vfunc24() asm("func_800FB21C");
    void vfunc26(s32 steps) asm("func_800FB360");
    virtual void vfunc57() asm("func_80101C78");
    virtual void vfunc58() asm("func_800FFCF4");
    virtual void vfunc59() asm("func_80100E50");
};

#endif
