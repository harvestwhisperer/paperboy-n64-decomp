#ifndef UNK_800C6CA0_H
#define UNK_800C6CA0_H

#include "common.h"
#include "types/vector.h"

// The object at Unk_800C6CA0::unk8 (tu_B38C0's class): a byte-indexed table the `.ODB` reader
// sizes and fills.
struct Unk_800EB46C {
    void func_800EB46C(s32 token, s8 index) asm("func_800EB46C");
    void func_800EB484(u8 count) asm("func_800EB484");
    Unk_800EB46C* func_800EB3C8() asm("func_800EB3C8"); // its constructor (8 bytes)
    void func_800EB3D8() asm("func_800EB3D8");
    ~Unk_800EB46C(); // func_800EB3A4
    u8 func_800EB424(s32 token) asm("func_800EB424"); // the index of `token`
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

// An object database file (`<name>.ODB`, read by func_800C6CA0 in tu_8F080; tu_BA380 loads
// them): a byte table and the records. Its members are in tu_BCAA0.
struct Unk_800C6CA0 {
    /* 0x00 */ char name[8]; // also the file name
    /* 0x08 */ Unk_800EB46C* unk8;
    /* 0x0C */ Unk_800C6CA0_Record* records;
    /* 0x10 */ u32 count;

    void func_800F46DC() asm("func_800F46DC");
    void func_800F4710(u32 count) asm("func_800F4710");
    void func_800F46C0(const char* name) asm("func_800F46C0");
    void func_800F474C() asm("func_800F474C");
    Unk_800C6CA0() asm("func_800F47B4");
};
SIZE_ASSERT(Unk_800C6CA0, 0x14);

#endif
