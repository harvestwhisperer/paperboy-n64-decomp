#ifndef UNK_80003CE8_H
#define UNK_80003CE8_H

// Interface only: tu_3D640 keeps the vtable as asm, so its functions keep their ROM order.
#pragma interface

#include "common.h"
#include "types/vector.h"
#include "types/unk_80003BF8.h"

class Unk_80004100;

// A sound source: volume and pitch in; volume attenuated by distance, pan and Doppler pitch out
// (tu_3D640).
class Unk_80003CE8 {
  public:
    /* 0x00 */ f32 volume;
    /* 0x04 */ f32 pitch;
    /* 0x08 */ f32 outVolume;
    /* 0x0C */ f32 outPan;
    /* 0x10 */ f32 outPitch;
    /* 0x14 */ Vec3f pos;
    /* 0x20 */ Vec3f vel;
    /* 0x2C */ f32 minDist2; // full volume up to this squared distance
    /* 0x30 */ f32 maxDist2; // silent from this squared distance
    /* 0x34 */ // vtable

    Unk_80003CE8();
    virtual ~Unk_80003CE8();
    virtual void vfunc1(s32 loop) asm("func_8003CF68");
    virtual void vfunc2() asm("func_8003CF60");
    virtual s32 vfunc3() asm("func_8003CF58");
    virtual class Unk_80004100* vfunc4() asm("func_8003CF50");
    virtual void vfunc5(s32 priority) asm("func_8003CF48");
    virtual void vfunc6(Unk_8003C700* listeners) asm("func_8003CF70");

    void func_8003CA40() asm("func_8003CA40");
    void func_8003CC08(Unk_8003C700* listener) asm("func_8003CC08");
    f32 func_8003CE94() asm("func_8003CE94");
    void func_8003CEE8(f32 volume) asm("func_8003CEE8");
    void func_8003D12C(f32 minDist, f32 maxDist) asm("func_8003D12C");
    void func_8003D150(Vec3f* out) asm("func_8003D150");
    void func_8003D16C(Vec3f* vel) asm("func_8003D16C");
    void func_8003D188(Vec3f* out) asm("func_8003D188");
    void func_8003D1A8(Vec3f* pos) asm("func_8003D1A8");
    f32 func_8003D1C8() asm("func_8003D1C8");
    f32 func_8003D1D4() asm("func_8003D1D4");
    f32 func_8003D1E0() asm("func_8003D1E0");
    void func_8003D1EC(f32 pitch) asm("func_8003D1EC");
    f32 func_8003D1F4() asm("func_8003D1F4");
};
SIZE_ASSERT(Unk_80003CE8, 0x38);

#endif
