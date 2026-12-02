#ifndef UTIL_UNK_80004668_H
#define UTIL_UNK_80004668_H

#include "common.h"

// One interned string: its copy in the pool and the next entry of its bucket.
struct Unk_80004668_Entry {
    /* 0x00 */ char* str;
    /* 0x04 */ Unk_80004668_Entry* next;
};

// What func_80042BB8 reports.
struct Unk_80004668_Stats {
    /* 0x00 */ s32 usedBuckets;
    /* 0x04 */ s32 longestChain;
    /* 0x08 */ f32 averageChain;
    /* 0x0C */ s32 poolUsed;
};

// A string intern table: an ELF-hash table of `bucketCount` chains whose strings are copied
// into one pool of `poolSize` bytes, allocated by vfunc3 from the heap D_80076380.
class Unk_80004668 {
  public:
    /* 0x00 */ Unk_80004668_Entry** buckets;
    /* 0x04 */ char* pool;
    /* 0x08 */ char* poolEnd;
    /* 0x0C */ s32 bucketCount;
    /* 0x10 */ u32 poolSize;
    /* 0x14 */ Unk_80004668_Entry* unk14;
    /* 0x18 */ u8 allocated;
    /* 0x1C */ // vtable

    virtual void vfunc1() asm("func_80042E9C");
    virtual Unk_80004668_Entry* vfunc2(Unk_80004668_Entry** bucket, const char* str) asm("func_80042CAC");
    virtual s32 vfunc3(s32 bucketCount, u32 poolSize) asm("func_80042FCC");
    virtual s32 vfunc4() asm("func_80042F30");

    Unk_80004668();
    ~Unk_80004668();
    Unk_80004668_Entry* func_80042A50(const char* str) asm("func_80042A50");
    void func_80042BB8(Unk_80004668_Stats* stats) asm("func_80042BB8");
    const char* func_80042C90(Unk_80004668_Entry* entry) asm("func_80042C90");
    Unk_80004668_Entry* func_80042D68(const char* str) asm("func_80042D68");
    u32 func_80042E3C(const char* str) asm("func_80042E3C");
    void func_800430C8() asm("func_800430C8");
    static void func_80043174(s32 heapId) asm("func_80043174");
    void func_80043180(Unk_80004668_Entry* entry) asm("func_80043180");
    void func_80043188(const char* str) asm("func_80043188");
    Unk_80004668_Entry* func_800431B0() asm("func_800431B0");
    u8 func_800431BC() asm("func_800431BC");
};
SIZE_ASSERT(Unk_80004668, 0x20);

#endif
