#ifndef UNK_800B4F90_H
#define UNK_800B4F90_H

#include "common.h"
#include "types/unk_800B4B20.h"

// tu_98F50's vehicle (one instance D_8012765C).
class Unk_800B4F90 : public Unk_800B4B20 {
  public:
    /* 0x1E0 */ u8 pad1E0[0x460 - 0x1E0];

    void func_800D3638() asm("func_800D3638");
};

#endif
