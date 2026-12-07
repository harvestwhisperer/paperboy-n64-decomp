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
    void update();
    void updateView();
    void updateProjection();
    void worldToScreen(f32* point, f32* out);
    void getScaledViewProjMtx(Mtx* out, f32 scale, f32* pivot);
    void setWindow(CameraWindow* window);
    void worldToView(f32* point, f32* out);
    void getProjectionMatrix(Mat4f* out);
    void getViewMatrix(Mat4f* out);
    void prepare(s32 unused);  // callers pass the frame
    void setViewport(Viewport* rect);
    void updateVp();
    void bindDevice(GolRenderDevice* device);
    ~N64Camera();
    Vp* getVp();
    u16 getPerspNorm();
    void getViewProjMtx(Mtx* out);
    void setPerspNorm(u16 norm);
};
SIZE_ASSERT(N64Camera, 0x290);

#endif
