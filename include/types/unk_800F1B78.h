#ifndef UNK_800F1B78_H
#define UNK_800F1B78_H

#include "common.h"
#include "types/vector.h"

class Unk_800B8BC8;
class Unk_80113180;
class Unk_80113994;
class Unk_800F097C;
struct Unk_800C79C0;
struct Unk_800F1B78_Props;

// tu_B8300: a record of the object list, what a game object (Unk_800B8BC8) is made from
// (Unk_800B8BC8::func_800F8484): its description and variant, its place, flags, the arrays it
// copies and a properties block of a type-dependent size. Once the object exists (`instanced`),
// the arrays and the place are the object's.
class Unk_800F1B78 {
  public:
    /* 0x00 */ Unk_800B8BC8* obj;
    /* 0x04 */ Unk_800C79C0* desc;
    /* 0x08 */ u8 variant;
    /* 0x09 */ u8 unk9;
    /* 0x0A */ u16 unkA;
    /* 0x0C */ u16 unkC;
    /* 0x0E */ u16 unkE;
    /* 0x10 */ char name[12];
    /* 0x1C */ Vec3f pos;
    /* 0x28 */ Vec3f dir;
    /* 0x34 */ Vec3f up;
    /* 0x40 */ f32 unk40;
    /* 0x44 */ s32 unk44;
    /* 0x48 */ u16 unk48;
    /* 0x4A */ u8 unk4A;
    /* 0x4B */ u8 unk4B;
    /* 0x4C */ u8 unk4C;
    /* 0x4D */ u8 unk4D;
    /* 0x4E */ char unk4E[10];
    /* 0x58 */ u32 flags;          // GAMEOBJ_* for the object
    /* 0x5C */ u8 numItems;
    /* 0x5D */ u8 numSpheres;
    /* 0x5E */ u8 numBlobs;
    /* 0x5F */ u8 numValues;
    /* 0x60 */ Unk_80113180* items;
    /* 0x64 */ Unk_80113994* spheres;
    /* 0x68 */ Unk_800F097C* blobs;
    /* 0x6C */ s32* values;
    /* 0x70 */ s32 unk70[4];
    /* 0x80 */ s32 type;           // the properties block's type (1-7)
    /* 0x84 */ Unk_800F1B78_Props* props;
    /* 0x88 */ u16 propsSize;
    /* 0x8A */ u16 index;          // its slot in Unk_800F1F80 (D_801286D0)
    /* 0x8C */ s32 instanced;      // obj exists

    s32* func_800F12F0() asm("func_800F12F0");
    Unk_800F097C* func_800F1318() asm("func_800F1318");
    Unk_80113994* func_800F1340() asm("func_800F1340");
    Unk_80113180* func_800F1368() asm("func_800F1368");
    void func_800F1390(Vec3f* out) asm("func_800F1390");
    void func_800F13B0(Vec3f* v) asm("func_800F13B0");
    void func_800F13F8(Vec3f* v) asm("func_800F13F8");
    void func_800F1440(Vec3f* v) asm("func_800F1440");
    void func_800F1488(Vec3f* dir, Vec3f* up) asm("func_800F1488");
    void func_800F14C0(Vec3f* dir, Vec3f* up) asm("func_800F14C0");
    u32 func_800F153C() asm("func_800F153C");
    void func_800F1548(s32 on) asm("func_800F1548");
    u32 func_800F15A4() asm("func_800F15A4");
    void func_800F15B0(s32 on) asm("func_800F15B0");
    u32 func_800F15D8() asm("func_800F15D8");
    void func_800F15E4(s32 on) asm("func_800F15E4");
    u8 func_800F1640() asm("func_800F1640");
    void func_800F1694(u8 count) asm("func_800F1694");
    u8 func_800F16F0() asm("func_800F16F0");
    void func_800F1744(u8 count) asm("func_800F1744");
    u8 func_800F182C() asm("func_800F182C");
    void func_800F1880(u8 count) asm("func_800F1880");
    u8 func_800F1968() asm("func_800F1968");
    void func_800F19BC(u8 count) asm("func_800F19BC");
    void func_800F1AA4(const char* s) asm("func_800F1AA4");
    void func_800F1AC0(u8 v) asm("func_800F1AC0");
    void func_800F1AC8(u8 v) asm("func_800F1AC8");
    void func_800F1AF0(const char* s) asm("func_800F1AF0");
    void func_800F1B0C(s32 i, s8 v) asm("func_800F1B0C");
    s32 func_800F1B28(s32 i) asm("func_800F1B28");
    s32 func_800F1B40() asm("func_800F1B40");
    void func_800F0D10() asm("func_800F0D10");
    void func_800F0EBC(s32 type) asm("func_800F0EBC");
    ~Unk_800F1B78();
    Unk_800F1B78() asm("__12Unk_800F1B78");
};
SIZE_ASSERT(Unk_800F1B78, 0x90);

#endif
