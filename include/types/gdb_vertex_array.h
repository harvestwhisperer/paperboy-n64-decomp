#ifndef GDB_VERTEX_ARRAY_H
#define GDB_VERTEX_ARRAY_H

#include "common.h"
#include "types/vector.h"

class GolFileParser;

struct PotorooTruffle {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
};

class GdbVertexArray {
  public:
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ Vec3f* unk4;
    /* 0x08 */ // vtable

    GdbVertexArray();
    virtual ~GdbVertexArray();
    virtual void vfunc2(GolFileParser* parser) asm("func_80029520");
    virtual void vfunc3(s32 newCount) asm("func_80029778");
    virtual void vfunc4(void) asm("func_80029740");
    virtual void vfunc5(void) asm("func_80029660");
    virtual void vfunc6(s32 index, Vec3f* out) asm("func_80029700");
    virtual void vfunc7(s32 index, Vec3f* out) asm("func_800296F4");
    virtual void vfunc8(s32 index, Vec3f* out) asm("func_800296E4");
    virtual void vfunc9(s32 index, u8* out) asm("func_800296D0");
    virtual void vfunc10(s32 index, Vec3f* src) asm("func_80029690");
    virtual void vfunc11(s32 index, Vec3f* src) asm("func_80029688");
    virtual void vfunc12(s32 index, Vec3f* src) asm("func_80029680");
    virtual void vfunc13(s32 index, u8* src) asm("func_80029678");
    virtual void vfunc14(PotorooTruffle* op) asm("func_80029670");
    virtual void vfunc15(void) asm("func_80029668");

    u16 func_8002986C() asm("func_8002986C");
    u16 func_80029878() asm("func_80029878");
    s32 func_80029884() asm("func_80029884");
    Vec3f* func_80029890() asm("func_80029890");

    static void func_80029654(s32 arg0) asm("func_80029654");
};

#endif // GDB_VERTEX_ARRAY_H
