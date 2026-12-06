#ifndef UNK_801113AC_H
#define UNK_801113AC_H

#include "common.h"

class Unk_800B8BC8;

// One link of a game object in a band of the collision grid (Unk_800EF238): its neighbours,
// sorted by their low x (tu_D9670).
struct Unk_8011141C {
    /* 0x0 */ Unk_800B8BC8* prev;
    /* 0x4 */ Unk_800B8BC8* next;
};

// tu_D9670: a game object's place in the collision grid (Unk_800B8BC8 at 0x38): one link for
// the even and one for the odd bands, the first and last band it covers and flags (0x8: first
// band even, 0x10: odd, 0x20: covers two bands; 0x1: moved, 0x2: removed). Only what
// tu_B4920 uses is here.
class Unk_801113AC {
  public:
    /* 0x00 */ Unk_8011141C nodes[2];
    /* 0x10 */ s32 lo;
    /* 0x14 */ s32 hi;
    /* 0x18 */ u32 flags;
    /* 0x1C */ Unk_800B8BC8* last; // the object of its last contact
    /* 0x20 */ u32 lastTime;      // the grid's clock (Unk_800EF238::unk4) then

    Unk_801113AC() asm("func_801113AC");
    ~Unk_801113AC();

    s32 func_80111290() asm("func_80111290");
    void func_8011129C(s32 band) asm("func_8011129C");
    s32 func_801112CC() asm("func_801112CC");
    void func_801112D8(s32 band) asm("func_801112D8");
    void func_8011133C() asm("func_8011133C");
};
SIZE_ASSERT(Unk_801113AC, 0x24);

#endif
