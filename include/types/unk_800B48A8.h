#ifndef UNK_800B48A8_H
#define UNK_800B48A8_H

// The inline members are emitted (global) in tu_96380 only.
#pragma interface

#include "common.h"

// One slot of Unk_800B48A8: a name of up to 12 characters (not terminated when full) and its
// value (NULL: free).
struct Unk_800B48A8_Entry {
    /* 0x00 */ char name[12];
    /* 0x0C */ void* value;
};
SIZE_ASSERT(Unk_800B48A8_Entry, 0x10);

// tu_96380: seg2's name table, GolNameTable (main tu_25690) with 12-character names and a
// capacity rounded up to a prime: open addressing, asserts on a duplicate name or a full table.
// Base of the tables in tu_90C10, tu_A2C70, tu_B38C0 and tu_BA380.
class Unk_800B48A8 {
  public:
    /* 0x00 */ Unk_800B48A8_Entry* entries;
    /* 0x04 */ u32 capacity;
    /* 0x08 */ // vtable

    virtual ~Unk_800B48A8();
    virtual void vfunc2(u32 size) asm("func_800CE2A4");
    virtual void vfunc3() asm("func_800CE26C");

    Unk_800B48A8() asm("func_800CE388");

    void func_800CDFA0(void* value, char* out) asm("func_800CDFA0");
    void* func_800CE004(const char* name) asm("func_800CE004");
    void func_800CE10C(const char* name, void* value) asm("func_800CE10C");
    s32 func_800CE3A4() asm("func_800CE3A4");
    u32 func_800CE3B0(const char* name) asm("func_800CE3B0");
};
SIZE_ASSERT(Unk_800B48A8, 0xC);

#endif
