#ifndef GOL_CAMERA_BASE_H
#define GOL_CAMERA_BASE_H

#include "common.h"
#include "types/gol_transform_base.h"
#include "types/vector.h"

// Object returned by SceneTarget::vfunc23(), vptr at 0x8
struct WorldNode {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ s32 unk4;
    // vptr at 0x8
    virtual UNK vfunc1(UNK) = 0;
    virtual UNK vfunc2(UNK) = 0;
    virtual UNK vfunc3(UNK) = 0;
    virtual UNK vfunc4(UNK) = 0;
    virtual UNK vfunc5(UNK) = 0;
    virtual UNK vfunc6(UNK) = 0;
    virtual GolTransformBase* vfunc7(s32 index) = 0;
};

// Scene target for camera tracking, vptr at 0x30
struct SceneTarget {
    /* 0x00 */ u8 sceneData[0x30];
    // vptr at 0x30
    virtual UNK vfunc1(UNK) = 0;
    virtual UNK vfunc2(UNK) = 0;
    virtual UNK vfunc3(UNK) = 0;
    virtual UNK vfunc4(UNK) = 0;
    virtual UNK vfunc5(UNK) = 0;
    virtual UNK vfunc6(UNK) = 0;
    virtual UNK vfunc7(UNK) = 0;
    virtual UNK vfunc8(UNK) = 0;
    virtual UNK vfunc9(UNK) = 0;
    virtual UNK vfunc10(UNK) = 0;
    virtual UNK vfunc11(UNK) = 0;
    virtual void vfunc12(f32* in, f32* out) = 0;
    virtual UNK vfunc13(UNK) = 0;
    virtual void vfunc14(f32* in, f32* out) = 0;
    virtual UNK vfunc15(UNK) = 0;
    virtual UNK vfunc16(UNK) = 0;
    virtual UNK vfunc17(UNK) = 0;
    virtual UNK vfunc18(UNK) = 0;
    virtual UNK vfunc19(UNK) = 0;
    virtual UNK vfunc20(UNK) = 0;
    virtual UNK vfunc21(UNK) = 0;
    virtual UNK vfunc22(UNK) = 0;
    virtual WorldNode* vfunc23(s32 arg) = 0;
    virtual void vfunc24(s32 arg) = 0;
};

// Screen rectangle; w/h hold the right/bottom edges (N64Camera subtracts x/y from them).
// A screen rectangle by its edges (right and bottom exclusive), in pixels.
struct Viewport {
    s32 left, top, right, bottom;
};

// A near-plane window (GolCameraBase::window).
struct CameraWindow {
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
};

struct FrustumNearData {
    /* 0x00 */ f32 header[3];
    /* 0x0C */ f32 nearCorners[4][3];
};

struct FrustumData {
    /* 0x00 */ FrustumNearData near;
    /* 0x3C */ f32 farCorners[4][3];
    /* 0x6C */ f32 planes[6][4];
};

struct GolCameraBase {
    /* 0x000 */ GolTransformBase* node;
    /* 0x004 */ f32 fov;
    /* 0x008 */ f32 aspect;
    /* 0x00C */ f32 nearClip;
    /* 0x010 */ f32 farClip;
    /* 0x014 */ f32 field_14;
    /* 0x018 */ f32 field_18;
    /* 0x01C */ f32 field_1C;
    /* 0x020 */ f32 field_20;
    /* 0x024 */ SceneTarget* sceneTarget;
    /* 0x028 */ s32 field_28;
    /* 0x02C */ u32 flags;
    /* 0x030 */ FrustumData frustum;
    /* 0x0FC */ CameraWindow window;  // the explicit near-plane window (flags & CAMERA_WINDOW)
    /* 0x10C */ Viewport viewport;
    /* 0x11C */ // vptr

    GolCameraBase();
    // slot 1: rebuild the view matrix from the node
    virtual void vfunc1() = 0;
    // slot 2: rebuild the projection matrix
    virtual void vfunc2() = 0;
    virtual ~GolCameraBase();
    // slot 4: set the viewport rectangle
    virtual void vfunc4(Viewport* vp) = 0;
    // slot 5: set an explicit near-plane window
    virtual void vfunc5(CameraWindow* window) = 0;
    // slots 6/7: copy the view / projection matrix out
    virtual void vfunc6(Mat4f* out) = 0;
    virtual void vfunc7(Mat4f* out) = 0;
    // slot 8: world point -> view space
    virtual void vfunc8(f32* point, f32* out) = 0;
    virtual void vfunc9(f32* point, f32* out) asm("func_80014E58");
    virtual s32 vfunc10(f32* pos, f32 dist, f32* outHit) asm("func_800148C4");
    // slot 11: rebuild whichever matrices are stale
    virtual void vfunc11() = 0;

    void func_80013AD0(f32* out) asm("func_80013AD0");
    void func_800141D8(f32* out) asm("func_800141D8");
    void func_80014BF0() asm("func_80014BF0");
    void func_80014E40() asm("func_80014E40");
    void func_80014E4C(SceneTarget* a, s32 b) asm("func_80014E4C");
    void func_80014E60(f32 value) asm("func_80014E60");
    void func_80014EA4(f32 fov, f32 nearClip, f32 farClip, f32 aspect) asm("func_80014EA4");
    void func_80014ED0(f32* eye, f32* target, f32* up) asm("func_80014ED0");
    s32 func_80015038() asm("func_80015038");
    SceneTarget* func_80015044() asm("func_80015044");
    s32 func_80015050() asm("func_80015050");
    void func_8001505C(Viewport* out) asm("func_8001505C");
    s32 func_80015084() asm("func_80015084");
    s32 func_80015090() asm("func_80015090");
    s32 func_800150A4() asm("func_800150A4");
    f32 func_800150B4() asm("func_800150B4");
    f32 func_800150C0() asm("func_800150C0");
    f32 func_800150CC() asm("func_800150CC");
    f32 func_800150D8() asm("func_800150D8");
    void func_800150E4(f32* out) asm("func_800150E4");
    void func_80015114(f32 value) asm("func_80015114");
    f32 func_80015128() asm("func_80015128");
    void func_80015134(f32 value) asm("func_80015134");
    f32 func_80015148() asm("func_80015148");
    f32 func_80015154() asm("func_80015154");
    f32 func_80015160() asm("func_80015160");
    void func_8001516C(f32 value) asm("func_8001516C");
    void func_80015180(f32* pos) asm("func_80015180");
    void func_800151C8(GolTransformBase** arg) asm("func_800151C8");
    void func_80015210(f32* dir, f32* up) asm("func_80015210");
    void func_80015258(f32* a, f32* b) asm("func_80015258");
    void func_80015288(f32* vec) asm("func_80015288");
    void func_800152B8(f32* out) asm("func_800152B8");
    void func_80015314(f32* vec) asm("func_80015314");
    void func_80015344(f32* out) asm("func_80015344");
    void func_800153A0(f32* vec) asm("func_800153A0");
    void func_800153D0(f32* out) asm("func_800153D0");
    void func_8001542C(FrustumNearData* out) asm("func_8001542C");
    FrustumData* func_8001547C() asm("func_8001547C");
    void func_80015484(FrustumData* out) asm("func_80015484");
    void func_800154D4(f32* src, f32* dst) asm("func_800154D4");
};

#endif
