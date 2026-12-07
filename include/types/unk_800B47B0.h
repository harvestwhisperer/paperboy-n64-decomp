#ifndef UNK_800B47B0_H
#define UNK_800B47B0_H

#include "common.h"
#include "types/unk_800F1B78.h"

class Unk_800B8730;
class Unk_800F537C;

// tu_92FD0: the base of the level sections tu_94AA0, tu_96EA0 and tu_98090 build from a script
// (func_800C4D2C fills its strings): a word, six heap strings, and two pure virtuals.
class Unk_800B47B0 {
  public:
    /* 0x00 */ Unk_800F537C* unk0; // the object database (D_80128710)
    /* 0x04 */ char* unk4;
    /* 0x08 */ char* unk8;
    /* 0x0C */ char* unkC;
    /* 0x10 */ char* unk10;
    /* 0x14 */ char* unk14;
    /* 0x18 */ char* unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ s32 unk38;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ s32 unk40;
    /* 0x44 */ // vtable

    void func_800CABF0() asm("func_800CABF0");
    void func_800CAC90(const char* s) asm("func_800CAC90");
    void func_800CACDC(const char* s) asm("func_800CACDC");
    void func_800CAD28(const char* s) asm("func_800CAD28");
    void func_800CAD74(const char* s) asm("func_800CAD74");
    void func_800CADC0(const char* s) asm("func_800CADC0");
    void func_800CAE0C(const char* s) asm("func_800CAE0C");
    ~Unk_800B47B0();
    Unk_800B47B0() asm("__12Unk_800B47B0");

    virtual void* vfunc1(Unk_800F1B78* arg, s32 a2) = 0;
    virtual void* vfunc2() = 0;
};
SIZE_ASSERT(Unk_800B47B0, 0x48);

#endif
