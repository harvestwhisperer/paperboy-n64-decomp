#ifndef UNK_801113AC_H
#define UNK_801113AC_H

#include "common.h"

// tu_D9670 (worker E's): only what tu_BFF50 needs to embed one in the game-object base.
// Two 8-byte elements (func_8011141C builds one), two ids (-1 when built) and a flag word.
struct Unk_801113AC_Elem {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ s32 unk4;

    Unk_801113AC_Elem() asm("func_8011141C");
    ~Unk_801113AC_Elem();
};
SIZE_ASSERT(Unk_801113AC_Elem, 0x8);

class Unk_801113AC {
  public:
    /* 0x00 */ Unk_801113AC_Elem elems[2];
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 flags;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;

    Unk_801113AC() asm("func_801113AC");
    ~Unk_801113AC();
};
SIZE_ASSERT(Unk_801113AC, 0x24);

#endif
