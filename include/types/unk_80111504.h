#ifndef UNK_80111504_H
#define UNK_80111504_H

#include "common.h"
#include "types/unk_800EF238.h"

// tu_D9810 (worker E's): only what tu_BFF50 needs. The object D_80129040 points to
// (constructor func_80111504): the moving-object list at 0x4.
class Unk_80111504 {
  public:
    /* 0x0 */ s32 unk0;
    /* 0x4 */ Unk_800EF238 list;
};

#endif
