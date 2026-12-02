#ifndef UNK_800C2730_H
#define UNK_800C2730_H

#include "common.h"
#include "types/vector.h"

// One record of a `.BBB` file (func_800C2730, tu_8AB10): six floats, read in order.
struct Unk_800C2730 {
    /* 0x00 */ Vec3f unk0;
    /* 0x0C */ Vec3f unkC;
};
SIZE_ASSERT(Unk_800C2730, 0x18);

#endif
