#include "common.h"
#include "types/chase_camera.h"
#include "types/camera/n64_camera.h"
#include "types/game.h"
#include "src/main/math.h"
#include "src/seg2/game_settings.h"
#include "src/seg2/chase_camera.h"
#include "src/seg2/world_collision.h"
#include "src/seg2/player.h"
#include "src/main/name_utils.h"
#include "ultra_gu.h"

#ifdef NON_MATCHING
void ChaseCamera::applyZoomPreset(s32 g) {  // differs: the table row address is computed into $v1, not $v0
    s32 special = FALSE;
    if (gGameSubContext->unkE4 == 18 || gGameSubContext->unkE4 == 27) {
        special = TRUE;
    }
    ChaseCamera_Params* p;
    if (special) {
        g = 4;
    }
    p = gChaseCameraZoomPresets;
    p += g;
    gear = g;
    unk264 = p->unk0;
    unk260 = p->unk4;
    unk288 = p->unk8;
    unk28C = p->unkC;
    unk268 = p->unk10;
    unk294 = p->unk18 * 0.017453292519944444;
    unk298 = p->unk1C * 0.017453292519944444;
    unk2A0 = p->unk20 * 0.017453292519944444;
    setViewAngle(p->viewAngle);
}
#else
INCLUDE_ASM("src/seg2/chase_camera", applyZoomPreset__11ChaseCameral);
#endif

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

