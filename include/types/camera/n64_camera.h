#ifndef CAMERA_N64_CAMERA_H
#define CAMERA_N64_CAMERA_H

#include "common.h"
#include <PR/mbi.h>
#include <PR/gbi.h>
#include "types/gol_camera_base.h"
#include "types/camera/gol_transform.h"

class GolRenderDevice;

// GolCameraBase::flags bits.
#define CAMERA_VIEW_DIRTY 1
#define CAMERA_PROJ_DIRTY 2
#define CAMERA_WINDOW 4
#define CAMERA_FIXED_ASPECT 8

// The concrete camera: owns its transform node, keeps view, projection and view-projection
// matrices, and the RSP viewport and perspective normalisation for the render device it draws
// to.
class N64Camera : public GolCameraBase {
  public:
    /* 0x120 */ GolTransform transform;
    /* 0x1B0 */ f32 view[4][4];
    /* 0x1F0 */ f32 proj[4][4];
    /* 0x230 */ f32 viewProj[4][4];
    /* 0x270 */ GolRenderDevice* device;
    /* 0x274 */ s32 unk274;
    /* 0x278 */ Vp vp;
    /* 0x288 */ u16 perspNorm;

    N64Camera();
    void vfunc11() asm("func_80029D30");
    void vfunc1() asm("func_80029E3C");
    void vfunc2() asm("func_80029FD4");
    void vfunc9(f32* point, f32* out) asm("func_8002A1CC");
    void func_8002A3F8(Mtx* out, f32 scale, f32* pivot) asm("func_8002A3F8");
    void vfunc5(CameraWindow* window) asm("func_8002A620");
    void vfunc8(f32* point, f32* out) asm("func_8002A778");
    void vfunc7(Mat4f* out) asm("func_8002A8C0");
    void vfunc6(Mat4f* out) asm("func_8002A944");
    void func_8002A9C8(s32 unused) asm("func_8002A9C8");  // callers pass the frame
    void vfunc4(Viewport* rect) asm("func_8002A9F0");
    void func_8002AAF8() asm("func_8002AAF8");
    void func_8002AB80(GolRenderDevice* device) asm("func_8002AB80");
    ~N64Camera();
    Vp* func_8002ACE8() asm("func_8002ACE8");
    u16 func_8002ACF0() asm("func_8002ACF0");
    void func_8002ACFC(Mtx* out) asm("func_8002ACFC");
    void func_8002ADAC(u16 norm) asm("func_8002ADAC");
};
SIZE_ASSERT(N64Camera, 0x290);

#endif
