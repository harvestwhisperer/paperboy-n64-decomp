#ifndef UNK_800B4F90_H
#define UNK_800B4F90_H

#include "common.h"

// tu_98F50's class (vtable D_800B4F90), the round's camera at D_8012765C. This definition holds
// what the player's code (tu_9E530, tu_CA860) uses; tu_98F50's (and tu_984C0's) owner holds the
// rest.
class Unk_800B4F90 {
  public:
    /* 0x000 */ u8 pad0[0x2C8];
    /* 0x2C8 */ f32 unk2C8;

    void func_800D0338(f32 a1) asm("func_800D0338"); // tu_984C0: sets the f32 at 0x1D8
    void func_800D3638() asm("func_800D3638");
};

#endif
