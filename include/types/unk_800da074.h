#ifndef UNK_800DA074_H
#define UNK_800DA074_H

#include "common.h"

/* One entry of an Unk_800DA074 list (constructor func_800D9EF4), read by func_8004A0E0: a kind
 * token (0x101..0x106) and its operands. */
struct Unk_800D9EF4 {
    /* 0x00 */ s32 kind;
    /* 0x04 */ s32 value;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 key;
    /* 0x10 */ u8 value2;
};
SIZE_ASSERT(Unk_800D9EF4, 0x14);

/* A named list of Unk_800D9EF4 entries (constructor func_800DA074), kept in D_80127950's table. */
struct Unk_800DA074 {
    /* 0x00 */ Unk_800D9EF4* entries;
    /* 0x04 */ u8 count;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ char name[8];
};
SIZE_ASSERT(Unk_800DA074, 0x14);

#endif
