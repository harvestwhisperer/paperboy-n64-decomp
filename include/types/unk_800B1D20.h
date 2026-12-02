#ifndef UNK_800B1D20_H
#define UNK_800B1D20_H

#pragma interface

#include "common.h"
#include "types/unk_800B1B40.h"

class Unk_800B6950;
class Unk_800B4A38;
class Unk_800D991C;
class Unk_801158A8;
class Unk_800CC5A0;

// Game state 4 (tu_89A50): the pre-game screen ("PREGAME.LDB", screen "NEIG").
class Unk_800B1D20 : public Unk_800B1B40 {
  public:
    /* 0x10 */ Unk_800B6950* ui;
    /* 0x14 */ Unk_800B4A38* ldb;
    /* 0x18 */ Unk_800D991C* unk18;
    /* 0x1C */ Unk_801158A8* unk1C;
    /* 0x20 */ Unk_800CC5A0* names;

    Unk_800B1D20() asm("__12Unk_800B1D20");
    virtual ~Unk_800B1D20();
    virtual void vfunc3() asm("func_800C1670");
    virtual void vfunc4() asm("func_800C1864");
    virtual void vfunc5() asm("func_800C1840");
    virtual void vfunc6(s32 dt) asm("func_800C1848");
};
SIZE_ASSERT(Unk_800B1D20, 0x24);

#endif
