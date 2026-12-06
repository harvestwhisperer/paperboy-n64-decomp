#ifndef UNK_800F7678_H
#define UNK_800F7678_H

#include "common.h"
#include "types/vector.h"

// A 0x54-byte slot of tu_BE2F0's owner (D_80128720): only what tu_8F360's reader uses.
struct Unk_800F7678_Entry {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ Vec3f unk14;

    void func_800F60D0(const char* name) asm("func_800F60D0");
    void func_800F6698(const char* key, s32 value) asm("func_800F6698");
};

// tu_BE2F0's object at D_80128720 (tu_CA860): func_800F7678 hands out its next free slot.
struct Unk_800F7678 {
    Unk_800F7678_Entry* func_800F7678() asm("func_800F7678");
    u8 func_800F77A0() asm("func_800F77A0");
};

#endif
