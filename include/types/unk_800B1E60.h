#ifndef UNK_800B1E60_H
#define UNK_800B1E60_H

#pragma interface

#include "common.h"
#include "types/unk_800B1B40.h"

class Unk_800B6950;
class Unk_800B4A38;
class Unk_800D991C;
class Unk_801158A8;
class Unk_800CC5A0;

// Game state 7 (tu_8A2A0): the Controller Pak check at start-up ("MEMCARD.LDB"; screens "LIC0",
// "NC00" no controller, "MCB0").
class Unk_800B1E60 : public Unk_800B1B40 {
  public:
    /* 0x10 */ Unk_800B6950* ui;
    /* 0x14 */ Unk_800B4A38* ldb;
    /* 0x18 */ Unk_800D991C* unk18;
    /* 0x1C */ Unk_801158A8* unk1C;
    /* 0x20 */ Unk_800CC5A0* names;

    Unk_800B1E60() asm("__12Unk_800B1E60");
    virtual ~Unk_800B1E60();
    virtual void vfunc3() asm("func_800C1EC0");
    virtual void vfunc4() asm("func_800C220C");
    virtual void vfunc5() asm("func_800C2204");
    virtual void vfunc6(s32 dt) asm("func_800C2178");
};
SIZE_ASSERT(Unk_800B1E60, 0x24);

#endif
