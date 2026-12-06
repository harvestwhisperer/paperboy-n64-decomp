#ifndef UNK_800EFEBC_H
#define UNK_800EFEBC_H

#include "common.h"

// tu_B78F0's 0x6C-byte object (constructor func_800EFEBC, no vtable). Owned by tu_B78F0's
// worker; defined here (worker P, pass 4) only as the bike's members (Unk_800B4F90 0x2DC).
class Unk_800EFEBC {
  public:
    /* 0x00 */ u8 pad0[0x6C];

    Unk_800EFEBC() asm("func_800EFEBC");
};
SIZE_ASSERT(Unk_800EFEBC, 0x6C);

#endif
