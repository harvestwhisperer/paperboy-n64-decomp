#ifndef UNK_800BB4B0_H
#define UNK_800BB4B0_H

// The vtable stays INCLUDE_RODATA in tu_D1840 (see there).
#pragma interface

#include "common.h"
#include "types/vector.h"
#include "types/unk_800BB200.h"

class Unk_800EFEBC;

// tu_D1840's behaviour (kind 0x3A), the one that drives the player (D_80128FD8): it uses six of
// the player's ground probes (0x260 + 0x6C * i), a timer (`timer`, 0x294 = 660 frames) and
// three positions (0x70 start, 0x7C, 0x88).
class Unk_800BB4B0 : public Unk_800BB200 {
  public:
    /* 0x0C */ u8 padC[0x1C - 0xC];
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ u8 pad20[0x34 - 0x20];
    /* 0x34 */ f32 unk34;
    /* 0x38 */ f32 unk38;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ s32 timer;
    /* 0x44 */ u8 pad44[0x48 - 0x44];
    /* 0x48 */ Unk_800EFEBC* probes[6];
    /* 0x60 */ Unk_800EFEBC* probes2[3];
    /* 0x6C */ s32 unk6C;
    /* 0x70 */ Vec3f start;
    /* 0x7C */ Vec3f unk7C;
    /* 0x88 */ Vec3f unk88;
    /* 0x94 */ s32 unk94;
    /* 0x98 */ u8 pad98[0xA0 - 0x98];
    /* 0xA0 */ s32 unkA0;

    virtual void vfunc1(s32 kind, Unk_800B9300* obj) asm("func_8010CB04");
    virtual void vfunc3() asm("func_80109460");
    virtual void vfunc6() asm("func_801096A4");
    virtual void vfunc4(s32 dt) asm("func_80109894");
    ~Unk_800BB4B0();
    Unk_800BB4B0() asm("__12Unk_800BB4B0");
    s32 func_8010CE08() asm("func_8010CE08");
    s32 func_8010CF3C() asm("func_8010CF3C");
    void func_8010CF48(Vec3f* out) asm("func_8010CF48");
    void func_8010CF68(Vec3f* out) asm("func_8010CF68");
};
SIZE_ASSERT(Unk_800BB4B0, 0xA4);

#endif
