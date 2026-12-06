#ifndef UNK_800F7678_H
#define UNK_800F7678_H

#include "common.h"
#include "types/vector.h"

class Unk_800B8BC8;
class Unk_800B9300;

// A 0x54-byte slot of tu_BE2F0's owner (D_80128720): a house of the route. Its round objects
// point at it (Unk_800B9300::slot) and up to two more register in `objs`.
struct Unk_800F7678_Entry {
    /* 0x00 */ s32 subscriber;
    /* 0x04 */ s32 delivered;
    /* 0x08 */ s32 bonus;        // the paper went in (tu_BD9A0's func_800F59C4)
    /* 0x0C */ u8 padC[8];
    /* 0x14 */ Vec3f unk14;
    /* 0x20 */ u32 objCountA;
    /* 0x24 */ u32 objCapA;      // grows by 20
    /* 0x28 */ Unk_800B9300** objsA;
    /* 0x2C */ u32 objCountB;
    /* 0x30 */ u32 objCapB;
    /* 0x34 */ Unk_800B9300** objsB;
    /* 0x38 */ u8 pad38[0x10];
    /* 0x48 */ Unk_800B8BC8* objs[2];
    /* 0x50 */ u32 objCount;

    void func_800F55C0(Unk_800B9300* obj) asm("func_800F55C0");
    void func_800F5708(Unk_800B9300* obj) asm("func_800F5708");
    void func_800F5858() asm("func_800F5858");
    void func_800F59C4(f32 dist) asm("func_800F59C4");
    void func_800F5CF8() asm("func_800F5CF8");
    void func_800F5E20(s32 id) asm("func_800F5E20");
    void func_800F5E98(s32 id) asm("func_800F5E98");
    void func_800F60D0(const char* name) asm("func_800F60D0");
    void func_800F6698(const char* key, s32 value) asm("func_800F6698");
};
SIZE_ASSERT(Unk_800F7678_Entry, 0x54);

// tu_BE2F0's object at D_80128720 (tu_CA860): func_800F7678 hands out its next free slot.
struct Unk_800F7678 {
    /* 0x000 */ u8 pad0[0xB20];
    /* 0xB20 */ s32 dirty;

    Unk_800F7678_Entry* func_800F7678() asm("func_800F7678");
    void func_800F7508(Unk_800B9300* obj) asm("func_800F7508");
    void func_800F75D8(Unk_800F7678_Entry* entry, Unk_800B8BC8* obj) asm("func_800F75D8");
};

#endif
