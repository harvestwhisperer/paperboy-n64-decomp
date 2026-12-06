#ifndef UNK_800F7678_H
#define UNK_800F7678_H

#include "common.h"
#include "types/vector.h"
#include "types/unk_8004a6ac.h"

// A 0x54-byte slot of tu_BE2F0's owner (D_80128720): only what tu_8F360's reader uses.
struct Unk_800F7678_Entry {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ Vec3f unk14;

    void func_800F60D0(const char* name) asm("func_800F60D0");
    void func_800F6698(const char* key, s32 value) asm("func_800F6698");
};

// tu_BE2F0's object at D_80128720 (tu_CA860): func_800F7678 hands out its next free slot.
struct Unk_800F7678 {
    /* 0x000 */ u8 count; // func_800F77A0
    /* 0x001 */ u8 pad1[0xB03];
    /* 0xB04 */ u8 unkB04;
    /* 0xB05 */ u8 unkB05; // counted by func_800F6A30
    /* 0xB06 */ u8 unkB06;
    /* 0xB07 */ u8 unkB07;
    /* 0xB08 */ s8 unkB08[8]; // func_800F6ED0(i), set by func_800F6EC4
    /* 0xB10 */ s32 unkB10;    // tokens 0x48/0x49 of a .UDB
    /* 0xB14 */ s32 unkB14;
    /* 0xB18 */ s32 unkB18;
    /* 0xB1C */ s32 unkB1C;
    /* 0xB20 */ s32 unkB20;
    /* 0xB24 */ s32 unkB24;

    Unk_800F7678_Entry* func_800F7678() asm("func_800F7678");
    void func_800F6A30() asm("func_800F6A30");
    s8 func_800F6ED0(s32 i) asm("func_800F6ED0");
    void func_800F6EC4(s32 i, u8 v) asm("func_800F6EC4");
    u8 func_800F77A0() asm("func_800F77A0");
    // The level table's (tu_94AA0) calls; the constructor stores D_80128720.
    Unk_800F7678() asm("func_800F79A8");
    ~Unk_800F7678();
    void func_800F6D74(s32 a) asm("func_800F6D74");
    void func_800F71BC(Unk_8004A6AC* slots) asm("func_800F71BC");
    void func_800F727C(Unk_8004A6AC* slots) asm("func_800F727C");
    u8 func_800F77AC() asm("func_800F77AC");
    void func_800F7800() asm("func_800F7800");
    void func_800F785C(const char* name) asm("func_800F785C");
};

#endif
