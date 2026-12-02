#ifndef UNK_80003BF8_H
#define UNK_80003BF8_H

// tu_3D370 holds this header's vtables and inline bodies (#pragma implementation).
#pragma interface

#include "common.h"
#include "types/vector.h"

class Unk_80003EC0;
class Unk_80004100;

// A 0x50-byte sound listener: position, velocity, three orientation axes, the speed of sound
// for the Doppler shift (paperboy-n64 `Node3`).
class Unk_8003C700 {
  public:
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f vel;
    /* 0x18 */ Vec3f unk18;
    /* 0x24 */ Vec3f unk24;
    /* 0x30 */ Vec3f unk30;
    /* 0x3C */ f32 speedOfSound;
    /* 0x40 */ f32 maxSpeed;
    /* 0x44 */ s32 unk44;
    /* 0x48 */ Unk_8003C700* next;       // the player's list of listeners (unk4)
    /* 0x4C */ Unk_8003C700* activeNext; // the player's active listeners (unk8)

    Unk_8003C700();
};
SIZE_ASSERT(Unk_8003C700, 0x50);

// The sound player's interface: libmus setup, music groups, sound banks, listeners.
class Unk_80003BF8 {
  public:
    /* 0x00 */ s32 unk0;                 // flags: 1 initialised, 2, 4
    /* 0x04 */ Unk_8003C700* unk4;       // listeners, linked by next
    /* 0x08 */ Unk_8003C700* unk8;       // active listeners, linked by activeNext
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ // vtable

    Unk_80003BF8();
    virtual ~Unk_80003BF8();
    virtual s32 vfunc1(s32 channels) = 0;
    virtual void vfunc2() asm("func_8003C8A4");
    virtual void vfunc3() = 0;
    virtual void vfunc4() = 0;
    virtual Unk_80003EC0* vfunc5() = 0;
    virtual void vfunc6(Unk_80003EC0*) = 0;
    virtual Unk_80004100* vfunc7() = 0;
    virtual void vfunc8(Unk_80004100*) = 0;
    virtual Unk_8003C700* vfunc9() = 0;
    virtual void vfunc10(Unk_8003C700*) = 0;
    virtual void vfunc11(Unk_8003C700*) asm("func_8003C7D0");
    virtual void vfunc12(Unk_8003C700*) asm("func_8003C770");
    virtual void vfunc13() = 0;

    Unk_8003C700* func_8003C804(Unk_8003C700*) asm("func_8003C804");
    void func_8003C870(Unk_8003C700*) asm("func_8003C870");
    void func_8003C9D8(f32) asm("func_8003C9D8");
    void func_8003C9D0(f32) asm("func_8003C9D0");
    f32 func_8003C9C4() asm("func_8003C9C4");
    f32 func_8003C9B8() asm("func_8003C9B8");
    s32 func_8003C9AC() asm("func_8003C9AC");
    s32 func_8003C9A0() asm("func_8003C9A0");
    void func_8003C990() asm("func_8003C990");
    void func_8003C97C() asm("func_8003C97C");
    s32 func_8003C970() asm("func_8003C970");
};

inline void Unk_80003BF8::func_8003C9D8(f32 x) {
    this->unkC = x;
}

inline void Unk_80003BF8::func_8003C9D0(f32 x) {
    this->unk10 = x;
}

inline f32 Unk_80003BF8::func_8003C9C4() {
    return this->unkC;
}

inline f32 Unk_80003BF8::func_8003C9B8() {
    return this->unk10;
}

inline s32 Unk_80003BF8::func_8003C9AC() {
    return this->unk0 & 1;
}

inline s32 Unk_80003BF8::func_8003C9A0() {
    return this->unk0 & 2;
}

inline void Unk_80003BF8::func_8003C990() {
    this->unk0 |= 4;
}

inline void Unk_80003BF8::func_8003C97C() {
    this->unk0 &= ~4;
}

inline s32 Unk_80003BF8::func_8003C970() {
    return this->unk0 & 4;
}

// The song player's interface (`Unk_80004028`).
class Unk_80003BA0 {
  public:
    /* 0x00 */ // vtable

    virtual ~Unk_80003BA0() {}
    virtual void vfunc1(s32 loop) = 0;
    virtual void vfunc2() = 0;
    virtual void vfunc3() = 0;
    virtual void vfunc4() = 0;
    virtual s32 vfunc5() = 0;
    virtual void vfunc6(f32 volume) = 0;
    virtual void vfunc7(f32 pan) = 0;
    virtual void vfunc8() = 0;
    virtual void vfunc9(s32 tempo) = 0;
};

#endif
