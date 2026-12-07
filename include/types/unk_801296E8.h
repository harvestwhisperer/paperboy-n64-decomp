#ifndef UNK_801296E8_H
#define UNK_801296E8_H

#include "common.h"

// Stand-in by pass 6's worker A (tu_F5C80) for tu_F5430's scene-element base class (vtable
// D_801296E8), which worker B owns: only what tu_F5C80 needs. Its data comes before the vptr.
class Unk_801296E8 {
  public:
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ // vptr

    Unk_801296E8() asm("func_8012D5E8");
    virtual ~Unk_801296E8();
    virtual void vfunc2() asm("func_8012D59C");
    virtual void vfunc3() asm("func_8012D564");
    virtual void vfunc4() asm("func_8012D52C");
    virtual void vfunc5() asm("func_8012D4F4");
    virtual void vfunc6() asm("func_8012D4BC");
    virtual void vfunc7() asm("func_8012D4B4"); // back to the start state (an effect turned off)
};
SIZE_ASSERT(Unk_801296E8, 0x14);

#endif
