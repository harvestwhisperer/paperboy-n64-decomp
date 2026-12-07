#include "common.h"
#include "types/camera_rig.h"
#include "types/camera_driver.h"
#include "types/app.h"
#include "types/camera/n64_camera.h"
#include "types/render/gol_render_device.h"
#include "types/gol_surface.h"
#include "types/track_obj_manager.h"
#include "types/game.h"
#include "src/main/game_context.h"
#include "src/seg2/track_obj_manager.h"
#include "src/seg2/camera_rig.h"
#include "ultra_gu.h"

// GolCameraBase's setters, inlined from its header.
static inline void Camera_setPos(GolCameraBase* cam, f32* pos) {
    cam->node->setPosition(pos);
    cam->flags |= 1;
}

static inline void Camera_setDir(GolCameraBase* cam, f32* dir, f32* up) {
    cam->node->setForwardUp(dir, up);
    cam->flags |= 1;
}

static inline void Camera_setFov(GolCameraBase* cam, f32 value) {
    cam->fov = value;
    cam->flags |= 2;
}

static inline void Camera_setNear(GolCameraBase* cam, f32 value) {
    cam->nearClip = value;
    cam->flags |= 2;
}

static inline void Camera_setFar(GolCameraBase* cam, f32 value) {
    cam->farClip = value;
    cam->flags |= 2;
}

#ifdef NON_MATCHING
void CameraRig::setup() {  // differs: float registers of the window; the viewport's top store is scheduled before the first call
    GameContext* game = gGameContextPtr;
    Vec3f pos;
    Vec3f dir;
    Vec3f up;
    CameraWindow w;
    Viewport vp;

    factory = game->unk48->unk6C;
    device = gTrackObjManager->device;
    GameSubContext* sub = &game->unk54;
    unk18.x = unk18.y = unk18.z = 30.0f;
    unk24.x = 1.0f;
    unk24.y = 0.0f;
    unk24.z = 0.0f;
    unk30.x = 0.0f;
    unk30.y = 0.0f;
    unk30.z = -1.0f;

    unkC = factory->createCamera();
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 32.0f;
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = -1.0f;
    up.x = 0.0f;
    up.y = -1.0f;
    up.z = 0.0f;
    Camera_setPos(unkC, (f32*)&pos);
    Camera_setDir(unkC, (f32*)&dir, (f32*)&up);
    Camera_setFov(unkC, 60.0f);
    Camera_setNear(unkC, 5.0f);
    Camera_setFar(unkC, 900.0f);

    unk8 = factory->createCamera();
    Camera_setNear(unk8, sub->unkBC);
    Camera_setFar(unk8, sub->unkC0);
    Camera_setPos(unk8, (f32*)&unk18);
    Camera_setDir(unk8, (f32*)&unk24, (f32*)&unk30);

    f32 hw;
    f32 h;
    h = sub->unkBC * __sinf(sub->unkB8 * 0.008726646f);
    hw = h * 4.0f * 0.33333334f;
    w.bottom = h;
    w.top = -h;
    w.left = -hw;
    w.right = hw;
    unk8->setWindow(&w);

    w.left = -2.0f;
    w.top = -1.5f;
    w.right = 2.0f;
    w.bottom = 1.5f;
    Camera_setNear(unkC, sub->unkBC);
    Camera_setFar(unkC, sub->unkC0);
    unkC->setWindow(&w);

    vp.left = 0;
    vp.top = 0;
    vp.right = device->getSurface()->unk26;
    vp.bottom = device->getSurface()->unk28;
    device->setCamera(unkC);
    device->setCamera(unk8);

    unk3C = 0;
    for (s32 i = 0; i < 2; i++) {
        unk10[i] = NULL;
    }
}
#else
INCLUDE_ASM("src/seg2/camera_rig", setup__9CameraRig);

INCLUDE_RODATA("src/seg2/camera_rig", D_800B55B4);
#endif

void CameraRig::project(Vec3f* point, Vec3f* out) {
    unk10[unk3C]->project(point, out);
}

void CameraRig::getOrientation(Mat3f* out) {
    unk10[unk3C]->getViewMatrix(out);
}

void CameraRig::getUp(Vec3f* out) {
    unk10[unk3C]->getUp(out);
}

void CameraRig::getForward(Vec3f* out) {
    unk10[unk3C]->getForward(out);
}

void CameraRig::setDriver(s32 i, CameraDriver* obj) {
    unk10[i] = obj;
    if (unk10[unk3C] == NULL) {
        unk3C = i;
    }
}

void CameraRig::selectDriver(s32 i) {
    if (unk10[i] != NULL) {
        unk3C = i;
        unk10[i]->resetSteering();
    }
}

void CameraRig::releaseCameras() {
    factory->destroyCamera(unk8);
    factory->destroyCamera(unkC);
    unk8 = NULL;
    unkC = NULL;
    factory = NULL;
}

void CameraRig::update(s32 dt) {
    for (s32 i = 0; i < 2; i++) {
        if (unk10[i] != NULL) {
            unk10[i]->updateCamera(dt, unk3C == i);
        }
    }
}

CameraRig::~CameraRig() {
    gCameraRig = NULL;
}

CameraRig::CameraRig() {
    gCameraRig = this;
}
