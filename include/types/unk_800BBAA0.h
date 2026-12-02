#ifndef UNK_800BBAA0_H
#define UNK_800BBAA0_H

#include "common.h"

class Unk_800C87D8;

// The base of seg2's world objects (the tu_DE960 family and tu_E1460's): the track object it
// drives, then the vtable. Its virtuals do nothing here.
class Unk_800BBAA0 {
  public:
    /* 0x00 */ Unk_800C87D8* obj;
    /* 0x04 */ // vtable

    Unk_800BBAA0() asm("__12Unk_800BBAA0");
    virtual void vfunc1() asm("func_801139D8");
    virtual void vfunc2() asm("func_801139D0");         // releases what vfunc6 made
    virtual s32 vfunc3(s32 steps) asm("func_801139C8"); // advances by `steps` frames
    virtual s32 vfunc4() asm("func_801139C0");          // draws
    virtual ~Unk_800BBAA0();

    Unk_800C87D8* func_80113A28() asm("func_80113A28");
};
SIZE_ASSERT(Unk_800BBAA0, 0x8);

#endif
