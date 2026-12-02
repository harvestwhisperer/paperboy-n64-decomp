#ifndef UNK_800B56C8_H
#define UNK_800B56C8_H

#include "common.h"
#include "types/unk_800B55D8.h"

class Unk_800B4B20;

// The rider's input handler (tu_9CD20): vfunc3 drains the input queue into the round object
// unk68 (an Unk_800B4B20: steering values, its slots 63..78), the bike (D_8012765C) and the
// player. Built by tu_86D20 (0x6C bytes).
class Unk_800B56C8 : public Unk_800B55D8 {
  public:
    /* 0x68 */ Unk_800B4B20* unk68;

    void vfunc1() asm("func_800D4C68");
    void vfunc2() asm("func_800D4C58");
    s32 vfunc3() asm("func_800D4940");
    void vfunc4(s32 a) asm("func_800D4C18");
    void vfunc5() asm("func_800D4C60");
};
SIZE_ASSERT(Unk_800B56C8, 0x6C);

#endif
