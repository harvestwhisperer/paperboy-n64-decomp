#ifndef UNK_800C6CA0_H
#define UNK_800C6CA0_H

#include "common.h"
#include "types/vector.h"

// tu_B3770: a small byte array (Unk_800C6CA0::unk8); up to three bytes live in the object
// itself, more are allocated. The `.ODB` reader sizes and fills it.
struct Unk_800EB3C8 {
    /* 0x0 */ u8 count;
    /* 0x1 */ u8 inl[3];
    /* 0x4 */ u8* data;

    Unk_800EB3C8() asm("__12Unk_800EB3C8");
    ~Unk_800EB3C8();

    s32 func_800EB390(s32 i) asm("func_800EB390");
    void func_800EB3D8() asm("func_800EB3D8");
    u8 func_800EB424(s32 value) asm("func_800EB424");
    void func_800EB46C(s32 token, s8 index) asm("func_800EB46C");
    void func_800EB484(u8 count) asm("func_800EB484");
};
SIZE_ASSERT(Unk_800EB3C8, 0x8);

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
    /* 0x08 */ Unk_800EB3C8* unk8;
    /* 0x0C */ Unk_800C6CA0_Record* records;
    /* 0x10 */ u32 count;

    void func_800F46DC() asm("func_800F46DC");
    void func_800F4710(u32 count) asm("func_800F4710");
    Unk_800C6CA0() asm("func_800F47B4");
    void func_800F46C0(const char* name) asm("func_800F46C0");
    void func_800F474C() asm("func_800F474C");
};
SIZE_ASSERT(Unk_800C6CA0, 0x14);

#endif
