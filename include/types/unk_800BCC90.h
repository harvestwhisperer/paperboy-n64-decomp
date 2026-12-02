#ifndef UNK_800BCC90_H
#define UNK_800BCC90_H

#include "common.h"

// tu_E5AB0's class (worker S1's) made by the platform factory's vfunc7 for a track object's
// BDB file (tu_90C10): only what tu_90C10 calls is declared here.
class Unk_800BCC90 {
  public:
    /* 0x00 */ u8 pad0[0x28];
    /* 0x28 */ // vtable

    virtual ~Unk_800BCC90();                                                 // func_8011EF88
    virtual void vfunc2(const char* path, s32 binary) asm("func_8011D6D0"); // loads
    virtual void vfunc3() asm("func_8011EE50");                             // releases
};
SIZE_ASSERT(Unk_800BCC90, 0x2C);

#endif
