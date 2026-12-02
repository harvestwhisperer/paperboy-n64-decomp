#ifndef UNK_800CB588_H
#define UNK_800CB588_H

// The inline members of the two element classes are emitted (global) in tu_93480 only.
#pragma interface

#include "common.h"

class Unk_800CB588;

// tu_93480: an 8-byte element of Unk_800CB588's shared pool, two words (-1, 0 when built).
class Unk_800CB768 {
  public:
    /* 0x0 */ s32 unk0;
    /* 0x4 */ s32 unk4;

    Unk_800CB768() asm("func_800CB768");
    ~Unk_800CB768();
};
SIZE_ASSERT(Unk_800CB768, 0x8);

// tu_93480: one 0x18-byte entry of Unk_800CB588: a run of `count` pool elements, a cursor over
// them and two floats.
class Unk_800CB710 {
  public:
    /* 0x00 */ s32 count;
    /* 0x04 */ Unk_800CB768* items;
    /* 0x08 */ s32 cursor;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ f32 unk10[2];

    Unk_800CB710() asm("func_800CB710");
    ~Unk_800CB710();
    void func_800CB6E4() asm("func_800CB6E4");
    void func_800CB6A0() asm("func_800CB6A0");
    void func_800CB698() asm("func_800CB698");
    Unk_800CB768* func_800CB664() asm("func_800CB664");
    void func_800CB5CC(s32 a, s32 b) asm("func_800CB5CC");
};
SIZE_ASSERT(Unk_800CB710, 0x18);

// tu_93480: an array of entries (Unk_800CB710) walked by a cursor, whose elements come from a
// pool of Unk_800CB768 in the last-constructed instance (D_801272E0).
class Unk_800CB588 {
  public:
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 count;
    /* 0x08 */ Unk_800CB710* entries;
    /* 0x0C */ s32 cur;
    /* 0x10 */ s32 sub;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 done;
    /* 0x1C */ s32 poolSize;
    /* 0x20 */ Unk_800CB768* pool;
    /* 0x24 */ s32 poolUsed;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;

    void func_800CB0A0() asm("func_800CB0A0");
    void func_800CB1AC(s32 a, s32 b) asm("func_800CB1AC");
    void func_800CB258(f32* v) asm("func_800CB258");
    void func_800CB2A0() asm("func_800CB2A0");
    void func_800CB2A8(s32 a, s32 b) asm("func_800CB2A8");
    Unk_800CB710* func_800CB2B4() asm("func_800CB2B4");
    Unk_800CB710* func_800CB344() asm("func_800CB344");
    void func_800CB374() asm("func_800CB374");
    s32 func_800CB380() asm("func_800CB380");
    s32 func_800CB38C(s32 a, s32 b) asm("func_800CB38C");
    void func_800CB400() asm("func_800CB400");
    void func_800CB434(Unk_800CB768* items, s32 count) asm("func_800CB434");
    Unk_800CB768* func_800CB43C(s32 n) asm("func_800CB43C");
    void func_800CB45C(s32 count, s32 poolSize) asm("func_800CB45C");
    void func_800CB554() asm("func_800CB554");
    ~Unk_800CB588();
    Unk_800CB588() asm("func_800CB588");
};
SIZE_ASSERT(Unk_800CB588, 0x30);

#endif
