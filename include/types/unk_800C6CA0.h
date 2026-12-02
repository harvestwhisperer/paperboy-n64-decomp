#ifndef UNK_800C6CA0_H
#define UNK_800C6CA0_H

#include "common.h"
#include "types/vector.h"

// The object at Unk_800C6CA0::unk8 (tu_B38C0's class): a byte-indexed table the `.ODB` reader
// sizes and fills.
struct Unk_800EB46C {
    void func_800EB46C(s32 token, s8 index) asm("func_800EB46C");
    void func_800EB484(u8 count) asm("func_800EB484");
};

// One 0x30-byte record of an `.ODB` file: a name, a word and three vectors.
struct Unk_800C6CA0_Record {
    /* 0x00 */ char name[8];
    /* 0x08 */ s32 unk8;
    /* 0x0C */ Vec3f unkC;
    /* 0x18 */ Vec3f unk18;
    /* 0x24 */ Vec3f unk24;
};
SIZE_ASSERT(Unk_800C6CA0_Record, 0x30);

// What func_800C6CA0 (tu_8F080) reads an `.ODB` file into (tu_BA380's class, which sizes the
// record array through func_800F4710).
struct Unk_800C6CA0 {
    /* 0x00 */ char name[8]; // also the file name
    /* 0x08 */ Unk_800EB46C* unk8;
    /* 0x0C */ Unk_800C6CA0_Record* records;

    void func_800F46DC() asm("func_800F46DC");
    void func_800F4710(u32 count) asm("func_800F4710");
};

#endif
