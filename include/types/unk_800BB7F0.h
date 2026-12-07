#ifndef UNK_800BB7F0_H
#define UNK_800BB7F0_H

#include "common.h"
#include "types/unk_800BB200.h"
#include "types/unk_800EFF10.h"

// tu_D6F50's behaviour: two ground probes and an update that does nothing (its constructor
// leaves the base's kind, 0x27).
class Unk_800BB7F0 : public Unk_800BB200 {
  public:
    /* 0x0C */ Unk_800EFEBC probe0;
    /* 0x78 */ Unk_800EFEBC probe1;

    ~Unk_800BB7F0();
    Unk_800BB7F0() asm("__12Unk_800BB7F0");
    virtual void vfunc4(s32 dt) asm("func_8010EBD8");
};
SIZE_ASSERT(Unk_800BB7F0, 0xE4);

#endif
