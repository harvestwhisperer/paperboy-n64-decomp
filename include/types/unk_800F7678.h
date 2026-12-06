#ifndef UNK_800F7678_H
#define UNK_800F7678_H

#include "common.h"
#include "types/vector.h"

class Unk_800B8BC8;
class Unk_800B9300;

// A 0x54-byte slot of tu_BE2F0's owner (D_80128720); round objects point at theirs
// (Unk_800B9300::unk110) and up to two register in it.
struct Unk_800F7678_Entry {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ u8 padC[8];
    /* 0x14 */ Vec3f unk14;
    /* 0x20 */ u8 pad20[0x28];
    /* 0x48 */ Unk_800B8BC8* objs[2];
    /* 0x50 */ u32 objCount;

    void func_800F60D0(const char* name) asm("func_800F60D0");
    void func_800F6698(const char* key, s32 value) asm("func_800F6698");
};
SIZE_ASSERT(Unk_800F7678_Entry, 0x54);

// tu_BE2F0's object at D_80128720 (tu_CA860): func_800F7678 hands out its next free slot.
struct Unk_800F7678 {
    Unk_800F7678_Entry* func_800F7678() asm("func_800F7678");
    void func_800F7508(Unk_800B9300* obj) asm("func_800F7508");
    void func_800F75D8(Unk_800F7678_Entry* entry, Unk_800B8BC8* obj) asm("func_800F75D8");
};

#endif
