#ifndef UNK_800B57B8_H
#define UNK_800B57B8_H

#include "common.h"
#include "types/unk_800B55D8.h"

class Unk_800B6950;

// The menus' input handler (tu_9E2B0): vfunc3 drains the input queue into the UI hub
// (D_80128010, func_800DD8D8) as navigation codes. Built by tu_86D20 (0x70 bytes).
class Unk_800B57B8 : public Unk_800B55D8 {
  public:
    /* 0x68 */ Unk_800B6950* unk68;
    /* 0x6C */ s32 unk6C;

    void vfunc1() asm("func_800D60E8");
    void vfunc2() asm("func_800D60E0");
    s32 vfunc3() asm("func_800D5ED0");
    void vfunc4(s32 a) asm("func_800D60D0");
    void vfunc5() asm("func_800D60D8");

    void func_800D6148(s32 value) asm("func_800D6148");
};
SIZE_ASSERT(Unk_800B57B8, 0x70);

#endif
