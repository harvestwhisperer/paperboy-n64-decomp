#ifndef CAMERA_GOL_TRANSFORM_H
#define CAMERA_GOL_TRANSFORM_H

#include "common.h"
#include "types/gol_transform_base.h"
#include "types/vector.h"

class GolTransform : public GolTransformBase {
  public:
    /* 0x10 */ Mat4f local;  // relative to the parent; row 3 is the translation
    /* 0x50 */ Mat4f world;  // local x parent's world (func_8002B3B0)

    void vfunc1() asm("func_8002B2CC");
    void vfunc2(f32* src, f32* dst) asm("func_8002B590");
    void vfunc3(f32* src, f32* dst) asm("func_8002ADC0");
    void vfunc4(f32* src, f32* dst) asm("func_8002B4CC");
    void vfunc5(f32* src, f32* dst) asm("func_8002B408");
    void vfunc6(f32* quat) asm("func_8002AF90");
    void vfunc7(f32* a, f32* b, f32* c) asm("func_8002B964");
    void vfunc8(f32* a, f32* b) asm("func_8002B930");
    void vfunc9(f32* a, f32* b) asm("func_8002B8FC");
    void vfunc10(f32* a, f32* b) asm("func_8002B7C8");
    void vfunc11(f32* a, f32* b) asm("func_8002B684");
    void vfunc12(f32* quat) asm("func_8002B0BC");
    void vfunc13(f32* vec) asm("func_8002B0A0");
    void vfunc14(f32* vec) asm("func_8002B084");
    void vfunc15(f32* vec) asm("func_8002B068");
    f32 vfunc16(f32* vec) asm("func_8002B02C");
    void vfunc17(f32* vec) asm("func_8002B010");
    void vfunc18(f32* vec) asm("func_8002AFF4");
    void vfunc19(GolTransformBase* src) asm("func_8002AF2C");

    void func_8002B1D0(f32 scale) asm("func_8002B1D0");
    void func_8002B3B0(GolTransform* parent) asm("func_8002B3B0");
    GolTransform();
    void func_8002BA6C(f32* vec) asm("func_8002BA6C");
    f32* func_8002BA88() asm("func_8002BA88");
    f32* func_8002BA90() asm("func_8002BA90");
};

SIZE_ASSERT(GolTransform, 0x90);

#endif
