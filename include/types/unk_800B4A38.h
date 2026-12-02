#ifndef UNK_800B4A38_H
#define UNK_800B4A38_H

#include "common.h"
#include "types/unk_800B47B0.h"

// tu_98090's reader of a state's level database (`UI.LDB`, `PREGAME.LDB`, `CINEMA.LDB`, ...;
// constructor func_800CFFC0, instance D_80127530). Owned by S2; only what seg2's game states
// use is here.
class Unk_800B4A38 : public Unk_800B47B0 {
  public:
    /* 0x48 */ s32 unk48;
    /* 0x4C */ u8 pad4C[0x6C - 0x4C];
    /* 0x6C */ char name[8];  // the database's name ("UI", "PREGAME", ...)

    Unk_800B4A38() asm("func_800CFFC0");
    virtual void vfunc1() asm("func_800CFE7C");
    virtual s32 vfunc2() asm("func_800D0040");
};
SIZE_ASSERT(Unk_800B4A38, 0x74);

#endif
