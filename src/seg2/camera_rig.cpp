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

CameraRig* gCameraRig = NULL;

// GolCameraBase's setters, inlined from its header.
static inline void Camera_setPos(GolCameraBase* cam, f32* pos) {
    cam->node->setPosition(pos);
    cam->flags |= CAMERA_VIEW_DIRTY;
}

static inline void Camera_setDir(GolCameraBase* cam, f32* dir, f32* up) {
    cam->node->setForwardUp(dir, up);
    cam->flags |= CAMERA_VIEW_DIRTY;
}

static inline void Camera_setFov(GolCameraBase* cam, f32 value) {
    cam->fov = value;
    cam->flags |= CAMERA_PROJ_DIRTY;
}

static inline void Camera_setNear(GolCameraBase* cam, f32 value) {
    cam->nearClip = value;
    cam->flags |= CAMERA_PROJ_DIRTY;
}

static inline void Camera_setFar(GolCameraBase* cam, f32 value) {
    cam->farClip = value;
    cam->flags |= CAMERA_PROJ_DIRTY;
}

CameraRig::CameraRig() {
    gCameraRig = this;
}

CameraRig::~CameraRig() {
    gCameraRig = NULL;
}

void CameraRig::update(s32 dt) {
    for (s32 i = 0; i < 2; i++) {
        if (drivers[i] != NULL) {
            drivers[i]->updateCamera(dt, selectedDriver == i);
        }
    }
}

void CameraRig::releaseCameras() {
    factory->destroyCamera(gameCamera);
    factory->destroyCamera(uiCamera);
    gameCamera = NULL;
    uiCamera = NULL;
    factory = NULL;
}

void CameraRig::selectDriver(s32 i) {
    if (drivers[i] != NULL) {
        selectedDriver = i;
        drivers[i]->resetSteering();
    }
}

void CameraRig::setDriver(s32 i, CameraDriver* obj) {
    drivers[i] = obj;
    if (drivers[selectedDriver] == NULL) {
        selectedDriver = i;
    }
}

void CameraRig::getForward(Vec3f* out) {
    drivers[selectedDriver]->getForward(out);
}

void CameraRig::getUp(Vec3f* out) {
    drivers[selectedDriver]->getUp(out);
}

void CameraRig::getOrientation(Mat3f* out) {
    drivers[selectedDriver]->getViewMatrix(out);
}

void CameraRig::project(Vec3f* point, Vec3f* out) {
    drivers[selectedDriver]->project(point, out);
}

void CameraRig::setup() {
    GameContext* game = gGameContextPtr;
    Vec3f pos;
    Vec3f dir;
    Vec3f up;
    CameraWindow w;
    Viewport vp;

    factory = game->app->platform;
    device = gTrackObjManager->device;
    GameSubContext* sub = &game->subContext;
    startPos.x = startPos.y = startPos.z = 30.0f;
    startDir.x = 1.0f;
    startDir.y = 0.0f;
    startDir.z = 0.0f;
    startUp.x = 0.0f;
    startUp.y = 0.0f;
    startUp.z = -1.0f;

    uiCamera = factory->createCamera();
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 32.0f;
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = -1.0f;
    up.x = 0.0f;
    up.y = -1.0f;
    up.z = 0.0f;
    Camera_setPos(uiCamera, (f32*)&pos);
    Camera_setDir(uiCamera, (f32*)&dir, (f32*)&up);
    Camera_setFov(uiCamera, 60.0f);
    Camera_setNear(uiCamera, 5.0f);
    Camera_setFar(uiCamera, 900.0f);

    gameCamera = factory->createCamera();
    Camera_setNear(gameCamera, sub->nearClip);
    Camera_setFar(gameCamera, sub->farClip);
    Camera_setPos(gameCamera, (f32*)&startPos);
    Camera_setDir(gameCamera, (f32*)&startDir, (f32*)&startUp);

    f32 h = sub->nearClip * __sinf(sub->fov * 0.008726646f);
    f32 hw = h * 4.0f * 0.33333334f;
    w.left = -hw;
    w.top = -h;
    w.right = hw;
    w.bottom = h;
    gameCamera->setWindow(&w);

    w.left = -2.0f;
    w.top = -1.5f;
    w.right = 2.0f;
    w.bottom = 1.5f;
    Camera_setNear(uiCamera, sub->nearClip);
    Camera_setFar(uiCamera, sub->farClip);
    uiCamera->setWindow(&w);

    vp.left = 0;
    vp.right = device->getSurface()->width;
    vp.top = 0;
    vp.bottom = device->getSurface()->height;
    device->setCamera(uiCamera);
    device->setCamera(gameCamera);

    selectedDriver = 0;
    for (s32 i = 0; i < 2; i++) {
        drivers[i] = NULL;
    }
}
