#ifndef UNK_800BCC90_H
#define UNK_800BCC90_H

#include "common.h"

// A seg2 class (tu_E5AB0, vtable D_800BCC90) that the platform factory creates
// (Unk_80003278::vfunc7) and deletes (vfunc20), and the scene's .bdf resources
// (Unk_80003AD8). Only what main uses: the owner extends it.
class Unk_800BCC90 {
  public:
    /* 0x00 */ s32 unk0[10];
    /* 0x28 */ // vtable

    Unk_800BCC90() asm("func_8011EFD8");
    virtual ~Unk_800BCC90();                                             // func_8011EF88
    virtual void vfunc2(const char* name, s32 useBinaryParser) asm("func_8011D6D0"); // loads `name`
    virtual void vfunc3() asm("func_8011EE50");
};
SIZE_ASSERT(Unk_800BCC90, 0x2C);

#endif
