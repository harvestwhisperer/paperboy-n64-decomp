#ifndef UNK_800BC640_H
#define UNK_800BC640_H

#include "common.h"
#include "types/unk_800BC580.h"

// A world object of one track object (tu_E0080), not drawn; links each material to its D_80129050 entry.
class Unk_800BC640 : public Unk_800BC580 {
  public:
    Unk_800BC640() asm("__12Unk_800BC640");
    s32 vfunc4() asm("func_80117CA0");
    s32 vfunc3(s32 steps) asm("func_80117CA8");
    void vfunc2() asm("func_80117CB0");
    ~Unk_800BC640();
    s32 vfunc6(Unk_800C79C0* desc, u8 variant, s32 binary) asm("func_80117CF8");
};
SIZE_ASSERT(Unk_800BC640, 0x18);

#endif
