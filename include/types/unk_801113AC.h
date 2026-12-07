#ifndef UNK_801113AC_H
#define UNK_801113AC_H

#pragma interface

#include "common.h"

class Unk_800B8BC8;

// One link of a game object in a band of the collision grid (Unk_800EF238): its neighbours,
// sorted by their low x (tu_D9670).
class Unk_8011141C {
  public:
    /* 0x0 */ Unk_800B8BC8* prev;
    /* 0x4 */ Unk_800B8BC8* next;

    Unk_8011141C() {
        prev = 0;
        next = 0;
    }
    ~Unk_8011141C() {
    }
    void func_801113EC() {
        prev = 0;
        next = 0;
    }
};
SIZE_ASSERT(Unk_8011141C, 0x8);

// tu_D9670: a game object's place in the collision grid (Unk_800B8BC8 at 0x38): one link for
// the even and one for the odd bands, the current and the requested band, and flags (0x8:
// current band even, 0x10: odd, 0x20: the requested band differs; 0x1: moved, 0x2: removed).
class Unk_801113AC {
  public:
    /* 0x00 */ Unk_8011141C nodes[2];
    /* 0x10 */ s32 cur;
    /* 0x14 */ s32 next;
    /* 0x18 */ u32 flags;
    /* 0x1C */ Unk_800B8BC8* last; // the object of its last contact
    /* 0x20 */ u32 lastTime;      // the grid's clock (Unk_800EF238::unk4) then

    Unk_801113AC() asm("__12Unk_801113AC");
    ~Unk_801113AC();

    s32 func_80111290() asm("func_80111290");
    void func_8011129C(s32 value) asm("func_8011129C");
    s32 func_801112CC() asm("func_801112CC");
    void func_801112D8(s32 value) asm("func_801112D8");
    void func_8011133C() asm("func_8011133C");
};
SIZE_ASSERT(Unk_801113AC, 0x24);

#endif
