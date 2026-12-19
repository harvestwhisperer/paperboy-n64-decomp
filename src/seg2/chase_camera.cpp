#include "common.h"
#include "types/chase_camera.h"
#include "types/camera/n64_camera.h"
#include "types/game.h"
#include "types/world_object.h"
#include "types/track_obj.h"
#include "types/collision_manager.h"
#include "types/player.h"
#include "types/round_clock.h"
#include "types/ui_manager.h"
#include "types/level_table.h"
#include "types/game_object_manager.h"
#include "types/gol_camera_base.h"
#include "types/gol_transform_base.h"
#include "src/main/math.h"
#include "src/seg2/game_settings.h"
#include "src/seg2/chase_camera.h"
#include "src/seg2/world_collision.h"
#include "src/seg2/player.h"
#include "src/seg2/collision_manager.h"
#include "src/seg2/round_clock.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/level_table.h"
#include "src/main/name_utils.h"
#include "ultra_gu.h"

// The handling table, one row per gear: speeds, angles in degrees, the view angle.
ChaseCamera_Params gChaseCameraZoomPresets[7] = {
    { 10.0f, 1.0f, 26.0f, 20.0f, 1.0f, 35.0f, 22.0f, -9.0f, 0.0f },
    { 25.0f, 1.0f, 28.5f, 25.0f, 1.0f, 34.0f, 26.5f, -9.0f, 0.0f },
    { 25.0f, 1.0f, 35.0f, 30.0f, 1.0f, 33.0f, 31.0f, -9.0f, 0.0f },
    { 25.0f, 1.0f, 33.5f, 30.0f, 1.0f, 41.0f, 40.6f, -12.5f, 0.0f },
    { 25.0f, 1.0f, 32.0f, 30.0f, 1.0f, 49.0f, 50.0f, -16.0f, 0.0f },
    { 100.0f, 100.0f, 40.0f, 20.0f, 10.0f, 45.0f, 25.0f, -4.0f, -150.0f },
    { 100.0f, 100.0f, 10.0f, 10.0f, 10.0f, 45.0f, 22.0f, -9.0f, 0.0f },
};

s32 gChaseCameraSnap = 0;
s32 D_80127640 = 1;
Vec3f D_80127644 = { 1.0f, 0.0f, 0.0f };
s32 D_80127650 = 0;  // not used
f32 D_80127654 = 0.0f;
f32 D_80127658 = 0.0f;
ChaseCamera* gChaseCamera = NULL;

static inline Player* thePlayer() {
    return gPlayer;
}

static inline u16 nextRandom() {
    gRandIndex = (gRandIndex + 1) & 0x3FF;
    return gRandTable[gRandIndex];
}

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

