#ifndef UNK_800DA074_H
#define UNK_800DA074_H

#include "common.h"

/* One entry of an Unk_800DA074 list (constructor __12Unk_800D9EF4), read by func_8004A0E0 from
 * headline.hdb: a kind token (0x101..0x107), a value (the headline's number), the condition
 * key func_800D9990 tests (0..11) and its operand. */
class Unk_800D9EF4 {
  public:
    /* 0x00 */ s32 kind;
    /* 0x04 */ s32 value;
    /* 0x08 */ s32 used; // set once the entry has been picked
    /* 0x0C */ s32 key;
    /* 0x10 */ s8 value2;

    ~Unk_800D9EF4();
    Unk_800D9EF4();
};
SIZE_ASSERT(Unk_800D9EF4, 0x14);

/* A named list of Unk_800D9EF4 entries (constructor __12Unk_800DA074), kept in Unk_800DA834's
 * table: the headlines of one level. */
class Unk_800DA074 {
  public:
    /* 0x00 */ Unk_800D9EF4* entries;
    /* 0x04 */ u8 count;
    /* 0x08 */ s32 kind; // the kind of entry picked next (0x101..0x107)
    /* 0x0C */ char name[8];

    s32 func_800D9990(u8 index) asm("func_800D9990");
    s32 func_800D9B94(s32 kind) asm("func_800D9B94");
    Unk_800D9EF4* func_800D9F18(u8 index) asm("func_800D9F18");
    void func_800D9F34() asm("func_800D9F34");
    void func_800D9FAC() asm("func_800D9FAC");
    void func_800D9FB4(u8 count) asm("func_800D9FB4");
    ~Unk_800DA074();
    Unk_800DA074();
};
SIZE_ASSERT(Unk_800DA074, 0x14);

#endif
