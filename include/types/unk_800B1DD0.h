#ifndef UNK_800B1DD0_H
#define UNK_800B1DD0_H

#pragma interface

#include "common.h"
#include "types/unk_800B1B40.h"

class Unk_800B6950;
class Unk_800B4A38;
class Unk_800D991C;
class Unk_801158A8;
class Unk_800CC5A0;
class Unk_800E4044;

// Game state 1 (tu_89D80): the front end ("UI.LDB"), opening the screen GameSubContext::unk178
// asks for (licence, title, credits, ...).
class Unk_800B1DD0 : public Unk_800B1B40 {
  public:
    /* 0x10 */ Unk_800B6950* ui;
    /* 0x14 */ Unk_800B4A38* ldb;
    /* 0x18 */ Unk_800D991C* unk18;
    /* 0x1C */ Unk_801158A8* unk1C;
    /* 0x20 */ Unk_800CC5A0* names;
    /* 0x24 */ Unk_800E4044* unk24;

    Unk_800B1DD0() asm("__12Unk_800B1DD0");
    virtual ~Unk_800B1DD0();
    virtual void vfunc3() asm("func_800C19A0");
    virtual void vfunc4() asm("func_800C1D4C");
    virtual void vfunc5() asm("func_800C1D28");
    virtual void vfunc6(s32 dt) asm("func_800C1D30");
};
SIZE_ASSERT(Unk_800B1DD0, 0x28);

#endif
