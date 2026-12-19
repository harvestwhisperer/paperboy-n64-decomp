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

GolCameraBase* CameraDriver::getCamera() {
    return camera;
}

void CameraDriver::yawPlus() {
    yawGoal = 0.01f;
}

void CameraDriver::yawPlusOff() {
    yawGoal = 0.0f;
}

void CameraDriver::yawMinus() {
    yawGoal = -0.01f;
}

void CameraDriver::yawMinusOff() {
    yawGoal = 0.0f;
}

void CameraDriver::pitchMinus() {
    pitchGoal = -0.01f;
}

void CameraDriver::pitchMinusOff() {
    pitchGoal = 0.0f;
}

void CameraDriver::pitchPlus() {
    pitchGoal = 0.01f;
}

void CameraDriver::pitchPlusOff() {
    pitchGoal = 0.0f;
}

void CameraDriver::func_800D0AF8() {
}

void CameraDriver::func_800D0AF0() {
}

void CameraDriver::strafePlus() {
}

void CameraDriver::strafePlusOff() {
}

void CameraDriver::strafeMinus() {
}

void CameraDriver::strafeMinusOff() {
}

void CameraDriver::liftPlus() {
}

void CameraDriver::liftPlusOff() {
}

void CameraDriver::liftMinus() {
}

void CameraDriver::liftMinusOff() {
}

void CameraDriver::advancePlus() {
}

void CameraDriver::advancePlusOff() {
}

void CameraDriver::advanceMinus() {
}

void CameraDriver::advanceMinusOff() {
}

void CameraDriver::glidePlus() {
}

void CameraDriver::glidePlusOff() {
}

void CameraDriver::glideMinus() {
}

void CameraDriver::glideMinusOff() {
}

void CameraDriver::setSmoothedPos(Vec3f* v) {
    smoothedPos = *v;
}

void CameraDriver::setForward(Vec3f* v) {
    viewForward = *v;
}

f32 CameraDriver::getBlendRate() {
    return blendRate;
}

CameraDriver::CameraDriver() {
    camera = NULL;
    advanceSpeed = 0;
    liftSpeed = 0;
    strafeSpeed = 0;
    glideSpeed = 0;
    advanceGoal = 0;
    liftGoal = 0;
    strafeGoal = 0;
    glideGoal = 0;
    yawRate = 0;
    yawGoal = 0;
    pitchRate = 0;
    pitchGoal = 0;
    moveSpeed = 0;
    turnScale = 0;
    turnX = 0;
    turnY = 0;
    smoothTurnX = 0;
    smoothTurnY = 0;
    isSelected = 0;
    Vec3f_zero(&smoothedPos);
    viewForward.x = -1.0f;
    viewForward.y = 0;
    viewForward.z = 0;
    viewUp.x = 0;
    viewUp.y = 0;
    viewUp.z = -1.0f;
    Vec3f_zero(&goalPos);
    Vec3f_zero(&goalDir);
    blendRate = 100.0f;
}

CameraDriver::~CameraDriver() {
}

void CameraDriver::reset() {
    Vec3f v;
    ScriptedObject::reset();
    GolCameraBase* cam = gCameraRig->gameCamera;
    cam->node->getPosition((f32*)&v);
    smoothedPos.x = v.x;
    smoothedPos.y = v.y;
    smoothedPos.z = v.z;
    viewForward.x = -1.0f;
    viewForward.y = 0;
    viewForward.z = 0;
    viewUp.x = 0;
    viewUp.y = 0;
    viewUp.z = -1.0f;
    setCamera(cam);
    resetSteering();
}

void CameraDriver::updateCamera(s32 dt, s32 b) {
}

void CameraDriver::setTurnInput(s32 a, f32 b, f32 c, s32 d) {
}

void CameraDriver::release() {
    ScriptedObject::release();
}

void CameraDriver::setCamera(GolCameraBase* cam) {
    camera = cam;
}

void CameraDriver::resetSteering() {
    advanceSpeed = 0;
    liftSpeed = 0;
    strafeSpeed = 0;
    glideSpeed = 0;
    yawRate = 0;
    pitchRate = 0;
    advanceGoal = 0;
    liftGoal = 0;
    strafeGoal = 0;
    glideGoal = 0;
    yawGoal = 0;
    pitchGoal = 0;
    smoothTurnX = 0;
    smoothTurnY = 0;
    turnX = 0;
    turnY = 0;
    goalPos.x = 0;
    goalPos.y = 0;
    goalPos.z = 0;
    goalDir.x = 0;
    goalDir.y = 0;
    goalDir.z = 0;
    turnScale = 0.25f;
    moveSpeed = 0.015625f;
}