static inline void Vec3f_sub(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Vec3f_zero(Vec3f* v) {
    v->x = v->y = v->z = 0.0f;
}

#ifdef NON_MATCHING
ChaseCamera::ChaseCamera() {  // differs: register allocation and store order of the zeroed vectors
    Vec3f t;
    Vec3f dummy;
    gChaseCamera = this;
    unk430 = 0;
    unk434 = 0;
    unk420 = 0;
    unk424 = 0;
    unk428 = 0;
    unk42C = 0;
    unk438 = 1.0f;
    Vec3f_zero(&unk1E4);
    Vec3f_zero(&unk1F0);
    Vec3f_zero(&unk1FC);
    Vec3f_zero(&unk208);
    Vec3f_zero(&unk214);
    Vec3f_zero(&unk23C);
    Vec3f_zero(&unk248);
    Vec3f_zero(&unk254);
    Vec3f_zero(&unk270);
    Vec3f_zero(&unk27C);
    Vec3f_zero(&unk2A4);
    Vec3f_zero(&unk43C);
    Vec3f_zero(&unk220);
    camera = NULL;
    unk2D8 = 1;
    Vec3f_zero(&t);
    moveTo(&t, 1);
    Vec3f_zero(&unk150);
    Vec3f_zero(&unk448);
    unk448.x = 1.0f;
    unk454 = 0;
    unk2B0 = 0;
    gRandIndex = (gRandIndex + 1) & 0x3FF;
    unk2C0 = gRandTable[gRandIndex] & 3;
    unk26C = 10.0f;
    unk294 = 0.7853982f;
    unk298 = 0.13962634f;
    unk290 = 4.0f;
    unk29C = 10.0f;
    gear = 5;
    unk2B8 = gGameSettings->getCameraZoom(-1);
    unk2BC = 7;
    applyZoomPreset(gear);
    unk238 = 0;
    springPos = 0;
    springVel = 0;
    springMass = 1.0f;
    springDamping = 8.0f;
    springStiffness = 200.0f;
    unk23C = gPlayer->pos;
    gPlayer->getOrientation(&unk248, &dummy);
    gPlayer->getOrientation(&unk27C, &dummy);
    Vec3f_sub(&unk270, &unk23C, &unk27C);
    requestSnap();
    unk460 = 0;
    unk45C = 0;
}
#else
INCLUDE_ASM("src/seg2/chase_camera", __11ChaseCamera);
#endif

INCLUDE_ASM("src/seg2/chase_camera", trackTarget__11ChaseCamera);

INCLUDE_RODATA("src/seg2/chase_camera", sChaseCameraUp);

INCLUDE_ASM("src/seg2/chase_camera", updateView__11ChaseCameral);

void ChaseCamera::calcHeading() {
    Vec3f t;
    Vec3f_scale(&t, &unk27C, unk28C);
    Vec3f_add(&t, &unk1E4, &t);
    unk23C = t;
    unk23C.z = unk1E4.z;
    unk248 = unk23C;
    Vec3f_sub(&unk248, &unk248, &unk1E4);
    vec3_normalize(&unk248, &unk248);
    Vec3f up = sChaseCameraUp;
    Vec3f* f = &unk248;
    Vec3f* c = &unk254;
    unk254.x = f->y * up.z - f->z * up.y;
    c->y = f->z * up.x - unk248.x * up.z;
    c->z = unk248.x * up.y - f->y * up.x;
    vec3_normalize(c, c);
}

INCLUDE_ASM("src/seg2/chase_camera", updateTargets__11ChaseCameral);

INCLUDE_ASM("src/seg2/chase_camera", updateCamera__11ChaseCamerall);

void ChaseCamera::pushOutOf(GameObject* other) {
    Vec3f op;
    Vec3f d;
    Vec3f m;
    other->getObjectCenter(&op);
    f32 r = other->getBoundRadius();
    Vec3f_sub(&d, &unk150, &op);
    f32 dist = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    vec3_normalize(&d, &d);
    f32 pen = r + 5.0f - dist;
    if (pen < 0.0f) {
        Vec3f_scale(&m, &d, pen);
        Vec3f_add(&unk150, &unk150, &m);
    }
}

INCLUDE_RODATA("src/seg2/chase_camera", D_800B4F84);

INCLUDE_RODATA("src/seg2/chase_camera", _vt.11ChaseCamera);

void ChaseCamera::glideMinusOff() {
    unk42C = 0.0f;
}

void ChaseCamera::glideMinus() {
    unk42C = -1.0f;
}

void ChaseCamera::glidePlusOff() {
    unk42C = 0.0f;
}

void ChaseCamera::glidePlus() {
    unk42C = 1.0f;
}

void ChaseCamera::advanceMinusOff() {
    unk428 = 0.0f;
}

void ChaseCamera::advanceMinus() {
    unk428 = -1.0f;
}

void ChaseCamera::advancePlusOff() {
    unk428 = 0.0f;
}

void ChaseCamera::advancePlus() {
    unk428 = 1.0f;
}

void ChaseCamera::liftMinusOff() {
    unk424 = 0.0f;
}

void ChaseCamera::liftMinus() {
    unk424 = 1.0f;
}

void ChaseCamera::liftPlusOff() {
    unk424 = 0.0f;
}

void ChaseCamera::liftPlus() {
    unk424 = -1.0f;
}

void ChaseCamera::strafeMinusOff() {
    unk420 = 0.0f;
}

void ChaseCamera::strafeMinus() {
    unk420 = -1.0f;
}

void ChaseCamera::strafePlusOff() {
    unk420 = 0.0f;
}

void ChaseCamera::strafePlus() {
    unk420 = 1.0f;
}

void ChaseCamera::moveTo(Vec3f* p, s32 b) {
    Vec3f down = D_800B4F84;
    GameObject::moveTo(p, b);
    if (camera != NULL) {
        turnTo(&unk15C, &down);
        if (unk1D4 != 0) {
            GolCameraBase* cam = camera;
            cam->node->setForwardUp((f32*)&unk15C, (f32*)&down);
            cam->flags |= 1;
            cam = camera;
            cam->node->setPosition((f32*)p);
            cam->flags |= 1;
        }
    }
}

INCLUDE_ASM("src/seg2/chase_camera", render__11ChaseCamera);

void ChaseCamera::stepSpring(s32 ticks) {
    f32 dt = ticks * 0.001f;

    f32 spring = -(springPos * springStiffness);
    f32 damper = -(springVel * springDamping);

    springVel += ((spring + damper) / springMass) * dt;
    springPos += springVel * dt;
}

static inline f32 Vec3f_dot(Vec3f* a, Vec3f* b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void ChaseCamera::updateSlope() {
    f32 d = -(Vec3f_dot(&unk254, &unk208) * 0.2f);
    if (unk45C != 0) {
        unk2B0 -= d;
    }
    if (unk2B0 > unk290) {
        unk2B0 = unk290;
    } else if (unk2B0 < -unk290) {
        unk2B0 = -unk290;
    }
}

INCLUDE_ASM("src/seg2/chase_camera", attachToPlayer__11ChaseCamera);

INCLUDE_ASM("src/seg2/chase_camera", func_800D32F0);

#ifdef NON_MATCHING
f32 Math_TriangleAngle(f32 a, f32 b, f32 c) {  // differs: float register allocation (a*b first in the ROM)
    f32 ab = a * b;
    f32 cosv = (c * c - a * a - b * b) / (ab * -2.0f);
    if (cosv > 1.0f) {
        cosv = 1.0f;
    } else if (cosv < -1.0f) {
        cosv = -1.0f;
    }
    return gAcosTable[(s32)((cosv + 1.0f) * 511.5f) & 0x3FF];
}
#else
INCLUDE_ASM("src/seg2/chase_camera", Math_TriangleAngle);
#endif

void ChaseCamera::requestSnap() {
    gChaseCameraSnap = 1;
}

s32 Ground_DropPoint(Vec3f* pos, GolTriangle* result) {
    Vec3f below;
    Vec3f above;
    Vec3f hit;
    above.x = pos->x;
    above.y = pos->y;
    above.z = pos->z + 100.0f;
    below.x = pos->x;
    below.y = pos->y;
    below.z = pos->z - 100.0f;
    if (gWorldCollision->rayCastLocal(&above, &below, result, &hit)) {
        pos->x = hit.x;
        pos->y = hit.y;
        pos->z = hit.z;
        return 1;
    }
    return 0;
}

void ChaseCamera::setTurnInput(s32 a, f32 b, f32 c, s32 d) {
    f32 prevB = unk1C4;
    f32 prevC = unk1C8;
    unk1C4 = b;
    unk1C8 = c;
    unk1CC = prevB;
    unk1D0 = prevC;
}

void ChaseCamera::calcFollowOffset() {
    Vec3f p = pos;
    unk1FC.x = p.x - unk1E4.x;
    unk1FC.y = p.y - unk1E4.y;
    unk1FC.z = p.z - unk1E4.z;
}

void ChaseCamera::follow(ScriptedObject* target) {
    unk1E0 = target;
    unk1E4 = target->pos;
    calcFollowOffset();
}

void ChaseCamera::setCamera(GolCameraBase* cam) {
    Vec3f p;
    Vec3f* pp = &p;
    camera = cam;
    cam->node->getPosition((f32*)pp);
    moveTo(pp, 1);
    calcFollowOffset();
}

ChaseCamera::~ChaseCamera() {
    gChaseCamera = NULL;
}

void ChaseCamera::setZoomStep(s32 g) {
    unk2B8 = g;
    switch (g) {
        case 0:
            gear = 0;
            break;
        case 2:
            gear = 2;
            break;
        case 3:
            gear = 3;
            break;
        case 4:
            gear = 4;
            break;
        case 5:
            gear = 3;
            break;
        case 6:
            gear = 2;
            break;
        case 1:
        case 7:
            gear = 1;
            break;
    }
    applyZoomPreset(gear);
}

void ChaseCamera::cycleZoom() {
    s32 mode = gGameSubContext->unkE4;
    if (mode == 18 || mode == 27) {
        return;
    }
    unk2B8++;
    if (unk2B8 >= 8) {
        unk2B8 = 0;
    }
    gGameSettings->setCameraZoom((u8)unk2B8, (s8)mode);
    switch (unk2B8) {
        case 0:
            gear = 0;
            break;
        case 2:
            gear = 2;
            break;
        case 3:
            gear = 3;
            break;
        case 4:
            gear = 4;
            break;
        case 5:
            gear = 3;
            break;
        case 6:
            gear = 2;
            break;
        case 1:
        case 7:
            gear = 1;
            break;
    }
    applyZoomPreset(gear);
}

INCLUDE_RODATA("src/seg2/chase_camera", D_800B5288);

void ChaseCamera::func_800D3714(Vec3f* out) {
    *out = unk270;
}

void ChaseCamera::func_800D3734(Vec3f* v) {
    unk270 = *v;
}

void ChaseCamera::func_800D3754(Vec3f* v) {
    unk448 = *v;
}

void ChaseCamera::func_800D3774(f32 value) {
    unk454 = value;
}

void ChaseCamera::func_800D377C(Vec3f* v) {
    unk43C = *v;
}

void ChaseCamera::addSpringVelocity(f32 value) {
    springVel += value;
}

s32 ChaseCamera::getZoomPreset() {
    return gear;
}

void ChaseCamera::func_800D37BC(f32 value) {
    unk2A0 = value;
}

void ChaseCamera::func_800D37C4() {
    unk2D8 = 0;
}

void ChaseCamera::func_800D37CC() {
    unk2D8 = 1;
}

ChaseCamera* ChaseCamera_GetInstance() {
    return gChaseCamera;
}
