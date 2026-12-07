#ifndef UNK_80113180_H
#define UNK_80113180_H

#include "common.h"
#include "types/vector.h"

// tu_D9920's 0x30-byte element (the `.OBB` holders' unk10 array): a set of points of a game
// object (Unk_800B8BC8::items); func_80112BE0 gives point `i` in the world. Only what tu_B38C0
// and tu_C2F00 use.
class Unk_80113180 {
  public:
    /* 0x00 */ u8 pad0[0xF];
    /* 0x0F */ u8 count;
    /* 0x10 */ u8 pad10[0x20];

    Unk_80113180() asm("func_80113180");
    ~Unk_80113180();
    void func_80112BE0(s32 i, Vec3f* out) asm("func_80112BE0");
    void func_80112E90(Unk_80113180* src) asm("func_80112E90"); // copies src into it
};
SIZE_ASSERT(Unk_80113180, 0x30);

#endif
