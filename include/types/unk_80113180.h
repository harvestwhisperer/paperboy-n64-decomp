#ifndef UNK_80113180_H
#define UNK_80113180_H

#include "common.h"
#include "types/vector.h"

// tu_D9920's path: `count` points (`points`, a byte per point in `flags`), the length of the
// segment ending at each point (`segLen`) and the length up to each point (`cumLen`), both
// rebuilt by func_80111688. `type` 1 is a polyline, 2 a cardinal spline of tension `tension`;
// a `closed` path joins its last point to the first. Moving or turning a `relative` path moves
// its points. tu_D71A0's behaviour follows one; tu_8BA90 builds them.
class Unk_80113180 {
  public:
    /* 0x00 */ s32 type;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 tension;
    /* 0x0C */ u32 count;      // tu_C2F00 reads it as a byte (`(u8)count`: lbu 0xF)
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 closed;
    /* 0x18 */ s32 relative;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ Vec3f* points;
    /* 0x24 */ f32* segLen;
    /* 0x28 */ f32* cumLen;
    /* 0x2C */ u8* flags;

    void func_80111540(Vec3f* center, f32 angle) asm("func_80111540");
    void func_80111688() asm("func_80111688");
    u32 func_80111838(f32 dist, Vec3f* out, u32 hint) asm("func_80111838");
    void func_80111A50(u32 seg, f32 t, Vec3f* out) asm("func_80111A50");
    void func_80111DE8(u32 n) asm("func_80111DE8");
    void func_80111F74(u32 index) asm("func_80111F74");
    void func_80112110(u32 index, u32 n) asm("func_80112110");
    void func_80112260(u8* hint, Vec3f pos, Vec3f* dir, Vec3f* point, f32* flag) asm("func_80112260");
    void func_80112654(u8 index, Vec3f* out) asm("func_80112654");
    u8 func_80112818(Vec3f* pos) asm("func_80112818");
    u8 func_8011293C(u8 index, Vec3f* pos) asm("func_8011293C");
    void func_80112AE4(u8 index, Vec3f* out) asm("func_80112AE4");
    void func_80112B78(u32 index, u8 flag) asm("func_80112B78");
    u8 func_80112B88(u32 index) asm("func_80112B88");
    void func_80112B9C(u32 index, Vec3f* v) asm("func_80112B9C");
    void func_80112BE0(u32 index, Vec3f* out) asm("func_80112BE0");
    void func_80112C74(u32 index, f32* out) asm("func_80112C74");
    void func_80112CA4(u32 n) asm("func_80112CA4");
    f32 func_80112CC4() asm("func_80112CC4");
    void func_80112CD0(f32 tension) asm("func_80112CD0");
    void func_80112CEC(Vec3f* origin, s32 relative) asm("func_80112CEC");
    f32 func_80112DA0() asm("func_80112DA0");
    void func_80112DE8(u32 seg, f32 dist, Vec3f* out) asm("func_80112DE8");
    void func_80112E90(Unk_80113180* other) asm("func_80112E90");
    void func_80112F78(Unk_80113180* other) asm("func_80112F78");
    void func_80113060() asm("func_80113060");
    void func_80113068(Vec3f* offset) asm("func_80113068");
    ~Unk_80113180();
    Unk_80113180() asm("__12Unk_80113180");
};
SIZE_ASSERT(Unk_80113180, 0x30);

#endif
