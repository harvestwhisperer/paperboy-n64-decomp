#ifndef GOL_CAMERA_BASE_H
#define GOL_CAMERA_BASE_H

#include "common.h"
#include "types/gol_transform_base.h"
#include "types/vector.h"

struct GolModelEntity;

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

struct FrustumFarData {
    /* 0x00 */ Vec3f eye;
    /* 0x0C */ f32 farCorners[4][3];
};

// What Frustum_TestBox and Frustum_TestSphere say (GolWorldEntity_FrustumResult::result).
#define FRUSTUM_OUTSIDE 0
#define FRUSTUM_CROSSING 1
#define FRUSTUM_INSIDE 2

struct FrustumData {
    /* 0x00 */ FrustumFarData far;
    /* 0x3C */ f32 nearCorners[4][3];
    /* 0x6C */ f32 planes[6][4];
};

// GolCameraBase::flags bits.
#define CAMERA_VIEW_DIRTY 0x1
#define CAMERA_PROJ_DIRTY 0x2
#define CAMERA_WINDOW 0x4
#define CAMERA_FIXED_ASPECT 0x8

struct GolCameraBase {
    /* 0x000 */ GolTransformBase* node;
    /* 0x004 */ f32 fov;
    /* 0x008 */ f32 aspect;
    /* 0x00C */ f32 nearClip;
    /* 0x010 */ f32 farClip;
    /* 0x014 */ f32 nearHalfWidth;
    /* 0x018 */ f32 nearHalfHeight;
    /* 0x01C */ f32 farHalfWidth;
    /* 0x020 */ f32 farHalfHeight;
    /* 0x024 */ GolModelEntity* sceneTarget;  // the entity the camera follows (field_28: its node)
    /* 0x028 */ s32 targetNode;
    /* 0x02C */ u32 flags;
    /* 0x030 */ FrustumData frustum;
    /* 0x0FC */ CameraWindow window;  // the explicit near-plane window (flags & CAMERA_WINDOW)
    /* 0x10C */ Viewport viewport;
    /* 0x11C */ // vptr

    GolCameraBase();
    // slot 1: rebuild the view matrix from the node
    virtual void updateView() = 0;
    // slot 2: rebuild the projection matrix
    virtual void updateProjection() = 0;
    virtual ~GolCameraBase();
    // slot 4: set the viewport rectangle
    virtual void setViewport(Viewport* vp) = 0;
    // slot 5: set an explicit near-plane window
    virtual void setWindow(CameraWindow* window) = 0;
    // slots 6/7: copy the view / projection matrix out
    virtual void getViewMatrix(Mat4f* out) = 0;
    virtual void getProjectionMatrix(Mat4f* out) = 0;
    // slot 8: world point -> view space
    virtual void worldToView(f32* point, f32* out) = 0;
    virtual void worldToScreen(f32* point, f32* out);
    virtual s32 testSphere(f32* pos, f32 dist, f32* outHit);
    // slot 11: rebuild whichever matrices are stale
    virtual void update() = 0;

    void buildFrustum(f32* out);
    void buildWindowFrustum(f32* out);
    void snapToTarget();
    void clearTarget();
    void setTarget(GolModelEntity* a, s32 b);
    void setAspect(f32 value);
    void setProjection(f32 fov, f32 nearClip, f32 farClip, f32 aspect);
    void lookAt(f32* eye, f32* target, f32* up);
    s32 getTargetNode();
    GolModelEntity* getTarget();
    s32 hasTarget();
    void getViewport(Viewport* out);
    s32 hasWindow();
    s32 isProjectionValid();
    s32 isViewValid();
    f32 getFarHalfHeight();
    f32 getFarHalfWidth();
    f32 getNearHalfHeight();
    f32 getNearHalfWidth();
    void getPosition(f32* out);
    void setFar(f32 value);
    f32 getFar();
    void setNear(f32 value);
    f32 getNear();
    f32 getAspect();
    f32 getFov();
    void setFov(f32 value);
    void setPosition(f32* pos);
    void copyTransform(GolTransformBase** arg);
    void setOrientation(f32* dir, f32* up);
    void getOrientation(f32* a, f32* b);
    void getRight(f32* vec);
    void getLeft(f32* out);
    void getForward(f32* vec);
    void getBackward(f32* out);
    void getUp(f32* vec);
    void getDown(f32* out);
    void getFrustumFar(FrustumFarData* out);
    FrustumData* getFrustum();
    void copyFrustum(FrustumData* out);
    void transformPoint(f32* src, f32* dst);
};

#endif
