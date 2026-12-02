#ifndef UNK_801113AC_H
#define UNK_801113AC_H

#pragma interface

#include "common.h"

// Two zeroed words; an element of Unk_801113AC.
class Unk_8011141C {
  public:
    /* 0x0 */ s32 unk0;
    /* 0x4 */ s32 unk4;

    Unk_8011141C() {
        unk0 = 0;
        unk4 = 0;
    }
    ~Unk_8011141C() {
    }
    void func_801113EC() {
        unk0 = 0;
        unk4 = 0;
    }
};
SIZE_ASSERT(Unk_8011141C, 0x8);

// A value with a requested and a current state (tu_D9670), embedded at 0x38 of tu_BFF50's
// class: `flags` 0x8/0x10 mirror bit 0 of the current value, 0x20 is set while the two differ.
class Unk_801113AC {
  public:
    /* 0x00 */ Unk_8011141C unk0[2];
    /* 0x10 */ s32 cur;
    /* 0x14 */ s32 next;
    /* 0x18 */ u32 flags;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;

    Unk_801113AC() asm("func_801113AC");
    ~Unk_801113AC();

    s32 func_80111290() asm("func_80111290");
    void func_8011129C(s32 value) asm("func_8011129C");
    s32 func_801112CC() asm("func_801112CC");
    void func_801112D8(s32 value) asm("func_801112D8");
    void func_8011133C() asm("func_8011133C");
};
SIZE_ASSERT(Unk_801113AC, 0x24);

#endif
