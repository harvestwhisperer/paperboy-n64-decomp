#ifndef UNK_80112BE0_H
#define UNK_80112BE0_H

// Owned by tu_D9920 (E, phase 7 pass 4). R2 defines what tu_C2F00 uses.

#include "common.h"
#include "types/vector.h"

// A set of points of a round object (0x30 bytes; Unk_800B8BC8::points): func_80112BE0 gives
// point `i` in the world.
struct Unk_80112BE0 {
    /* 0x00 */ u8 pad0[0xF];
    /* 0x0F */ u8 count;
    /* 0x10 */ u8 pad10[0x20];

    void func_80112BE0(s32 i, Vec3f* out) asm("func_80112BE0");
};
SIZE_ASSERT(Unk_80112BE0, 0x30);

#endif
