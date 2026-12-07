#ifndef UNK_800CC5A0_H
#define UNK_800CC5A0_H

// The inline members are emitted (global) in tu_94390 only.
#pragma interface

#include "common.h"

class Unk_800B8BC8;

// A name's hash and its object.
struct Unk_800CC5A0_Pair {
    /* 0x0 */ s32 hash;
    /* 0x4 */ Unk_800B8BC8* value;
};
SIZE_ASSERT(Unk_800CC5A0_Pair, 0x8);

// tu_94390: a table of game objects (UI elements among them) by name, kept sorted by the name's hash (the name's bytes, last
// first, shifted in a byte at a time) and searched by bisection; grows by 20. Built with
// ("NULL", 0); its instance is D_80127310.
class Unk_800CC5A0 {
  public:
    /* 0x0 */ Unk_800CC5A0_Pair** pairs;
    /* 0x4 */ s32 count;
    /* 0x8 */ s32 capacity;

    void func_800CBFB0(const char* name, Unk_800B8BC8* value) asm("func_800CBFB0");
    void func_800CC104(s32 hash, Unk_800B8BC8* value) asm("func_800CC104");
    static void func_800CC224(Unk_800CC5A0_Pair** pairs, Unk_800CC5A0_Pair* pair, s32 count) asm("func_800CC224");
    Unk_800CC5A0_Pair* func_800CC29C(const char* name) asm("func_800CC29C");
    Unk_800CC5A0_Pair* func_800CC358(s32 hash) asm("func_800CC358");
    Unk_800B8BC8* func_800CC3B8(const char* name) asm("func_800CC3B8");
    Unk_800B8BC8* func_800CC420(s32 hash) asm("func_800CC420");
    void func_800CC440() asm("func_800CC440");
    s32 func_800CC4AC(const char* name) asm("func_800CC4AC");
    ~Unk_800CC5A0();
    Unk_800CC5A0() asm("func_800CC5A0");
};
SIZE_ASSERT(Unk_800CC5A0, 0xC);

#endif
