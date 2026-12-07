#ifndef UNK_800B1C40_H
#define UNK_800B1C40_H

#pragma interface

#include "common.h"
#include "types/unk_800B1B40.h"

class Unk_800B6950;
class Unk_800B4A38;
class Unk_800D991C;
class Unk_801158A8;
class Unk_800CC5A0;
class Unk_80142D84;
class Unk_8012D950;
struct Unk_80142D84_Movie;

// Game state 6 (tu_88A80): a cinema ("CINEMA.LDB"; the boy's or girl's `.CDB` movie set from
// seg3's tu_10A650, played by tu_F5C80's player; screen "ECIN"). Runs seg3's code.
class Unk_800B1C40 : public Unk_800B1B40 {
  public:
    /* 0x010 */ Unk_800B6950* ui;
    /* 0x014 */ Unk_800B4A38* ldb;
    /* 0x018 */ Unk_800D991C* unk18;
    /* 0x01C */ Unk_801158A8* unk1C;
    /* 0x020 */ Unk_800CC5A0* names;
    /* 0x024 */ Unk_80142D84* movies;
    /* 0x028 */ Unk_8012D950* player;
    /* 0x02C */ Unk_80142D84_Movie* movie;  // the one playing (D_801258E0 is its index)
    /* 0x030 */ u8 pad30[0x230 - 0x30];
    /* 0x230 */ s32 unk230;
    /* 0x234 */ s32 unk234;

    Unk_800B1C40() asm("__12Unk_800B1C40");
    virtual ~Unk_800B1C40();
    virtual void vfunc3() asm("func_800C06A0");
    virtual void vfunc4() asm("func_800C0E84");
    virtual void vfunc5() asm("func_800C0E18");
    virtual void vfunc6(s32 dt) asm("func_800C0AAC");
    void func_800C0F40() asm("func_800C0F40");
};
SIZE_ASSERT(Unk_800B1C40, 0x238);

#endif
