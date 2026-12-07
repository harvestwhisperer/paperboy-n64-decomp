#ifndef UNK_800EC440_H
#define UNK_800EC440_H

#include "common.h"
#include "types/unk_800EAE7C.h"

class Unk_800EC514;
class Unk_800F097C;
class Unk_80113180;
class Unk_80113994;
struct Unk_800F7A64;
class Unk_800CFC7C;

// One 16-byte record the `.OBB` holder looks up by its first word (func_800EC3E0): its scripts.
typedef Unk_800EAE7C Unk_800EC440_Script;

// tu_B38C0: what func_800C5610 (tu_8D9F0) loads a `<name>.OBB` file into, one per object
// definition (tu_BA380 keeps them by name; a game object holds its own at 0xD8). The loader
// sizes each array through the setters below; both script arrays come from the script cache
// (D_80128690) under the holder's name, so holders of one name share them.
class Unk_800EC440 {
  public:
    /* 0x00 */ Unk_800EAE7C* scriptsA;    // count 0x30; looked up by token
    /* 0x04 */ Unk_800EAE7C* scriptsB;    // count 0x34
    /* 0x08 */ Unk_800EC514* unk8;        // count 0x38
    /* 0x0C */ Unk_800F097C* unkC;        // count 0x44
    /* 0x10 */ Unk_80113180* unk10;       // count 0x48
    /* 0x14 */ Unk_80113994* unk14;       // count 0x4C
    /* 0x18 */ Unk_800F7A64* unk18;
    /* 0x1C */ s32* unk1C;                // count 0x3C, with unk20
    /* 0x20 */ s32* unk20;
    /* 0x24 */ u32 count28;
    /* 0x28 */ Unk_800CFC7C* unk28;
    /* 0x2C */ u8* unk2C;                 // count 0x40
    /* 0x30 */ u32 countA;
    /* 0x34 */ u32 countB;
    /* 0x38 */ u32 count8;
    /* 0x3C */ u32 count1C;
    /* 0x40 */ u32 count2C;
    /* 0x44 */ u32 countC;
    /* 0x48 */ u32 count10;
    /* 0x4C */ u32 count14;
    /* 0x50 */ s32 unk50;
    /* 0x54 */ char (*unk54)[8];      // unk50 effect names
    /* 0x58 */ char name[8];

    Unk_800EC440() asm("__12Unk_800EC440");
    ~Unk_800EC440();

    void func_800EB860() asm("func_800EB860");
    void func_800EBB70(u32 count) asm("func_800EBB70");
    void func_800EBC78() asm("func_800EBC78");
    void func_800EBCE4(u32 count) asm("func_800EBCE4");
    void func_800EBDEC(u32 count) asm("func_800EBDEC");
    void func_800EBE2C(u32 count) asm("func_800EBE2C");
    void func_800EBF34(u32 count) asm("func_800EBF34");
    void func_800EC03C(u32 count) asm("func_800EC03C");
    void func_800EC0B0(u32 count) asm("func_800EC0B0");
    void func_800EC1B8(u32 count) asm("func_800EC1B8");
    void func_800EC1F8(u32 count) asm("func_800EC1F8");
    Unk_800F097C* func_800EC2B0(s32 i) asm("func_800EC2B0");
    s32 func_800EC2C8(s32 i) asm("func_800EC2C8");
    s32 func_800EC2E0(s32 i) asm("func_800EC2E0");
    Unk_80113994* func_800EC2F8(s32 i) asm("func_800EC2F8");
    Unk_80113180* func_800EC310(s32 i) asm("func_800EC310");
    s32 func_800EC328(s32 i) asm("func_800EC328");
    s32 func_800EC354(s32 value) asm("func_800EC354");
    s32 func_800EC374(s32 value) asm("func_800EC374");
    s32 func_800EC398(s32 i) asm("func_800EC398");
    Unk_800EC514* func_800EC3B8(s32 i) asm("func_800EC3B8");
    Unk_800EAE7C* func_800EC3D0(s32 i) asm("func_800EC3D0");
    Unk_800EAE7C* func_800EC3E0(s32 token) asm("func_800EC3E0");
    Unk_800EAE7C* func_800EC4A0(s32 i) asm("func_800EC4A0");
    void func_800EC4B0(Unk_800EAE7C* a, Unk_800EC514* b, u32 countA, u32 count8) asm("func_800EC4B0");
    void func_800EC4C8(const char* name) asm("func_800EC4C8");
};
SIZE_ASSERT(Unk_800EC440, 0x60);

#endif
