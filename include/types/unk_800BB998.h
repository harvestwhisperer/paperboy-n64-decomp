#ifndef UNK_800BB998_H
#define UNK_800BB998_H

#include "common.h"
#include "types/unk_800BB200.h"
#include "types/unk_800EFF10.h"

// tu_D85A0's behaviour (kind 0x28), with a ground probe.
class Unk_800BB998 : public Unk_800BB200 {
  public:
    /* 0x0C */ Unk_800EFEBC probe;
    /* 0x78 */ u8 pad78[0x8C - 0x78];

    virtual void vfunc3() asm("func_80110968");
    virtual void vfunc4(s32 dt) asm("func_801101C0");
    ~Unk_800BB998();
    Unk_800BB998() asm("__12Unk_800BB998");
};
SIZE_ASSERT(Unk_800BB998, 0x8C);

#endif
