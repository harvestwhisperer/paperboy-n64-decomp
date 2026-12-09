#include "common.h"
#include "types/camera_driver.h"
#include "types/camera/n64_camera.h"
#include "types/game.h"
#include "src/seg2/camera_driver.h"
#include "src/seg2/camera_rig.h"
#include "ultra_gu.h"

static inline void Vec3f_scale(Vec3f* out, Vec3f* v, f32 s) {
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static inline void Vec3f_add(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Vec3f_zero(Vec3f* v) {
    v->x = v->y = v->z = 0.0f;
}

#ifdef NON_MATCHING
void CameraDriver::followTarget(s32 dt) {  // differs: register allocation in the series loop; the blends write their temporaries through a pointer
    f32 t;
    f32 s;
    Vec3f a;
    Vec3f b;
    f32 x = dt * 0.001f;

    if (100.0f <= unk1D8) {
        t = 0.0f;
    } else {
        f32 term = -(x * unk1D8);
        f32 k = term;
        t = term + 1.0f;
        for (s32 i = 2; i < 32; i++) {
            term = term * k * (f32)(1.0 / i);
            t += term;
            f32 abs = term;
            if (term < 0.0f) {
                abs = -abs;
            }
            if (abs < 0.015625f) {
                break;
            }
        }
    }

    unk150 = pos;
    Vec3f_scale(&a, &unk150, t);
    s = 1.0f - t;
    Vec3f_scale(&b, &unk174, s);
    Vec3f_add(&unk150, &a, &b);
    GameObject::moveTo(&unk150, 1);
    getOrientation(&unk15C, &unk168);
    Vec3f_scale(&a, &unk15C, t);
    Vec3f_scale(&b, &unk180, s);
    Vec3f_add(&unk15C, &a, &b);
    turnTo(&unk15C, &unk168);
}
#else
INCLUDE_ASM("src/seg2/camera_driver", followTarget__12CameraDriverl);
#endif

INCLUDE_RODATA("src/seg2/camera_driver", _vt.12CameraDriver);

void CameraDriver::setBlendRate(f32 value) {
    unk1D8 = value;
}

#ifdef NON_MATCHING
f32 CameraDriver::getFarPoint(Vec3f* out) {  // differs: float register allocation
    Vec3f p;
    Vec3f dir;
    Vec3f up;
    Vec3f d;
    f32 a = unk1DC * 0.008726646f;
    p = pos;
    getOrientation(&dir, &up);
    f32 c = __cosf(a);
    f32 k = camera->farClip / (c * c) * 0.5f;
    Vec3f_scale(&d, &dir, k);
    Vec3f_add(out, &p, &d);
    return k;
}
#else
INCLUDE_ASM("src/seg2/camera_driver", getFarPoint__12CameraDriverP5Vec3f);
#endif

#ifdef NON_MATCHING
void CameraDriver::setViewAngle(f32 angle) {  // differs: float register allocation
    GameSubContext* game = gGameSubContext;
    CameraWindow w;
    f32 hw;
    f32 h;
    unk1DC = angle;
    h = game->unkBC * __sinf(angle * 0.008726646f);
    hw = h * 4.0f * 0.33333334f;
    w.bottom = h;
    w.top = -h;
    w.left = -hw;
    w.right = hw;
    if (camera != NULL) {
        camera->setWindow(&w);
    }
}
#else
INCLUDE_ASM("src/seg2/camera_driver", setViewAngle__12CameraDriverf);
#endif

void CameraDriver::project(Vec3f* point, Vec3f* out) {
    camera->worldToScreen(&point->x, &out->x);
}

f32 Math_Product3(f32 a, f32 b, f32 c) {
    return a * b * c;
}

void CameraDriver::setGoalDir(Vec3f* v) {
    unk180 = *v;
}

void CameraDriver::getGoalDir(Vec3f* out) {
    *out = unk180;
}

void CameraDriver::setGoalPos(Vec3f* v) {
    unk174 = *v;
}

void CameraDriver::getGoalPos(Vec3f* out) {
    *out = unk174;
}

void CameraDriver::getViewMatrix(Mat3f* out) {
    Vec3f* up = &unk168;
    Vec3f* fwd = &unk15C;
    Vec3f side;
    side.x = up->y * fwd->z - up->z * fwd->y;
    side.y = up->z * unk15C.x - unk168.x * fwd->z;
    side.z = unk168.x * fwd->y - up->y * unk15C.x;
    out->m[0][0] = side.x;
    out->m[0][1] = side.y;
    out->m[0][2] = side.z;
    out->m[1][0] = -unk168.x;
    out->m[1][1] = -unk168.y;
    out->m[1][2] = -unk168.z;
    out->m[2][0] = unk15C.x;
    out->m[2][1] = unk15C.y;
    out->m[2][2] = unk15C.z;
}

void CameraDriver::getUp(Vec3f* out) {
    *out = unk168;
}

void CameraDriver::getForward(Vec3f* out) {
    *out = unk15C;
}

void CameraDriver::decreaseSpeed() {
    unk1BC -= 0.00390625f;
    if (unk1BC < 0.00390625f) {
        unk1BC = 0.00390625f;
    }
}

void CameraDriver::increaseSpeed() {
    unk1BC += 0.00390625f;
    if (unk19C > 0.0f) {
        unk19C = unk1BC;
    } else if (unk19C < 0.0f) {
        unk19C = -unk1BC;
    }
    if (unk1A8 > 0.0f) {
        unk1A8 = unk1BC;
    } else if (unk1A8 < 0.0f) {
        unk1A8 = -unk1BC;
    }
    if (unk1A0 > 0.0f) {
        unk1A0 = unk1BC;
    } else if (unk1A0 < 0.0f) {
        unk1A0 = -unk1BC;
    }
    if (unk1A4 > 0.0f) {
        unk1A4 = unk1BC;
    } else if (unk1A4 < 0.0f) {
        unk1A4 = -unk1BC;
    }
}

void CameraDriver::resetSteering() {
    unk18C = 0;
    unk190 = 0;
    unk194 = 0;
    unk198 = 0;
    unk1AC = 0;
    unk1B4 = 0;
    unk19C = 0;
    unk1A0 = 0;
    unk1A4 = 0;
    unk1A8 = 0;
    unk1B0 = 0;
    unk1B8 = 0;
    unk1CC = 0;
    unk1D0 = 0;
    unk1C4 = 0;
    unk1C8 = 0;
    unk174.x = 0;
    unk174.y = 0;
    unk174.z = 0;
    unk180.x = 0;
    unk180.y = 0;
    unk180.z = 0;
    unk1C0 = 0.25f;
    unk1BC = 0.015625f;
}

void CameraDriver::setCamera(GolCameraBase* cam) {
    camera = cam;
}

void CameraDriver::release() {
    ScriptedObject::release();
}

void CameraDriver::setTurnInput(s32 a, f32 b, f32 c, s32 d) {
}

void CameraDriver::updateCamera(s32 dt, s32 b) {
}

void CameraDriver::reset() {
    Vec3f v;
    ScriptedObject::reset();
    GolCameraBase* cam = gCameraRig->unk8;
    cam->node->getPosition((f32*)&v);
    unk150.x = v.x;
    unk150.y = v.y;
    unk150.z = v.z;
    unk15C.x = -1.0f;
    unk15C.y = 0;
    unk15C.z = 0;
    unk168.x = 0;
    unk168.y = 0;
    unk168.z = -1.0f;
    setCamera(cam);
    resetSteering();
}

CameraDriver::~CameraDriver() {
}

CameraDriver::CameraDriver() {
    camera = NULL;
    unk18C = 0;
    unk190 = 0;
    unk194 = 0;
    unk198 = 0;
    unk19C = 0;
    unk1A0 = 0;
    unk1A4 = 0;
    unk1A8 = 0;
    unk1AC = 0;
    unk1B0 = 0;
    unk1B4 = 0;
    unk1B8 = 0;
    unk1BC = 0;
    unk1C0 = 0;
    unk1C4 = 0;
    unk1C8 = 0;
    unk1CC = 0;
    unk1D0 = 0;
    unk1D4 = 0;
    Vec3f_zero(&unk150);
    unk15C.x = -1.0f;
    unk15C.y = 0;
    unk15C.z = 0;
    unk168.x = 0;
    unk168.y = 0;
    unk168.z = -1.0f;
    Vec3f_zero(&unk174);
    Vec3f_zero(&unk180);
    unk1D8 = 100.0f;
}

f32 CameraDriver::getBlendRate() {
    return unk1D8;
}

void CameraDriver::setForward(Vec3f* v) {
    unk15C = *v;
}

void CameraDriver::setSmoothedPos(Vec3f* v) {
    unk150 = *v;
}

void CameraDriver::glideMinusOff() {
}

void CameraDriver::glideMinus() {
}

void CameraDriver::glidePlusOff() {
}

void CameraDriver::glidePlus() {
}

void CameraDriver::advanceMinusOff() {
}

void CameraDriver::advanceMinus() {
}

void CameraDriver::advancePlusOff() {
}

void CameraDriver::advancePlus() {
}

void CameraDriver::liftMinusOff() {
}

void CameraDriver::liftMinus() {
}

void CameraDriver::liftPlusOff() {
}

void CameraDriver::liftPlus() {
}

void CameraDriver::strafeMinusOff() {
}

void CameraDriver::strafeMinus() {
}

void CameraDriver::strafePlusOff() {
}

void CameraDriver::strafePlus() {
}

void CameraDriver::func_800D0AF0() {
}

void CameraDriver::func_800D0AF8() {
}

void CameraDriver::func_800D0B00() {
    unk1B8 = 0.0f;
}

void CameraDriver::func_800D0B08() {
    unk1B8 = 0.01f;
}

void CameraDriver::func_800D0B18() {
    unk1B8 = 0.0f;
}

void CameraDriver::func_800D0B20() {
    unk1B8 = -0.01f;
}

void CameraDriver::func_800D0B30() {
    unk1B0 = 0.0f;
}

void CameraDriver::func_800D0B38() {
    unk1B0 = -0.01f;
}

void CameraDriver::func_800D0B48() {
    unk1B0 = 0.0f;
}

void CameraDriver::func_800D0B50() {
    unk1B0 = 0.01f;
}

GolCameraBase* CameraDriver::getCamera() {
    return camera;
}

