#ifndef UNK_800BC580_H
#define UNK_800BC580_H

#include "common.h"
#include "types/vector.h"
#include "types/unk_800BBAA0.h"

class GolWorldEntity;
class GolModelBase;
struct Unk_800C79C0;

// An oriented box: centre, half extents along its axes, and the axes (rows of `axes`).
struct Unk_80117844 {
    /* 0x00 */ Vec3f center;
    /* 0x0C */ Vec3f extent;
    /* 0x18 */ Mat3f axes;
};
SIZE_ASSERT(Unk_80117844, 0x3C);

// A world object made of up to two track objects (`objs`, one shown at a time: obj ==
// objs[cur]), loaded from an object description (`desc`, variant `variant`). Two objects
// collide when their bounding spheres and boxes meet; vfunc9 is the finer test of objects
// with a BBB file. Subclasses (tu_DDCC0, tu_DDE30, tu_DE740, tu_DFF10, tu_E0080) load and draw
// one kind of object each; tu_DDF60's factory makes them.
class Unk_800BC580 : public Unk_800BBAA0 {
  public:
    /* 0x08 */ Unk_800C87D8* objs[2];
    /* 0x10 */ Unk_800C79C0* desc;
    /* 0x14 */ u8 variant;
    /* 0x15 */ u8 cur;

    Unk_800BC580() asm("__12Unk_800BC580");
    void vfunc2() asm("func_80117A6C");
    s32 vfunc3(s32 steps) asm("func_80117A2C");
    s32 vfunc4() asm("func_80117A10");
    virtual ~Unk_800BC580();
    virtual s32 vfunc6(Unk_800C79C0* desc, u8 variant, s32 binary) asm("func_80117A88");
    virtual s32 vfunc7(GolWorldEntity* other, f32* depth, Vec3f* normal, Vec3f* point) asm("func_801178C0");
    virtual s32 vfunc8(Unk_800BC580* other, f32* depth, Vec3f* normal, Vec3f* point, s32 useZ) asm("func_80116580");
    virtual s32 vfunc9(Unk_800BC580* other, f32* depth, Vec3f* normal, Vec3f point, s32 useZ) asm("func_80116838");
    virtual s32 vfunc10() asm("func_80117B20");
    virtual void vfunc11(s32 index) asm("func_80117948"); // shows objs[index]

    void func_801178F4(void* materials) asm("func_801178F4");
};
SIZE_ASSERT(Unk_800BC580, 0x18);

#endif
