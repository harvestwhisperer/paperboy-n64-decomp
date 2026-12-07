#ifndef UNK_8012D0D0_H
#define UNK_8012D0D0_H

#include "common.h"

class GolRenderDevice;

// A seg3 class (tu_10FA40, vtable D_8012D0D0): the scene's .maf resources (Unk_80003AD8).
// Only what main uses.
class Unk_8012D0D0 {
  public:
    /* 0x00 */ s32 unk0[4];
    /* 0x10 */ // vtable

    Unk_8012D0D0() asm("func_80147DA0");
    virtual ~Unk_8012D0D0();                                                              // func_80147D50
    virtual void vfunc2(GolRenderDevice* device, const char* name, s32 useBinaryParser) asm("func_80147710"); // loads `name`
    virtual void vfunc3() asm("func_80147CF8");

    void func_80147C70(s32 dt) asm("func_80147C70");  // advances every track by `dt`
};
SIZE_ASSERT(Unk_8012D0D0, 0x14);

#endif
