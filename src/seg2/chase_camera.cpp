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
#include "ids/objects.h"
#include "ids/levels.h"

// The zoom presets: distances behind the player, angles in degrees, the view angle.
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
s32 gChaseCameraClear = 1;
Vec3f gChaseCameraLastDir = { 1.0f, 0.0f, 0.0f };
s32 D_80127650 = 0;  // not used
f32 gChaseCameraTurnPitch = 0.0f;
f32 gChaseCameraLastYaw = 0.0f;
ChaseCamera* gChaseCamera = NULL;

static inline Player* thePlayer() {
    return gPlayer;
}

static inline u16 nextRandom() {
    gRandIndex = (gRandIndex + 1) & (RAND_TABLE_SIZE - 1);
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

void ChaseCamera::enableAutoTurn() {
    autoTurn = 1;
}

void ChaseCamera::disableAutoTurn() {
    autoTurn = 0;
}

void ChaseCamera::setOrbitAngle(f32 value) {
    orbitAngle = value;
}

s32 ChaseCamera::getZoomPreset() {
    return zoomPreset;
}

void ChaseCamera::addSpringVelocity(f32 value) {
    springVel += value;
}

void ChaseCamera::setInterestPoint(Vec3f* v) {
    interestPoint = *v;
}

void ChaseCamera::setPathValue(f32 value) {
    pathValue = value;
}

void ChaseCamera::setPathDir(Vec3f* v) {
    pathDir = *v;
}

void ChaseCamera::setTrailPoint(Vec3f* v) {
    trailPoint = *v;
}

void ChaseCamera::getTrailPoint(Vec3f* out) {
    *out = trailPoint;
}

void ChaseCamera::cycleZoom() {
    s32 mode = gGameSubContext->levelIndex;
    if (mode == 18 || mode == LEVEL_COUNT - 1) {
        return;
    }
    zoomStep++;
    if (zoomStep >= 8) {
        zoomStep = 0;
    }
    gGameSettings->setCameraZoom((u8)zoomStep, (s8)mode);
    switch (zoomStep) {
        case 0:
            zoomPreset = 0;
            break;
        case 2:
            zoomPreset = 2;
            break;
        case 3:
            zoomPreset = 3;
            break;
        case 4:
            zoomPreset = 4;
            break;
        case 5:
            zoomPreset = 3;
            break;
        case 6:
            zoomPreset = 2;
            break;
        case 1:
        case 7:
            zoomPreset = 1;
            break;
    }
    applyZoomPreset(zoomPreset);
}

void ChaseCamera::setZoomStep(s32 g) {
    zoomStep = g;
    switch (g) {
        case 0:
            zoomPreset = 0;
            break;
        case 2:
            zoomPreset = 2;
            break;
        case 3:
            zoomPreset = 3;
            break;
        case 4:
            zoomPreset = 4;
            break;
        case 5:
            zoomPreset = 3;
            break;
        case 6:
            zoomPreset = 2;
            break;
        case 1:
        case 7:
            zoomPreset = 1;
            break;
    }
    applyZoomPreset(zoomPreset);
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
    followed = target;
    followPos = target->pos;
    calcFollowOffset();
}

void ChaseCamera::calcFollowOffset() {
    Vec3f p = pos;
    followOffset.x = p.x - followPos.x;
    followOffset.y = p.y - followPos.y;
    followOffset.z = p.z - followPos.z;
}

void ChaseCamera::setTurnInput(s32 a, f32 b, f32 c, s32 d) {
    f32 prevB = turnX;
    f32 prevC = turnY;
    turnX = b;
    turnY = c;
    smoothTurnX = prevB;
    smoothTurnY = prevC;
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
    if (gGameSubContext->levelIndex == 18 || gGameSubContext->levelIndex == LEVEL_COUNT - 1) {
        special = TRUE;
    }
    if (special) {
        g = 4;
    }
    zoomPreset = g;
    trailDistMax = gChaseCameraZoomPresets[g].trailDistMax;
    trailDistMin = gChaseCameraZoomPresets[g].trailDistMin;
    distance = gChaseCameraZoomPresets[g].distance;
    lookAhead = gChaseCameraZoomPresets[g].lookAhead;
    turnRate = gChaseCameraZoomPresets[g].turnRate;
    elevation = gChaseCameraZoomPresets[g].elevation * 0.017453292519944444;
    lookPitch = gChaseCameraZoomPresets[g].lookPitch * 0.017453292519944444;
    orbitAngle = gChaseCameraZoomPresets[g].orbitAngle * 0.017453292519944444;
    setViewAngle(gChaseCameraZoomPresets[g].viewAngle);
}

ChaseCamera::ChaseCamera() {
    Vec3f t;
    Vec3f dummy;
    gChaseCamera = this;
    yaw = 0;
    unk434 = 0;
    strafeInput = 0;
    liftInput = 0;
    advanceInput = 0;
    glideInput = 0;
    lookZoom = 1.0f;
    Vec3f_zero(&followPos);
    Vec3f_zero(&prevFollowPos);
    Vec3f_zero(&followOffset);
    Vec3f_zero(&followStep);
    Vec3f_zero(&groundPoint);
    Vec3f_zero(&headingPoint);
    Vec3f_zero(&heading);
    Vec3f_zero(&headingSide);
    Vec3f_zero(&trailPoint);
    Vec3f_zero(&viewDir);
    Vec3f_zero(&unk2A4);
    Vec3f_zero(&interestPoint);
    Vec3f_zero(&behindPoint);
    camera = NULL;
    autoTurn = 1;
    Vec3f_zero(&t);
    moveTo(&t, 1);
    Vec3f_zero(&smoothedPos);
    Vec3f_zero(&pathDir);
    pathDir.x = 1.0f;
    pathValue = 0;
    sideOffset = 0;
    trailDist = 10.0f;
    elevation = 0.7853982f;
    lookPitch = 0.13962634f;
    sideOffsetMax = 4.0f;
    groundRange = 10.0f;
    endMove = nextRandom() & 3;
    zoomPreset = 5;
    zoomStep = (u8)gGameSettings->getCameraZoom(-1);
    unk2BC = 7;
    applyZoomPreset(zoomPreset);
    obstacleRadius = 0;
    springPos = 0;
    springVel = 0;
    springMass = 1.0f;
    springDamping = 8.0f;
    springStiffness = 200.0f;
    headingPoint = gPlayer->pos;
    gPlayer->getOrientation(&heading, &dummy);
    gPlayer->getOrientation(&viewDir, &dummy);
    Vec3f_sub(&trailPoint, &headingPoint, &viewDir);
    requestSnap();
    bossLevel = 0;
    nearVolcano = 0;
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
    return gAcosTable[(s32)((cosv + 1.0f) * 511.5f) & (ACOS_TABLE_SIZE - 1)];
}

// Whether its description's class is a house or a collide object.
s32 ChaseCamera::func_800D32F0() {
    s32 kind = desc->objectClass;

    if (kind == OBJCLASS_HOUSE) {
        return 1;
    }
    return kind == OBJCLASS_COLLIDE;
}

// Takes the player's nearest object of group 3 as `obstacle`: a collide object becomes the
// ground the player can ride on (unless it has one), another is separated from the player.
void ChaseCamera::attachToPlayer() {
    Player* player = thePlayer();
    Vec3f pos = player->pos;
    GameObject* o = player->nearestInGroupTo(3, pos);

    obstacle = o;
    if (o != NULL) {
        if (o->isCollideObject()) {
            if (gPlayer->groundObject == 0) {
                gPlayer->groundObject = (CollideObject*)o;
            }
        } else {
            // testAndSeparate ignores its object: called here on the grid.
            ((WorldCollision*)&gCollisionManager->table)->testAndSeparate(player, o);
        }
    }
}

void ChaseCamera::updateSideOffset() {
    f32 d = -(Vec3f_dot(&headingSide, &followStep) * 0.2f);
    if (nearVolcano != 0) {
        sideOffset -= d;
    }
    if (sideOffset > sideOffsetMax) {
        sideOffset = sideOffsetMax;
    } else if (sideOffset < -sideOffsetMax) {
        sideOffset = -sideOffsetMax;
    }
}

void ChaseCamera::stepSpring(s32 ticks) {
    f32 dt = ticks * 0.001f;

    f32 spring = -(springPos * springStiffness);
    f32 damper = -(springVel * springDamping);

    springVel += ((spring + damper) / springMass) * dt;
    springPos += springVel * dt;
}

// Follows the target (followed): followPos is its position twice its up vector ahead, prevFollowPos the
// previous one, followStep the step (level); groundPoint the player's ground point (the target point
// when there is none), its height kept within groundRange of the target's and held while the player
// is on a ground that resets it (isOnResetGround); the target's height eases a quarter towards it.
void ChaseCamera::trackTarget() {
    Vec3f dir;
    Vec3f up;
    Vec3f t;
    Vec3f prev;

    prevFollowPos = followPos;
    followPos = followed->pos;
    followed->getOrientation(&dir, &up);
    t.x = up.x + up.x;
    t.y = up.y + up.y;
    t.z = up.z + up.z;
    Vec3f_add(&followPos, &followPos, &t);
    prev = groundPoint;
    groundPoint = gPlayer->headProbe.ground;
    if (Vec3f_isZero(&groundPoint)) {
        groundPoint = followPos;
        prev = groundPoint;
    }
    t = pos;
    f32 z = followPos.z;
    f32 range = groundRange;
    f32 limit = z + range;
    if (limit < groundPoint.z) {
        groundPoint.z = limit;
    } else {
        limit = z - range;
        if (groundPoint.z < limit) {
            groundPoint.z = limit;
        }
    }
    if (gPlayer->isOnResetGround()) {
        groundPoint.z = prev.z;
    }
    followPos.z = followPos.z * 0.75f + groundPoint.z * 0.25f;
    Vec3f_sub(&followStep, &followPos, &prevFollowPos);
    followStep.z = 0.0f;
}

// The view direction viewDir (level) and the camera point trailPoint, trailDist behind the target: the
// direction turns towards the target's motion (followStep, turnRate per second) while the player does
// not hold the camera; on the easy difficulty in the odd levels 1..9 (the first towns) it is pathDir turned by
// pathValue; it swings around `obstacle` when the camera point comes within its radius
// (gChaseCameraClear clear); levels 19 and 20 (the volcano ones) pull it back while the target is 70..120 units from the
// origin (nearVolcano), levels 11, 18 and 27 (the bosses') look at gGameObjectManager's boss for 6 seconds once
// the level's goal is met (bossLevel); the distance blends trailDistMin..trailDistMax by how straight ahead
// the target moves.
void ChaseCamera::updateView(s32 dt) {
    Vec3f motion;
    Vec3f dir;
    Vec3f up;
    Vec3f a;

    motion = followStep;
    vec3_normalize(&motion, &motion);
    f32 ahead = Vec3f_dot(&motion, &viewDir) + 1.0f;
    ahead *= 0.5f;
    if (autoTurn != 0) {
        Vec3f_sub(&viewDir, &followPos, &trailPoint);
    }
    viewDir.z = 0.0f;
    vec2_normalize(&viewDir.x, &viewDir.x);
    if (gPlayer->looking == 0 && gChaseCameraClear != 0) {
        f32 speed2 = Vec3f_dot(&followStep, &followStep);
        if (speed2 < 0.5f) {
            f32 rest = 1.0f - 2.0f * speed2;
            followed->getOrientation(&dir, &up);
            Vec3f_cross(&a, &dir, &up);
            f32 turn = dt * 0.001f * turnRate * rest;
            f32 cosine = Vec3f_dot(&dir, &viewDir);
            f32 k = 1.0f - (1.0f - cosine) * 0.5f;
            turn *= 2.0f * (1.0f - k * k);
            f32 angle = gAcosTable[(s32)((cosine + 1.0f) * 511.5f) & (ACOS_TABLE_SIZE - 1)];
            if (turn > 0.0f) {
                if (Vec3f_dot(&viewDir, &a) < 0.0f) {
                    if (turn < angle || cosine < 0.0f) {
                        vec3_rotate_axis_angle(&viewDir, &viewDir, &up, turn);
                    }
                } else {
                    if (turn < angle || cosine < 0.0f) {
                        vec3_rotate_axis_angle(&viewDir, &viewDir, &up, -turn);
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
                viewDir = pathDir;
                vec3_rotate_axis_angle(&pathDir, &viewDir, &dir, (pathValue * 4.0f - 20.0f) / 180.0 * 3.14149265359);
                f32 blend = 0.1f;
                if (!gRoundClock->isPaused()) {
                    Vec3f_blend(&viewDir, &viewDir, blend, &gChaseCameraLastDir, 0.9f);
                }
                break;
            }
        }
    }
    vec3_normalize(&viewDir, &viewDir);
    f32 back = 13.0f;
    Vec3f_scale(&up, &viewDir, -back);
    Vec3f_add(&behindPoint, &followPos, &up);
    f32 margin = 7.0f;
    obstacleRadius = 0.0f;
    if (obstacle != NULL) {
        obstacleRadius = obstacle->getBoundRadius();
        obstacle->getObjectCenter(&up);
        obstacleCenter = up;
        Vec3f_sub(&a, &behindPoint, &up);
        if (sqrtf(Vec3f_dot(&a, &a)) < obstacleRadius + margin - 1.0f) {
            Vec3f b;
            Vec3f c;
            Vec3f d;
            Vec3f swung;
            gChaseCameraClear = FALSE;
            Vec3f_sub(&b, &followPos, &up);
            f32 dist = sqrtf(Vec3f_dot(&b, &b));
            Vec3f_cross(&d, &b, &viewDir);
            f32 angle = Math_TriangleAngle(dist, back, obstacleRadius + margin - 1.0f);
            if (d.z > 0.0f) {
                angle = -angle;
            }
            vec3_rotate_axis_angle(&b, &swung, &dir, angle);
            vec3_normalize(&swung, &swung);
            Vec3f_blend(&viewDir, &swung, 0.1f, &viewDir, 0.9f);
        } else {
            gChaseCameraClear = TRUE;
        }
    } else {
        gChaseCameraClear = TRUE;
    }
    viewDir.z = 0.0f;
    vec2_normalize(&viewDir.x, &viewDir.x);
    gChaseCameraLastDir = viewDir;
    if ((u32)(mode - 19) < 2) {
        nearVolcano = 1;
    } else if (mode == 11 || mode == 18 || mode == LEVEL_COUNT - 1) {
        bossLevel = 1;
    }
    if (nearVolcano != 0) {
        f32 r2 = followPos.x * followPos.x + followPos.y * followPos.y;
        if (r2 < 14400.0f && r2 > 4900.0f) {
            vec3_normalize(&trailPoint, &up);
            Vec3f_scale(&a, &up, -0.05f);
            Vec3f_add(&viewDir, &viewDir, &a);
            vec3_normalize(&viewDir, &viewDir);
        } else {
            nearVolcano = 0;
        }
    } else if (bossLevel != 0) {
        if (gLevelTable->isGoalMet()) {
            if (gRoundClock->elapsed - gRoundClock->limit * 1000 < 6000) {
                GameObject* goal = gGameObjectManager->boss;
                if (goal != NULL) {
                    Vec3f b;
                    Vec3f c;
                    up = goal->pos;
                    a = pos;
                    Vec3f_sub(&up, &up, &trailPoint);
                    Vec3f_sub(&b, &up, &a);
                    f32 dist = sqrtf(Vec3f_dot(&b, &b));
                    if (dist > 40.0f) {
                        dist = 40.0f;
                    }
                    Vec3f_scale(&c, &up, 0.1f);
                    Vec3f_add(&viewDir, &viewDir, &c);
                    vec3_normalize(&viewDir, &viewDir);
                    applyZoomPreset(3);
                    setViewAngle(45.0f - dist * 0.5f);
                }
            } else {
                bossLevel = 0;
                setViewAngle(45.0f);
            }
        } else if (mode != 11) {
            Vec3f_scale(&a, &trailPoint, dt * 0.001f * -0.033333335f);
            Vec3f_add(&viewDir, &viewDir, &a);
            vec3_normalize(&viewDir, &viewDir);
        }
    }
    if (gPlayer->looking == 0) {
        trailDist = (trailDistMax - trailDistMin) * ahead;
        trailDist = trailDist + trailDistMin;
    }
    Vec3f_scale(&up, &viewDir, trailDist);
    Vec3f_sub(&trailPoint, &followPos, &up);
}

void ChaseCamera::calcHeading(s32 dt) {
    Vec3f t;
    Vec3f_scale(&t, &viewDir, lookAhead);
    Vec3f_add(&t, &followPos, &t);
    headingPoint = t;
    headingPoint.z = followPos.z;
    heading = headingPoint;
    Vec3f_sub(&heading, &heading, &followPos);
    vec3_normalize(&heading, &heading);
    Vec3f up = { 0.0f, 0.0f, 1.0f };
    Vec3f* f = &heading;
    Vec3f* c = &headingSide;
    headingSide.x = f->y * up.z - f->z * up.y;
    c->y = f->z * up.x - heading.x * up.z;
    c->z = heading.x * up.y - f->y * up.x;
    vec3_normalize(c, c);
}

// Sets the camera driver's goals from the target: the offset `heading` turned about `headingSide` by the
// pitch (elevation, lookPitch, unk434) and about the vertical (orbitAngle or a sixth of
// sideOffset; the player's steering while it holds the camera, turnScale), scaled to
// `distance` (zoomed by lookZoom while held); the look direction back at the target (or at
// gGameObjectManager's boss once the level's goal is met, bossLevel); the sideways offset sideOffset
// follows the player's distance from interestPoint; the spring lifts the camera.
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
    followed->getOrientation(&dir, &up);
    s32 idle = FALSE;
    if (gPlayer->backGrounded == 0) {
        idle = gPlayer->frontGrounded == 0;
    }
    if (idle) {
        gChaseCameraTurnPitch *= 0.05f;
    } else {
        gChaseCameraTurnPitch = (1.0f - Vec3f_dot(&dir, &viewDir)) * 0.05f;
    }
    gChaseCameraTurnPitch = 0.0f;
    vec3_rotate_axis_angle(&heading, &turned, &headingSide, -(3.1415927f - (elevation - gChaseCameraTurnPitch)) - unk434);
    f32 roll;
    if (gPlayer->looking != 0) {
        roll = yaw + gPlayer->stickX * 0.03f;
        yaw = roll;
    } else {
        roll = orbitAngle;
        if (roll == 0.0f) {
            roll = sideOffset * 0.16666667f;
        }
        yaw = roll;
    }
    gChaseCameraLastYaw = roll;
    vec3_rotate_axis_angle(&turned, &offset, &vertical, roll);
    vec3_normalize(&offset, &offset);
    Vec3f_scale(&offset, &offset, distance + gChaseCameraTurnPitch * 100.0f);
    if (gPlayer->looking != 0) {
        Vec3f_scale(&offset, &offset, lookZoom);
    }
    Vec3f_cross(&side, &offset, &vertical);
    vec3_normalize(&side, &side);
    Vec3f_add(&offset, &offset, &followPos);
    Vec3f_sub(&look, &followPos, &offset);
    if (gPlayer->looking != 0) {
        lookZoom += gPlayer->stickY * 0.02f;
        if (lookZoom > 1.0f) {
            lookZoom = 1.0f;
        } else if (lookZoom < 0.5f) {
            lookZoom = 0.5f;
        }
    } else {
        unk434 = 0.0f;
        lookZoom = 1.0f;
    }
    vec3_rotate_axis_angle(&look, &look, &side, -lookPitch - gChaseCameraTurnPitch);
    vec3_normalize(&look, &look);
    if (bossLevel != 0 && gLevelTable->isGoalMet()) {
        GameObject* goal = gGameObjectManager->boss;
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
        if (!Vec3f_isZero(&interestPoint)) {
            Vec3f_sub(&d, &interestPoint, &followPos);
            player = gPlayer->pos;
            f32 dist2 = Vec3f_distSq(&interestPoint, &player);
            f32 step = seconds * 4.0f;
            if (dist2 > 2500.0f) {
                if (sideOffset > 0.0f) {
                    if (step < sideOffset) {
                        sideOffset -= step;
                    } else {
                        sideOffset = 0.0f;
                    }
                } else if (sideOffset < -step) {
                    sideOffset += step;
                } else {
                    sideOffset = 0.0f;
                }
            } else if (dist2 < 1600.0f) {
                sideOffset += Vec3f_dot(&right, &d) * 0.002f;
            }
            sideOffsetMax = distance * 0.1f;
            if (sideOffset > sideOffsetMax) {
                sideOffset = sideOffsetMax;
            } else if (sideOffset < -sideOffsetMax) {
                sideOffset = -sideOffsetMax;
            }
        }
    } else if (nearVolcano == 0) {
        sideOffset = 0.0f;
    }
    if (nearVolcano == 0) {
        sideOffset *= 0.95f;
    }
    Vec3f_scale(&d, &right, sideOffset);
    Vec3f_add(&offset, &offset, &d);
    offset.z += springPos;
    setGoalPos(&offset);
}

// The frame step: attach to the player's group-3 object; once the round has ended (RoundClock::ending,
// unless bossLevel) run one of five scripted camera moves (endMove;
// 4 on level 2), else while paused ease orbitAngle back to 0 and stop unless a UI screen or the
// player holds it; the four tuning inputs adjust the zoom preset in use; then either
// snap to the target (gChaseCameraSnap) or follow it (view, heading, side offset, spring, targets),
// and move the camera.
void ChaseCamera::updateCamera(s32 dt, s32 selected) {
    s32 tuned = FALSE;
    Vec3f up = { 0.0f, 0.0f, 1.0f };

    attachToPlayer();
    s32 run = TRUE;
    if (gRoundClock->ending != 0 && bossLevel == 0) {
        if (gGameSubContext->levelIndex == 2) {
            endMove = 4;
            lookPitch = -0.2617994f;
        }
        s32 t = gRoundClock->elapsed - gRoundClock->limit * 1000;
        switch (endMove) {
            case 0:
                elevation = 0.38397244f;
                orbitAngle += dt * 0.001f * 1.8f;
                break;
            case 1:
                elevation = 0.5235988f;
                orbitAngle -= dt * 0.001f * 1.8f;
                break;
            case 2:
                elevation = 0.6632251f;
                orbitAngle += dt * 0.001f * 0.6f;
                setViewAngle(__cosf(t * 0.003f) * 10.0f + 45.0f);
                break;
            case 3:
                elevation = 0.6981317f;
                orbitAngle -= dt * 0.001f * 0.6f;
                setViewAngle(__cosf(t * 0.002f) * 5.0f + 45.0f);
                break;
            case 4:
                orbitAngle = __cosf(t * 0.002f) * 0.5f;
                break;
        }
    } else if (gRoundClock->isPaused()) {
        s32 held = FALSE;
        if (gUiManager->introRunning == 0) {
            held = gPlayer->looking == 0;
        }
        if (held) {
            run = FALSE;
        }
        f32 step = dt * 0.001f;
        if (step < orbitAngle) {
            orbitAngle -= step;
        } else if (orbitAngle < -step) {
            orbitAngle += step;
        } else {
            orbitAngle = 0.0f;
        }
    } else {
        endMove = (endMove + 1) & 3;
    }
    if (strafeInput != 0.0f) {
        tuned = TRUE;
        gChaseCameraZoomPresets[zoomPreset].distance += strafeInput;
    }
    if (glideInput != 0.0f) {
        tuned = TRUE;
        gChaseCameraZoomPresets[zoomPreset].viewAngle += glideInput;
    }
    if (pitchGoal != 0.0f) {
        tuned = TRUE;
        gChaseCameraZoomPresets[zoomPreset].elevation += pitchGoal * 100.0f;
    }
    if (yawGoal != 0.0f) {
        tuned = TRUE;
        gChaseCameraZoomPresets[zoomPreset].lookPitch += yawGoal * 100.0f;
    }
    if (tuned) {
        applyZoomPreset(zoomPreset);
    }
    isSelected = selected;
    up.z = -1.0f;
    if (gChaseCameraSnap != 0) {
        Vec3f a;
        Vec3f b;
        trackTarget();
        prevFollowPos = followPos;
        Vec3f_zero(&followStep);
        followed->getOrientation(&a, &b);
        vec3_normalize(&a, &viewDir);
        calcHeading(dt);
        springPos = 0.0f;
        updateTargets(dt);
        followTarget(dt);
        smoothedPos = goalPos;
        gChaseCameraSnap = 0;
    } else if (run) {
        trackTarget();
        updateView(dt);
        calcHeading(dt);
        updateSideOffset();
        stepSpring(dt);
        updateTargets(dt);
        followTarget(dt);
    }
    Vec3f a = pos;
    moveTo(&a, 1);
    if (selected) {
        GolCameraBase* cam = camera;
        cam->node->setPosition((f32*)&a);
        cam->flags |= CAMERA_VIEW_DIRTY;
        cam = camera;
        cam->node->setForwardUp((f32*)&viewForward, (f32*)&up);
        cam->flags |= CAMERA_VIEW_DIRTY;
    }
}

void ChaseCamera::pushOutOf(GameObject* other) {
    Vec3f op;
    Vec3f d;
    Vec3f m;
    other->getObjectCenter(&op);
    f32 r = other->getBoundRadius();
    Vec3f_sub(&d, &smoothedPos, &op);
    f32 dist = sqrtf(Vec3f_dot(&d, &d));
    vec3_normalize(&d, &d);
    f32 pen = r + 5.0f - dist;
    if (pen < 0.0f) {
        Vec3f_scale(&m, &d, pen);
        Vec3f_add(&smoothedPos, &smoothedPos, &m);
    }
}

// Draws the world object while active and not hidden by the driver (isSelected).
s32 ChaseCamera::render() {
    s32 r = 0;

    if ((flags & GAMEOBJ_ACTIVE) && isSelected == 0) {
        r = obj->draw();
    }
    return r;
}

void ChaseCamera::moveTo(Vec3f* p, s32 b) {
    Vec3f down = { 0.0f, 0.0f, -1.0f };
    GameObject::moveTo(p, b);
    if (camera != NULL) {
        turnTo(&viewForward, &down);
        if (isSelected != 0) {
            GolCameraBase* cam = camera;
            cam->node->setForwardUp((f32*)&viewForward, (f32*)&down);
            cam->flags |= CAMERA_VIEW_DIRTY;
            cam = camera;
            cam->node->setPosition((f32*)p);
            cam->flags |= CAMERA_VIEW_DIRTY;
        }
    }
}

void ChaseCamera::strafePlus() {
    strafeInput = 1.0f;
}

void ChaseCamera::strafePlusOff() {
    strafeInput = 0.0f;
}

void ChaseCamera::strafeMinus() {
    strafeInput = -1.0f;
}

void ChaseCamera::strafeMinusOff() {
    strafeInput = 0.0f;
}

void ChaseCamera::liftPlus() {
    liftInput = -1.0f;
}

void ChaseCamera::liftPlusOff() {
    liftInput = 0.0f;
}

void ChaseCamera::liftMinus() {
    liftInput = 1.0f;
}

void ChaseCamera::liftMinusOff() {
    liftInput = 0.0f;
}

void ChaseCamera::advancePlus() {
    advanceInput = 1.0f;
}

void ChaseCamera::advancePlusOff() {
    advanceInput = 0.0f;
}

void ChaseCamera::advanceMinus() {
    advanceInput = -1.0f;
}

void ChaseCamera::advanceMinusOff() {
    advanceInput = 0.0f;
}

void ChaseCamera::glidePlus() {
    glideInput = 1.0f;
}

void ChaseCamera::glidePlusOff() {
    glideInput = 0.0f;
}

void ChaseCamera::glideMinus() {
    glideInput = -1.0f;
}

void ChaseCamera::glideMinusOff() {
    glideInput = 0.0f;
}