void CameraDriver::increaseSpeed() {
    moveSpeed += 0.00390625f;
    if (advanceGoal > 0.0f) {
        advanceGoal = moveSpeed;
    } else if (advanceGoal < 0.0f) {
        advanceGoal = -moveSpeed;
    }
    if (glideGoal > 0.0f) {
        glideGoal = moveSpeed;
    } else if (glideGoal < 0.0f) {
        glideGoal = -moveSpeed;
    }
    if (liftGoal > 0.0f) {
        liftGoal = moveSpeed;
    } else if (liftGoal < 0.0f) {
        liftGoal = -moveSpeed;
    }
    if (strafeGoal > 0.0f) {
        strafeGoal = moveSpeed;
    } else if (strafeGoal < 0.0f) {
        strafeGoal = -moveSpeed;
    }
}

void CameraDriver::decreaseSpeed() {
    moveSpeed -= 0.00390625f;
    if (moveSpeed < 0.00390625f) {
        moveSpeed = 0.00390625f;
    }
}

void CameraDriver::getForward(Vec3f* out) {
    *out = viewForward;
}

void CameraDriver::getUp(Vec3f* out) {
    *out = viewUp;
}

void CameraDriver::getViewMatrix(Mat3f* out) {
    Vec3f* up = &viewUp;
    Vec3f* fwd = &viewForward;
    Vec3f side;
    side.x = up->y * fwd->z - up->z * fwd->y;
    side.y = up->z * viewForward.x - viewUp.x * fwd->z;
    side.z = viewUp.x * fwd->y - up->y * viewForward.x;
    out->m[0][0] = side.x;
    out->m[0][1] = side.y;
    out->m[0][2] = side.z;
    out->m[1][0] = -viewUp.x;
    out->m[1][1] = -viewUp.y;
    out->m[1][2] = -viewUp.z;
    out->m[2][0] = viewForward.x;
    out->m[2][1] = viewForward.y;
    out->m[2][2] = viewForward.z;
}

void CameraDriver::getGoalPos(Vec3f* out) {
    *out = goalPos;
}

void CameraDriver::setGoalPos(Vec3f* v) {
    goalPos = *v;
}

void CameraDriver::getGoalDir(Vec3f* out) {
    *out = goalDir;
}

void CameraDriver::setGoalDir(Vec3f* v) {
    goalDir = *v;
}

f32 Math_Product3(f32 a, f32 b, f32 c) {
    return a * b * c;
}

void CameraDriver::project(Vec3f* point, Vec3f* out) {
    camera->worldToScreen(&point->x, &out->x);
}

void CameraDriver::setViewAngle(f32 angle) {
    GameSubContext* game = gGameSubContext;
    CameraWindow w;
    f32 hw;
    f32 h;
    viewAngle = angle;
    h = game->nearClip * __sinf(angle * 0.008726646f);
    hw = h * 4.0f * 0.33333334f;
    w.left = -hw;
    w.top = -h;
    w.right = hw;
    w.bottom = h;
    if (camera != NULL) {
        camera->setWindow(&w);
    }
}

f32 CameraDriver::getFarPoint(Vec3f* out) {
    Vec3f p;
    Vec3f dir;
    Vec3f up;
    Vec3f d;
    f32 a = viewAngle * 0.008726646f;
    p = pos;
    getOrientation(&dir, &up);
    f32 c = __cosf(a);
    f32 k = camera->farClip / (c * c) * 0.5f;
    Vec3f_scale(&d, &dir, k);
    Vec3f_add(out, &p, &d);
    return k;
}

void CameraDriver::setBlendRate(f32 value) {
    blendRate = value;
}

static inline f32 absf(f32 x) {
    if (x < 0.0f) {
        return -x;
    }
    return x;
}

// out = a * t + b * (1 - t).
static inline void vec3_blend(Vec3f* out, Vec3f* a, Vec3f* b, f32 t) {
    Vec3f p;
    Vec3f q;
    f32 s = 1.0f - t;
    Vec3f* first = &p;
    Vec3f_scale(&p, a, t);
    Vec3f_scale(&q, b, s);
    Vec3f_add(out, first, &q);
}

// Blends the position and the forward vector toward their goals; their share falls as exp(-dt / 1000 * blendRate),
// the sum of its series up to a term below 1/64.
void CameraDriver::followTarget(s32 dt) {
    f32 t;
    f32 x = dt * 0.001f;

    if (100.0f <= blendRate) {
        t = 0.0f;
    } else {
        f32 k = -(x * blendRate);
        f32 term = k;
        t = 1.0f;
        t += term;
        for (s32 i = 2; i < 32; i++) {
            term = term * k * (f32)(1.0 / i);
            t += term;
            if (absf(term) < 0.015625f) {
                break;
            }
        }
    }
    smoothedPos = pos;
    vec3_blend(&smoothedPos, &smoothedPos, &goalPos, t);
    GameObject::moveTo(&smoothedPos, 1);
    getOrientation(&viewForward, &viewUp);
    vec3_blend(&viewForward, &viewForward, &goalDir, t);
    turnTo(&viewForward, &viewUp);
}
