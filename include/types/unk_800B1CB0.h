#ifndef UNK_800B1CB0_H
#define UNK_800B1CB0_H

#pragma interface

#include "common.h"
#include "types/unk_800B1B40.h"

class Unk_800B6950;
class Unk_800B4A38;
class Unk_800D991C;
class Unk_801158A8;
class Unk_800CC5A0;
class Unk_800EADD0;

// Game state 5 (tu_89500): a level ("MT.LDB"); runs without seg3 (vfunc1).
class Unk_800B1CB0 : public Unk_800B1B40 {
  public:
    /* 0x10 */ Unk_800B6950* ui;
    /* 0x14 */ Unk_800B4A38* ldb;
    /* 0x18 */ Unk_800D991C* unk18;
    /* 0x1C */ Unk_801158A8* unk1C;
    /* 0x20 */ Unk_800CC5A0* names;
    /* 0x24 */ Unk_800EADD0* unk24;  // only on the first level of a game

    Unk_800B1CB0() asm("__12Unk_800B1CB0");
    virtual s32 vfunc1() asm("func_800C165C");
    virtual ~Unk_800B1CB0();
    virtual void vfunc3() asm("func_800C1120");
    virtual void vfunc4() asm("func_800C1444");
    virtual void vfunc5() asm("func_800C1588");
    virtual void vfunc6(s32 dt) asm("func_800C1590");
    virtual s32 vfunc7() asm("func_800C1654");
    virtual s32 vfunc8() asm("func_800C164C");
};
SIZE_ASSERT(Unk_800B1CB0, 0x28);

#endif
