#ifndef UNK_801476D4_H
#define UNK_801476D4_H

#include "common.h"
#include "types/unk_800BCEE0.h"
#include "types/vector.h"

// seg3 (tu_10F9E0): a directional light, a colour and a unit direction (-z when constructed).
// Stand-in for tu_10F9E0's owner: only what tu_10B520 uses.
class Unk_801476D4 : public Unk_801215CC {
  public:
    /* 0x4 */ Vec3f dir;

    Unk_801476D4() asm("func_801476D4");
    void func_801476B0(Vec3f* dir) asm("func_801476B0");  // normalises `dir` into the light
};
SIZE_ASSERT(Unk_801476D4, 0x10);

#endif
