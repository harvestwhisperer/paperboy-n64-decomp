#ifndef UNK_8012D0D0_H
#define UNK_8012D0D0_H

#include "common.h"

class GolRenderDevice;
class Unk_801216E4;
class Unk_80148174;

// A seg3 class (tu_10FA40, vtable D_8012D0D0): the scene's .maf resources (Unk_80003AD8).
// Only what main uses.
class Unk_8012D0D0 {
  public:
    /* 0x00 */ Unk_801216E4* keys;
    /* 0x04 */ u32 keyCount;
    /* 0x08 */ Unk_80148174* tracks;
    /* 0x0C */ u32 trackCount;
    /* 0x10 */ // vtable

    Unk_8012D0D0() asm("func_80147DA0");
    virtual ~Unk_8012D0D0();                                                              // func_80147D50
    virtual void vfunc2(GolRenderDevice* device, const char* name, s32 useBinaryParser) asm("func_80147710"); // loads `name`
    virtual void vfunc3() asm("func_80147CF8");
};
SIZE_ASSERT(Unk_8012D0D0, 0x14);

#endif
