#ifndef UNK_800EF238_H
#define UNK_800EF238_H

#include "common.h"

class Unk_800B8BC8;

// tu_B4920 (worker G's): only what tu_BFF50 calls. The list of moving game objects that
// D_80129040 holds at 0x4 (constructor func_800EF238).
class Unk_800EF238 {
  public:
    void func_800EE6E8(Unk_800B8BC8* obj, s32 arg) asm("func_800EE6E8"); // the object moved
    void func_800EEF4C(Unk_800B8BC8* obj) asm("func_800EEF4C");           // adds it
    void func_800EF01C(Unk_800B8BC8* obj) asm("func_800EF01C");           // removes it
};

#endif
