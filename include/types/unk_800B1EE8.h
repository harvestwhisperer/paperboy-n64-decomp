#ifndef UNK_800B1EE8_H
#define UNK_800B1EE8_H

#pragma interface

#include "common.h"
#include "types/unk_800B1B40.h"

class Unk_800B6950;
class Unk_800B4A38;
class Unk_800D991C;
class Unk_801158A8;
class Unk_800CC5A0;
class Unk_800B4960;

// Game state 3 (tu_8A720): the paper screen ("PAPER.LDB", the level's `LEVELS\<name>.LDB` with
// "STBASIC"; screen "SPNP").
class Unk_800B1EE8 : public Unk_800B1B40 {
  public:
    /* 0x10 */ Unk_800B6950* ui;
    /* 0x14 */ Unk_800B4A38* ldb;
    /* 0x18 */ Unk_800D991C* unk18;
    /* 0x1C */ Unk_801158A8* unk1C;
    /* 0x20 */ Unk_800CC5A0* names;
    /* 0x24 */ Unk_800B4960* unk24;

    Unk_800B1EE8() asm("__12Unk_800B1EE8");
    virtual ~Unk_800B1EE8();
    virtual void vfunc3() asm("func_800C2340");
    virtual void vfunc4() asm("func_800C25D4");
    virtual void vfunc5() asm("func_800C25B0");
    virtual void vfunc6(s32 dt) asm("func_800C25B8");
};
SIZE_ASSERT(Unk_800B1EE8, 0x28);

#endif
