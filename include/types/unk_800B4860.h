#ifndef UNK_800B4860_H
#define UNK_800B4860_H

#pragma interface

#include "common.h"
#include "types/surface/color.h"
#include "types/unk_800B47B0.h"

struct Unk_800F79A8;

// A level of the level table (constructor __12Unk_800CDEF0, destructor _._12Unk_800CDEF0), read from
// `LEVELS\*.UDB`.
class Unk_800CDEF0 {
  public:
    /* 0x00 */ char* unk0;        // set by func_800CDE30 (a copy)
    /* 0x04 */ char name[8];      // also the level file's name (`levels\<name>.LDB`)
    /* 0x0C */ char unkC[8];
    /* 0x14 */ s32 unk14;
    /* 0x18 */ u32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;         // kind (0..7)
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ s32 unk38;
    /* 0x3C */ u8 unk3C;          // entries of unk40
    /* 0x3D */ u8 pad3D[3];
    /* 0x40 */ u8* unk40;
    /* 0x44 */ ColorRGBA unk44;   // background colour
    /* 0x48 */ ColorRGBA unk48;
    /* 0x4C */ ColorRGBA unk4C;
    /* 0x50 */ ColorRGBA unk50;
    /* 0x54 */ s32 unk54;
    /* 0x58 */ s32 unk58;

    Unk_800CDEF0() asm("__12Unk_800CDEF0");
    ~Unk_800CDEF0();

    u8 func_800CDDB0() asm("func_800CDDB0");
    s32 func_800CDE04() asm("func_800CDE04");
    void func_800CDE10(s32 v) asm("func_800CDE10");
    s32 func_800CDE18() asm("func_800CDE18");
    u32 func_800CDE24() asm("func_800CDE24");
    void func_800CDE30(const char* s) asm("func_800CDE30");
};
SIZE_ASSERT(Unk_800CDEF0, 0x5C);

// The level table (paperboy-n64's level loader, tu_94AA0): the levels of a `LEVELS\*.UDB`
// (vfunc16 of the game session picks EASY/MEDIUM/HARD) and the current level's database
// (`levels\%s.LDB`/`.LDF`) and score. Its one instance is D_80127330.
class Unk_800B4860 : public Unk_800B47B0 {
  public:
    /* 0x48 */ Unk_800B8730* unk48; // D_801286E0
    /* 0x4C */ Unk_800CDEF0** levels;
    /* 0x50 */ u32 count;
    /* 0x54 */ u32 capacity;
    /* 0x58 */ s32 unk58;
    /* 0x5C */ s32 unk5C;
    /* 0x60 */ Unk_800F79A8* unk60;
    /* 0x64 */ s32 unk64;
    /* 0x68 */ s32 unk68;         // score: the sum of unk6C..unk88
    /* 0x6C */ s32 unk6C;
    /* 0x70 */ s32 unk70;
    /* 0x74 */ s32 unk74;
    /* 0x78 */ s32 unk78;
    /* 0x7C */ s32 unk7C;
    /* 0x80 */ s32 unk80;
    /* 0x84 */ s32 unk84;
    /* 0x88 */ s32 unk88;
    /* 0x8C */ s32 unk8C;
    /* 0x90 */ s32 unk90[3];

    Unk_800B4860() asm("__12Unk_800B4860");
    ~Unk_800B4860();
    virtual void* vfunc1(Unk_800F1B78* arg, s32 a2) asm("func_800CDA50");
    virtual void* vfunc2() asm("func_800CDD7C");

    void func_800CC6C0(const char* path) asm("func_800CC6C0");
    void func_800CC924() asm("func_800CC924");
    s32 func_800CCAAC(u8 level) asm("func_800CCAAC");
    void func_800CCC0C() asm("func_800CCC0C");
    s32 func_800CCD18() asm("func_800CCD18");
    s32 func_800CCE40() asm("func_800CCE40");
    s32 func_800CCF0C(u32 score) asm("func_800CCF0C");
    void func_800CD03C() asm("func_800CD03C");
    void func_800CD188() asm("func_800CD188");
    void func_800CD278() asm("func_800CD278");
    s32 func_800CD424(u8 level) asm("func_800CD424");
    s32 func_800CD4AC() asm("func_800CD4AC");
    s32 func_800CD6B0() asm("func_800CD6B0");
    s32 func_800CD6E8() asm("func_800CD6E8");
    s32 func_800CD74C() asm("func_800CD74C");
    s32 func_800CD56C(u8 level) asm("func_800CD56C");
    void func_800CD58C() asm("func_800CD58C");
    s32 func_800CD5D8() asm("func_800CD5D8");
    u32 func_800CD658(s32 v) asm("func_800CD658");
    void func_800CD690(s32 v) asm("func_800CD690");
    s32 func_800CD780() asm("func_800CD780");
    u32 func_800CD788(const char* name) asm("func_800CD788");
    Unk_800CDEF0* func_800CD808(const char* name) asm("func_800CD808");
    s32 func_800CD8A8() asm("func_800CD8A8");
    s32 func_800CD8D0() asm("func_800CD8D0");
    f32 func_800CD970(u8 level) asm("func_800CD970");
    s32 func_800CD9C8(u8 level) asm("func_800CD9C8");
    s32 func_800CDA14(u8 level) asm("func_800CDA14");
    Unk_800CDEF0* func_800CDA70() asm("func_800CDA70");
    u32 func_800CDBC8() asm("func_800CDBC8");
    void func_800CDBD4(s32 n) asm("func_800CDBD4");
    void func_800CDBF0(s32 n) asm("func_800CDBF0");
    void func_800CDC0C(s32 n) asm("func_800CDC0C");
    void func_800CDC28(s32 n) asm("func_800CDC28");
    void func_800CDC44(s32 n) asm("func_800CDC44");
    void func_800CDC60(s32 n) asm("func_800CDC60");
    void func_800CDC7C(s32 n) asm("func_800CDC7C");
    void func_800CDC98(s32 n) asm("func_800CDC98");
    s32 func_800CDCB4() asm("func_800CDCB4");
    s32 func_800CDCE0() asm("func_800CDCE0");
    s32 func_800CDCEC() asm("func_800CDCEC");
    s32 func_800CDCF8() asm("func_800CDCF8");
    s32 func_800CDD04() asm("func_800CDD04");
    s32 func_800CDD10() asm("func_800CDD10");
    s32 func_800CDD1C() asm("func_800CDD1C");
    s32 func_800CDD28() asm("func_800CDD28");
    s32 func_800CDD34() asm("func_800CDD34");
    s32 func_800CDD40() asm("func_800CDD40");
    s32 func_800CDD4C() asm("func_800CDD4C");
    s32 func_800CDD58() asm("func_800CDD58");
    Unk_800CDEF0* func_800CDD64(s32 i) asm("func_800CDD64");
    Unk_800B8730* func_800CDD88() asm("func_800CDD88");
    s32 func_800CDDA4() asm("func_800CDDA4");
};
SIZE_ASSERT(Unk_800B4860, 0x9C);

#endif