static inline void Vec3f_cross(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline f32 Vec3f_dot(Vec3f* a, Vec3f* b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline f32 Vec3f_distSq(Vec3f* a, Vec3f* b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;
    return dx * dx + dy * dy + dz * dz;
}

static inline void Vec3f_zero(Vec3f* v) {
    v->x = v->y = v->z = 0.0f;
}

// out = a + b * s.
static inline void Vec3f_addScaled(Vec3f* out, Vec3f* a, Vec3f* b, f32 s) {
    Vec3f scaled;
    Vec3f_scale(&scaled, b, s);
    Vec3f_add(out, a, &scaled);
}

// out = a * s + b * t.
static inline void Vec3f_blend(Vec3f* out, Vec3f* a, f32 s, Vec3f* b, f32 t) {
    Vec3f scaled;
    Vec3f_scale(&scaled, a, s);
    Vec3f_addScaled(out, &scaled, b, t);
}

static inline s32 Vec3f_isZero(Vec3f* v) {
    s32 r = FALSE;

    if (v->x == 0.0f && v->y == 0.0f && v->z == 0.0f) {
        r = TRUE;
    }
    return r;
}

ChaseCamera* ChaseCamera_GetInstance() {
    return gChaseCamera;
}

void ChaseCamera::func_800D37CC() {
    unk2D8 = 1;
}

void ChaseCamera::func_800D37C4() {
    unk2D8 = 0;
}

void ChaseCamera::func_800D37BC(f32 value) {
    unk2A0 = value;
}

s32 ChaseCamera::getZoomPreset() {
    return gear;
}

void ChaseCamera::addSpringVelocity(f32 value) {
    springVel += value;
}

void ChaseCamera::func_800D377C(Vec3f* v) {
    unk43C = *v;
}

void ChaseCamera::func_800D3774(f32 value) {
    unk454 = value;
}

void ChaseCamera::func_800D3754(Vec3f* v) {
    unk448 = *v;
}

void ChaseCamera::func_800D3734(Vec3f* v) {
    unk270 = *v;
}

void ChaseCamera::func_800D3714(Vec3f* out) {
    *out = unk270;
}

void ChaseCamera::cycleZoom() {
    s32 mode = gGameSubContext->levelIndex;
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

ChaseCamera::~ChaseCamera() {
    gChaseCamera = NULL;
}

void ChaseCamera::setCamera(GolCameraBase* cam) {
    Vec3f p;
    Vec3f* pp = &p;
    camera = cam;
    cam->node->getPosition((f32*)pp);
    moveTo(pp, 1);
    calcFollowOffset();
}

void ChaseCamera::follow(ScriptedObject* target) {
    unk1E0 = target;
    unk1E4 = target->pos;
    calcFollowOffset();
}

void ChaseCamera::calcFollowOffset() {
    Vec3f p = pos;
    unk1FC.x = p.x - unk1E4.x;
    unk1FC.y = p.y - unk1E4.y;
    unk1FC.z = p.z - unk1E4.z;
}

void ChaseCamera::setTurnInput(s32 a, f32 b, f32 c, s32 d) {
    f32 prevB = unk1C4;
    f32 prevC = unk1C8;
    unk1C4 = b;
    unk1C8 = c;
    unk1CC = prevB;
    unk1D0 = prevC;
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

void ChaseCamera::applyZoomPreset(s32 g) {
    s32 special = FALSE;
    if (gGameSubContext->levelIndex == 18 || gGameSubContext->levelIndex == 27) {
        special = TRUE;
    }
    if (special) {
        g = 4;
    }
    gear = g;
    unk264 = gChaseCameraZoomPresets[g].unk0;
    unk260 = gChaseCameraZoomPresets[g].unk4;
    unk288 = gChaseCameraZoomPresets[g].unk8;
    unk28C = gChaseCameraZoomPresets[g].unkC;
    unk268 = gChaseCameraZoomPresets[g].unk10;
    unk294 = gChaseCameraZoomPresets[g].unk18 * 0.017453292519944444;
    unk298 = gChaseCameraZoomPresets[g].unk1C * 0.017453292519944444;
    unk2A0 = gChaseCameraZoomPresets[g].unk20 * 0.017453292519944444;
    setViewAngle(gChaseCameraZoomPresets[g].viewAngle);
}

ChaseCamera::ChaseCamera() {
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
    unk26C = 10.0f;
    unk294 = 0.7853982f;
    unk298 = 0.13962634f;
    unk290 = 4.0f;
    unk29C = 10.0f;
    unk2C0 = nextRandom() & 3;
    gear = 5;
    unk2B8 = (u8)gGameSettings->getCameraZoom(-1);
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

void ChaseCamera::requestSnap() {
    gChaseCameraSnap = 1;
}

f32 Math_TriangleAngle(f32 a, f32 b, f32 c) {
    f32 ab = a * b;
    ab *= -2.0f;
    f32 cosv = c * c - a * a - b * b;
    cosv /= ab;
    if (cosv > 1.0f) {
        cosv = 1.0f;
    } else if (cosv < -1.0f) {
        cosv = -1.0f;
    }
    return gAcosTable[(s32)((cosv + 1.0f) * 511.5f) & 0x3FF];
}

// Whether its description's kind (unk64) is 6 or 20.
s32 ChaseCamera::func_800D32F0() {
    s32 kind = desc->objectClass;

    if (kind == 6) {
        return 1;
    }
    return kind == 20;
}

// Takes the player's nearest object of group 3 as unk458: one with flag 0x100 becomes what the
// player carries (unless it carries one), another is separated from the player.
void ChaseCamera::attachToPlayer() {
    Player* player = thePlayer();
    Vec3f pos = player->pos;
    GameObject* o = player->nearestInGroupTo(3, pos);

    unk458 = (ScriptedObject*)o;
    if (o != NULL) {
        if (o->func_800FA9FC()) {
            if (gPlayer->unk234 == 0) {
                gPlayer->unk234 = (s32)o;
            }
        } else {
            // testAndSeparate ignores its object: called here on the grid.
            ((WorldCollision*)&gCollisionManager->table)->testAndSeparate(player, o);
        }
    }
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

void ChaseCamera::stepSpring(s32 ticks) {
    f32 dt = ticks * 0.001f;

    f32 spring = -(springPos * springStiffness);
    f32 damper = -(springVel * springDamping);

    springVel += ((spring + damper) / springMass) * dt;
    springPos += springVel * dt;
}

// Follows the target (unk1E0): unk1E4 is its position twice its up vector ahead, unk1F0 the
// previous one, unk208 the step (level); unk214 the player's ground point (the target point
// when there is none), its height kept within unk29C of the target's and held while the player
// is airborne (func_80105D48); the target's height eases a quarter towards it.
void ChaseCamera::trackTarget() {
    Vec3f dir;
    Vec3f up;
    Vec3f t;
    Vec3f prev;

    unk1F0 = unk1E4;
    unk1E4 = unk1E0->pos;
    unk1E0->getOrientation(&dir, &up);
    t.x = up.x + up.x;
    t.y = up.y + up.y;
    t.z = up.z + up.z;
    Vec3f_add(&unk1E4, &unk1E4, &t);
    prev = unk214;
    unk214 = gPlayer->unk47C.ground;
    if (Vec3f_isZero(&unk214)) {
        unk214 = unk1E4;
        prev = unk214;
    }
    t = pos;
    f32 z = unk1E4.z;
    f32 range = unk29C;
    f32 limit = z + range;
    if (limit < unk214.z) {
        unk214.z = limit;
    } else {
        limit = z - range;
        if (unk214.z < limit) {
            unk214.z = limit;
        }
    }
    if (gPlayer->func_80105D48()) {
        unk214.z = prev.z;
    }
    unk1E4.z = unk1E4.z * 0.75f + unk214.z * 0.25f;
    Vec3f_sub(&unk208, &unk1E4, &unk1F0);
    unk208.z = 0.0f;
}

// The view direction unk27C (level) and the camera point unk270, unk26C behind the target: the
// direction turns towards the target's motion (unk208, unk268 per second) while the player does
// not hold the camera; on the easy difficulty in odd game modes 1..9 it is unk448 turned by
// unk454; it swings around the object unk458 when the camera point comes within its radius
// (D_80127640 clear); modes 19 and 20 pull it back while the target is 70..120 units from the
// origin (unk45C), modes 11, 18 and 27 look at gGameObjectManager's unk4DC for 6 seconds once
// the level's goal is met (unk460); the distance blends unk260..unk264 by how straight ahead
// the target moves.
void ChaseCamera::updateView(s32 dt) {
    Vec3f motion;
    Vec3f dir;
    Vec3f up;
    Vec3f a;

    motion = unk208;
    vec3_normalize(&motion, &motion);
    f32 ahead = Vec3f_dot(&motion, &unk27C) + 1.0f;
    ahead *= 0.5f;
    if (unk2D8 != 0) {
        Vec3f_sub(&unk27C, &unk1E4, &unk270);
    }
    unk27C.z = 0.0f;
    vec2_normalize(&unk27C.x, &unk27C.x);
    if (gPlayer->unk1C0 == 0 && D_80127640 != 0) {
        f32 speed2 = Vec3f_dot(&unk208, &unk208);
        if (speed2 < 0.5f) {
            f32 rest = 1.0f - 2.0f * speed2;
            unk1E0->getOrientation(&dir, &up);
            Vec3f_cross(&a, &dir, &up);
            f32 turn = dt * 0.001f * unk268 * rest;
            f32 cosine = Vec3f_dot(&dir, &unk27C);
            f32 k = 1.0f - (1.0f - cosine) * 0.5f;
            turn *= 2.0f * (1.0f - k * k);
            f32 angle = gAcosTable[(s32)((cosine + 1.0f) * 511.5f) & 0x3FF];
            if (turn > 0.0f) {
                if (Vec3f_dot(&unk27C, &a) < 0.0f) {
                    if (turn < angle || cosine < 0.0f) {
                        vec3_rotate_axis_angle(&unk27C, &unk27C, &up, turn);
                    }
                } else {
                    if (turn < angle || cosine < 0.0f) {
                        vec3_rotate_axis_angle(&unk27C, &unk27C, &up, -turn);
                    }
                }
            }
        }
    }
    dir = (Vec3f){ 0.0f, 0.0f, 1.0f };
    s32 mode = gGameSubContext->levelIndex;
    if (gGameSettings->difficulty == 0) {
        switch (mode) {
            case 1:
            case 3:
            case 5:
            case 7:
            case 9: {
                unk27C = unk448;
                vec3_rotate_axis_angle(&unk448, &unk27C, &dir, (unk454 * 4.0f - 20.0f) / 180.0 * 3.14149265359);
                f32 blend = 0.1f;
                if (!gRoundClock->isPaused()) {
                    Vec3f_blend(&unk27C, &unk27C, blend, &D_80127644, 0.9f);
                }
                break;
            }
        }
    }
    vec3_normalize(&unk27C, &unk27C);
    f32 back = 13.0f;
    Vec3f_scale(&up, &unk27C, -back);
    Vec3f_add(&unk220, &unk1E4, &up);
    f32 margin = 7.0f;
    unk238 = 0.0f;
    if (unk458 != NULL) {
        unk238 = unk458->getBoundRadius();
        unk458->getObjectCenter(&up);
        unk22C = up;
        Vec3f_sub(&a, &unk220, &up);
        if (sqrtf(Vec3f_dot(&a, &a)) < unk238 + margin - 1.0f) {
            Vec3f b;
            Vec3f c;
            Vec3f d;
            Vec3f swung;
            D_80127640 = FALSE;
            Vec3f_sub(&b, &unk1E4, &up);
            f32 dist = sqrtf(Vec3f_dot(&b, &b));
            Vec3f_cross(&d, &b, &unk27C);
            f32 angle = Math_TriangleAngle(dist, back, unk238 + margin - 1.0f);
            if (d.z > 0.0f) {
                angle = -angle;
            }
            vec3_rotate_axis_angle(&b, &swung, &dir, angle);
            vec3_normalize(&swung, &swung);
            Vec3f_blend(&unk27C, &swung, 0.1f, &unk27C, 0.9f);
        } else {
            D_80127640 = TRUE;
        }
    } else {
        D_80127640 = TRUE;
    }
    unk27C.z = 0.0f;
    vec2_normalize(&unk27C.x, &unk27C.x);
    D_80127644 = unk27C;
    if ((u32)(mode - 19) < 2) {
        unk45C = 1;
    } else if (mode == 11 || mode == 18 || mode == 27) {
        unk460 = 1;
    }
    if (unk45C != 0) {
        f32 r2 = unk1E4.x * unk1E4.x + unk1E4.y * unk1E4.y;
        if (r2 < 14400.0f && r2 > 4900.0f) {
            vec3_normalize(&unk270, &up);
            Vec3f_scale(&a, &up, -0.05f);
            Vec3f_add(&unk27C, &unk27C, &a);
            vec3_normalize(&unk27C, &unk27C);
        } else {
            unk45C = 0;
        }
    } else if (unk460 != 0) {
        if (gLevelTable->isGoalMet()) {
            if (gRoundClock->elapsed - gRoundClock->limit * 1000 < 6000) {
                GameObject* goal = gGameObjectManager->unk4DC;
                if (goal != NULL) {
                    Vec3f b;
                    Vec3f c;
                    up = goal->pos;
                    a = pos;
                    Vec3f_sub(&up, &up, &unk270);
                    Vec3f_sub(&b, &up, &a);
                    f32 dist = sqrtf(Vec3f_dot(&b, &b));
                    if (dist > 40.0f) {
                        dist = 40.0f;
                    }
                    Vec3f_scale(&c, &up, 0.1f);
                    Vec3f_add(&unk27C, &unk27C, &c);
                    vec3_normalize(&unk27C, &unk27C);
                    applyZoomPreset(3);
                    setViewAngle(45.0f - dist * 0.5f);
                }
            } else {
                unk460 = 0;
                setViewAngle(45.0f);
            }
        } else if (mode != 11) {
            Vec3f_scale(&a, &unk270, dt * 0.001f * -0.033333335f);
            Vec3f_add(&unk27C, &unk27C, &a);
            vec3_normalize(&unk27C, &unk27C);
        }
    }
    if (gPlayer->unk1C0 == 0) {
        unk26C = (unk264 - unk260) * ahead;
        unk26C = unk26C + unk260;
    }
    Vec3f_scale(&up, &unk27C, unk26C);
    Vec3f_sub(&unk270, &unk1E4, &up);
}

void ChaseCamera::calcHeading(s32 dt) {
    Vec3f t;
    Vec3f_scale(&t, &unk27C, unk28C);
    Vec3f_add(&t, &unk1E4, &t);
    unk23C = t;
    unk23C.z = unk1E4.z;
    unk248 = unk23C;
    Vec3f_sub(&unk248, &unk248, &unk1E4);
    vec3_normalize(&unk248, &unk248);
    Vec3f up = { 0.0f, 0.0f, 1.0f };
    Vec3f* f = &unk248;
    Vec3f* c = &unk254;
    unk254.x = f->y * up.z - f->z * up.y;
    c->y = f->z * up.x - unk248.x * up.z;
    c->z = unk248.x * up.y - f->y * up.x;
    vec3_normalize(c, c);
}

// Sets the camera driver's goals from the target: the offset unk248 turned about unk254 by the
// pitch (unk294, unk298, unk434) and about the vertical by the roll (unk2A0 or a sixth of the
// slope unk2B0; the player's steering while it holds the camera, unk1C0), scaled to the
// distance unk288 (zoomed by unk438 while held); the look direction back at the target (or at
// gGameObjectManager's unk4DC once the level's goal is met, unk460); the sideways offset unk2B0
// follows the player's distance from unk43C; the spring lifts the camera.
void ChaseCamera::updateTargets(s32 dt) {
    Vec3f offset;
    Vec3f turned;
    Vec3f vertical;
    Vec3f side;
    Vec3f dir;
    Vec3f up;
    Vec3f look;
    Vec3f right;
    Vec3f d;
    Vec3f player;

    Vec3f_zero(&vertical);
    vertical.z = 1.0f;
    f32 seconds = dt * 0.001f;
    unk1E0->getOrientation(&dir, &up);
    s32 idle = FALSE;
    if (gPlayer->unk1A4 == 0) {
        idle = gPlayer->unk1A0 == 0;
    }
    if (idle) {
        D_80127654 *= 0.05f;
    } else {
        D_80127654 = (1.0f - Vec3f_dot(&dir, &unk27C)) * 0.05f;
    }
    D_80127654 = 0.0f;
    vec3_rotate_axis_angle(&unk248, &turned, &unk254, -(3.1415927f - (unk294 - D_80127654)) - unk434);
    f32 roll;
    if (gPlayer->unk1C0 != 0) {
        roll = unk430 + gPlayer->unk1D0 * 0.03f;
        unk430 = roll;
    } else {
        roll = unk2A0;
        if (roll == 0.0f) {
            roll = unk2B0 * 0.16666667f;
        }
        unk430 = roll;
    }
    D_80127658 = roll;
    vec3_rotate_axis_angle(&turned, &offset, &vertical, roll);
    vec3_normalize(&offset, &offset);
    Vec3f_scale(&offset, &offset, unk288 + D_80127654 * 100.0f);
    if (gPlayer->unk1C0 != 0) {
        Vec3f_scale(&offset, &offset, unk438);
    }
    Vec3f_cross(&side, &offset, &vertical);
    vec3_normalize(&side, &side);
    Vec3f_add(&offset, &offset, &unk1E4);
    Vec3f_sub(&look, &unk1E4, &offset);
    if (gPlayer->unk1C0 != 0) {
        unk438 += gPlayer->unk1D4 * 0.02f;
        if (unk438 > 1.0f) {
            unk438 = 1.0f;
        } else if (unk438 < 0.5f) {
            unk438 = 0.5f;
        }
    } else {
        unk434 = 0.0f;
        unk438 = 1.0f;
    }
    vec3_rotate_axis_angle(&look, &look, &side, -unk298 - D_80127654);
    vec3_normalize(&look, &look);
    if (unk460 != 0 && gLevelTable->isGoalMet()) {
        GameObject* goal = gGameObjectManager->unk4DC;
        if (goal != NULL) {
            right = goal->pos;
            Vec3f_sub(&right, &right, &offset);
            vec3_normalize(&right, &look);
            setBlendRate(5.0f);
        }
    }
    setGoalDir(&look);
    Vec3f_cross(&right, &look, &vertical);
    vec3_normalize(&right, &right);
    if (gChaseCameraSnap == 0) {
        if (!Vec3f_isZero(&unk43C)) {
            Vec3f_sub(&d, &unk43C, &unk1E4);
            player = gPlayer->pos;
            f32 dist2 = Vec3f_distSq(&unk43C, &player);
            f32 step = seconds * 4.0f;
            if (dist2 > 2500.0f) {
                if (unk2B0 > 0.0f) {
                    if (step < unk2B0) {
                        unk2B0 -= step;
                    } else {
                        unk2B0 = 0.0f;
                    }
                } else if (unk2B0 < -step) {
                    unk2B0 += step;
                } else {
                    unk2B0 = 0.0f;
                }
            } else if (dist2 < 1600.0f) {
                unk2B0 += Vec3f_dot(&right, &d) * 0.002f;
            }
            unk290 = unk288 * 0.1f;
            if (unk2B0 > unk290) {
                unk2B0 = unk290;
            } else if (unk2B0 < -unk290) {
                unk2B0 = -unk290;
            }
        }
    } else if (unk45C == 0) {
        unk2B0 = 0.0f;
    }
    if (unk45C == 0) {
        unk2B0 *= 0.95f;
    }
    Vec3f_scale(&d, &right, unk2B0);
    Vec3f_add(&offset, &offset, &d);
    offset.z += springPos;
    setGoalPos(&offset);
}

// Slot 60, the frame step: attach to the player's group-3 object; during the round's opening
// cut scene (gRoundClock unk38, unless unk460) run one of five scripted camera moves (unk2C0;
// 4 in game mode 2), else while paused ease unk2A0 back to 0 and stop unless a UI screen or the
// player holds it; the four tuning inputs adjust the current gear's handling row; then either
// snap to the target (gChaseCameraSnap) or follow it (view, heading, slope, spring, targets),
// and move the camera.
void ChaseCamera::updateCamera(s32 dt, s32 selected) {
    s32 tuned = FALSE;
    Vec3f up = { 0.0f, 0.0f, 1.0f };

    attachToPlayer();
    s32 run = TRUE;
    if (gRoundClock->unk38 != 0 && unk460 == 0) {
        if (gGameSubContext->levelIndex == 2) {
            unk2C0 = 4;
            unk298 = -0.2617994f;
        }
        s32 t = gRoundClock->elapsed - gRoundClock->limit * 1000;
        switch (unk2C0) {
            case 0:
                unk294 = 0.38397244f;
                unk2A0 += dt * 0.001f * 1.8f;
                break;
            case 1:
                unk294 = 0.5235988f;
                unk2A0 -= dt * 0.001f * 1.8f;
                break;
            case 2:
                unk294 = 0.6632251f;
                unk2A0 += dt * 0.001f * 0.6f;
                setViewAngle(__cosf(t * 0.003f) * 10.0f + 45.0f);
                break;
            case 3:
                unk294 = 0.6981317f;
                unk2A0 -= dt * 0.001f * 0.6f;
                setViewAngle(__cosf(t * 0.002f) * 5.0f + 45.0f);
                break;
            case 4:
                unk2A0 = __cosf(t * 0.002f) * 0.5f;
                break;
        }
    } else if (gRoundClock->isPaused()) {
        s32 held = FALSE;
        if (gUiManager->unk74 == 0) {
            held = gPlayer->unk1C0 == 0;
        }
        if (held) {
            run = FALSE;
        }
        f32 step = dt * 0.001f;
        if (step < unk2A0) {
            unk2A0 -= step;
        } else if (unk2A0 < -step) {
            unk2A0 += step;
        } else {
            unk2A0 = 0.0f;
        }
    } else {
        unk2C0 = (unk2C0 + 1) & 3;
    }
    if (unk420 != 0.0f) {
        tuned = TRUE;
        gChaseCameraZoomPresets[gear].unk8 += unk420;
    }
    if (unk42C != 0.0f) {
        tuned = TRUE;
        gChaseCameraZoomPresets[gear].viewAngle += unk42C;
    }
    if (unk1B8 != 0.0f) {
        tuned = TRUE;
        gChaseCameraZoomPresets[gear].unk18 += unk1B8 * 100.0f;
    }
    if (unk1B0 != 0.0f) {
        tuned = TRUE;
        gChaseCameraZoomPresets[gear].unk1C += unk1B0 * 100.0f;
    }
    if (tuned) {
        applyZoomPreset(gear);
    }
    unk1D4 = selected;
    up.z = -1.0f;
    if (gChaseCameraSnap != 0) {
        Vec3f a;
        Vec3f b;
        trackTarget();
        unk1F0 = unk1E4;
        Vec3f_zero(&unk208);
        unk1E0->getOrientation(&a, &b);
        vec3_normalize(&a, &unk27C);
        calcHeading(dt);
        springPos = 0.0f;
        updateTargets(dt);
        followTarget(dt);
        unk150 = unk174;
        gChaseCameraSnap = 0;
    } else if (run) {
        trackTarget();
        updateView(dt);
        calcHeading(dt);
        updateSlope();
        stepSpring(dt);
        updateTargets(dt);
        followTarget(dt);
    }
    Vec3f a = pos;
    moveTo(&a, 1);
    if (selected) {
        GolCameraBase* cam = camera;
        cam->node->setPosition((f32*)&a);
        cam->flags |= 1;
        cam = camera;
        cam->node->setForwardUp((f32*)&unk15C, (f32*)&up);
        cam->flags |= 1;
    }
}

void ChaseCamera::pushOutOf(GameObject* other) {
    Vec3f op;
    Vec3f d;
    Vec3f m;
    other->getObjectCenter(&op);
    f32 r = other->getBoundRadius();
    Vec3f_sub(&d, &unk150, &op);
    f32 dist = sqrtf(Vec3f_dot(&d, &d));
    vec3_normalize(&d, &d);
    f32 pen = r + 5.0f - dist;
    if (pen < 0.0f) {
        Vec3f_scale(&m, &d, pen);
        Vec3f_add(&unk150, &unk150, &m);
    }
}

// vfunc27: draws the world object while active and not hidden by the driver (unk1D4).
s32 ChaseCamera::render() {
    s32 r = 0;

    if ((flags & GAMEOBJ_ACTIVE) && unk1D4 == 0) {
        r = obj->draw();
    }
    return r;
}

void ChaseCamera::moveTo(Vec3f* p, s32 b) {
    Vec3f down = { 0.0f, 0.0f, -1.0f };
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

void ChaseCamera::strafePlus() {
    unk420 = 1.0f;
}

void ChaseCamera::strafePlusOff() {
    unk420 = 0.0f;
}

void ChaseCamera::strafeMinus() {
    unk420 = -1.0f;
}

void ChaseCamera::strafeMinusOff() {
    unk420 = 0.0f;
}

void ChaseCamera::liftPlus() {
    unk424 = -1.0f;
}

void ChaseCamera::liftPlusOff() {
    unk424 = 0.0f;
}

void ChaseCamera::liftMinus() {
    unk424 = 1.0f;
}

void ChaseCamera::liftMinusOff() {
    unk424 = 0.0f;
}

void ChaseCamera::advancePlus() {
    unk428 = 1.0f;
}

void ChaseCamera::advancePlusOff() {
    unk428 = 0.0f;
}

void ChaseCamera::advanceMinus() {
    unk428 = -1.0f;
}

void ChaseCamera::advanceMinusOff() {
    unk428 = 0.0f;
}

void ChaseCamera::glidePlus() {
    unk42C = 1.0f;
}

void ChaseCamera::glidePlusOff() {
    unk42C = 0.0f;
}

void ChaseCamera::glideMinus() {
    unk42C = -1.0f;
}

void ChaseCamera::glideMinusOff() {
    unk42C = 0.0f;
}
