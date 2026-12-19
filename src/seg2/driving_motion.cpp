#include "common.h"
#include "types/driving_motion.h"
#include "types/scripted_object.h"
#include "types/world_collision.h"
#include "types/game.h"
#include "src/seg2/world_collision.h"
#include "src/seg2/player.h"
#include "src/seg2/driving_motion.h"
#include "types/player.h"
#include "types/game_settings.h"
#include "types/chase_camera.h"
#include "src/seg2/game_settings.h"
#include "src/seg2/chase_camera.h"
#include "types/round_clock.h"
#include "types/cheat_codes.h"
#include "types/level_table.h"
#include "types/particle_effect.h"
#include "types/collide_object.h"
#include "types/track_obj.h"
#include "src/main/math.h"
#include "src/main/name_utils.h"
#include "src/main/game_context.h"
#include "src/seg2/round_clock.h"
#include "src/seg2/cheat_codes.h"
#include "src/seg2/level_table.h"
#include "ultra_gu.h"
#include "ids/sounds.h"
#include "ids/tokens/obb.h"

f32 sDrivingClampedLen = 0.0f;
// Two values nothing refers to.
f32 D_80129014 = 1.0f;
f32 D_80129018 = 1.0f;

void DrivingMotion::getSafePos(Vec3f* out) {
    *out = unk7C;
}

void DrivingMotion::getPendingSafePos(Vec3f* out) {
    *out = unk88;
}

s32 DrivingMotion::hasPendingSafePos() {
    return unk94;
}

s32 Driving_SnapToGround(Vec3f* pos, GolTriangle* tri) {
    Vec3f to;
    Vec3f from;
    Vec3f hit;

    from.x = pos->x;
    from.y = pos->y;
    from.z = pos->z + 10.0f;
    to.x = pos->x;
    to.y = pos->y;
    to.z = pos->z - 10.0f;
    if (gWorldCollision->rayCastLocal(&from, &to, tri, &hit)) {
        if (pos->z < hit.z) {
            pos->x = hit.x;
            pos->y = hit.y;
            pos->z = hit.z;
            return 1;
        }
        return 0;
    }
    return 0;
}

// Restarts the timer (and vfunc6) unless it ran out or the player is busy (isFast);
// TRUE if restarted.
s32 DrivingMotion::respawn() {
    if (timer < 0x294 && !((Player*)obj)->isFast()) {
        timer = 0x294;
        unk3C = 1;
        reset();
        return 1;
    }
    timer = 0;
    return 0;
}

DrivingMotion::DrivingMotion() {
    Player* player;

    kind = 0x3A;
    timer = 0x294;
    obj = NULL;
    lean = 0.0f;
    unkA0 = 1000;
    unk34 = 12.0f;
    unk38 = 60.0f;
    player = gPlayer;
    probes[0] = &player->unk260;
    probes[1] = &player->unk2CC;
    probes[2] = &player->unk338;
    probes2[0] = probes[3] = &player->unk3A4;
    probes2[1] = probes[4] = &player->unk410;
    probes2[2] = probes[5] = &player->unk47C;
}

DrivingMotion::~DrivingMotion() {
}

// vfunc3: marks the player as driven and takes the tuning from the object's keys (0x33, 0x32,
// 0x3D, 0x3E, 0x40, 0x3F, with defaults); clears the probes' contact.
void DrivingMotion::begin() {
    ((Player*)obj)->unk1B8 = 1;
    if (obj->hasVar(OBB_VAR_ROTSPEED)) {
        unkC = obj->getVar(OBB_VAR_ROTSPEED) * 0.125f;
    } else {
        unkC = 2.0f;
    }
    if (obj->hasVar(OBB_VAR_SPEED)) {
        unk10 = obj->getVar(OBB_VAR_SPEED);
    } else {
        unk10 = 14.0f;
    }
    if (obj->hasVar(OBB_VAR_ACCEL)) {
        unk14 = obj->getVar(OBB_VAR_ACCEL);
    } else {
        unk14 = 0.0625f;
    }
    if (obj->hasVar(OBB_VAR_BRAKE)) {
        unk18 = obj->getVar(OBB_VAR_BRAKE);
    } else {
        unk18 = 20.0f;
    }
    if (obj->hasVar(OBB_VAR_FULLTURN)) {
        unk20 = obj->getVar(OBB_VAR_FULLTURN);
    } else {
        unk20 = unk10;
    }
    if (obj->hasVar(OBB_VAR_HALFTURN)) {
        unk24 = obj->getVar(OBB_VAR_HALFTURN);
    } else {
        unk24 = 2.0f * unk10;
    }
    unk2C = 1.0f;
    unk28 = 1.0f;
    unk30 = 1.0f;
    probes[0]->onGround = 0;
    probes[1]->onGround = 0;
    probes[2]->onGround = 0;
    probes[3]->onGround = 0;
    probes[4]->onGround = 0;
    probes[5]->onGround = 0;
    unk3C = 0;
    unk44 = gGameSettings->unk1E * 0.01f + 0.5f;
}

static inline s32 vec3_isZero(Vec3f* v) {
    s32 zero = FALSE;

    if (v->x == 0.0f && v->y == 0.0f && v->z == 0.0f) {
        zero = TRUE;
    }
    return zero;
}

// vfunc6: puts the player back at the safe position (5 up), level, facing the way it faced
// (turned round if it was upside down), stopped and stunned for 5 s; the camera blends back.
void DrivingMotion::reset() {
    Vec3f pos;
    Vec3f vel;
    Vec3f dir;
    Vec3f up;
    f32 speed;
    Player* player = (Player*)obj;

    player->handleEvent(OBB_EV_LandSoft);
    obj->getOrientation(&dir, &up);
    TrickCounter_startJump(&player->tricks);
    player->custom(0x10);
    unk6C = 0;
    unk3C = 0;
    timer = 0x294;
    unk94 = 0;
    pos = unk7C;
    dir.z = 0.0f;
    pos.z += 5.0f;
    if (up.z < dir.z) {
        dir.z = -dir.z;
        dir.x = -dir.x;
        dir.y = -dir.y;
    }
    up.x = 0.0f;
    up.y = 0.0f;
    vel.z = 0.0f;
    vel.y = 0.0f;
    vel.x = 0.0f;
    speed = 0.0f;
    up.z = 1.0f;
    if (vec3_isZero(&dir)) {
        dir.x = 1.0f;
    }
    ((Player*)obj)->unk234 = NULL;
    obj->setMotion(&vel, speed);
    obj->turnTo(&dir, &up);
    obj->moveTo(&pos, 1);
    ((Player*)obj)->unk230 = 0.0f;
    ((Player*)obj)->stun(5000);
    gChaseCamera->setBlendRate(3.0f);
}

// Words of GroundSurface (world_collision's) that its header does not have yet (reported).
#define SURFACE_F32(s, off) (*(f32*)((u8*)(s) + (off)))

static inline f32 absf(f32 x) {
    if (x < 0.0f) {
        return -x;
    }
    return x;
}

static inline f32 minf(f32 a, f32 b) {
    if (a < b) {
        return a;
    }
    return b;
}

static inline void vec3_clear(Vec3f* v) {
    v->z = 0.0f;
    v->y = 0.0f;
    v->x = 0.0f;
}

static inline void vec3_sum(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void vec3_diff(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void vec3_scaled(Vec3f* out, Vec3f* v, f32 s) {
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static inline void vec3_scale(Vec3f* v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

// out = a + b * s
#define VEC3_OFFSET(out, a, b, s) \
    out.x = a.x + b.x * s;        \
    out.y = a.y + b.y * s;        \
    out.z = a.z + b.z * s

// out = a + b * s, the product in a vector of its own.
static inline void vec3_addScaled(Vec3f* out, Vec3f* a, Vec3f* b, f32 s) {
    Vec3f d;

    vec3_scaled(&d, b, s);
    vec3_sum(out, a, &d);
}

static inline void vec3_cross(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline f32 vec3_dot(Vec3f* a, Vec3f* b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline f32 vec3_length(Vec3f* v) {
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

// out = the part of `v` along `axis`.
static inline void vec3_project(Vec3f* out, Vec3f* v, Vec3f* axis) {
    Vec3f n;

    vec3_normalize(axis, &n);
    vec3_scaled(out, &n, vec3_dot(v, &n));
}

static inline s32 Driving_isState33(Player* p) {
    return p->state == 0x33;
}

static inline s32 Driving_noTarget(Player* p) {
    return p->unk1A4 == 0 && p->unk1A0 == 0;
}

static inline s32 Driving_posing(Player* p) {
    return p->unk184 | p->unk188 | p->unk18C | p->unk190;
}

static inline s32 Driving_turning(Player* p) {
    return p->unk164 != 0 || p->unk168 != 0;
}

static inline s32 Driving_pitchHeld(Player* p) {
    return (p->unk16C != 0 || p->unk170 != 0) && Driving_noTarget(p);
}

static inline s32 Driving_pedalling(Player* p) {
    return p->unk154 != 0 && p->unk158 == 0;
}

static inline s32 Driving_coasting(Player* p) {
    return p->unk154 == 0 && p->unk178 == 0;
}

static inline s32 Driving_hasTargets(Player* p) {
    return p->unk1A0 != 0 && p->unk1A4 != 0;
}

static inline s32 Driving_landed(Player* p, s32 wasDown) {
    return !wasDown && p->unk198 != 0 && p->unk19C != 0;
}

static inline s32 Driving_onGround(Player* p) {
    return p->unk19C != 0 && p->unk198 != 0;
}

// Keeps `p` (flat) within `limit` units of the route line: the player's route point (0x50C) along
// the route's direction (0x500).
#define CLAMP_TO_ROUTE(p, limit)                                      \
    {                                                                 \
        Vec3f routeDir;                                               \
        Vec3f routePoint;                                             \
        Vec3f off;                                                    \
        Vec3f part;                                                   \
        Vec3f d;                                                      \
                                                                      \
        routeDir = player->unk500;                                    \
        routePoint = player->unk50C;                                  \
        routePoint.z = 0.0f;                                          \
        routeDir.z = 0.0f;                                            \
        vec3_diff(&d, p, &routePoint);                                \
        vec3_scaled(&part, &routeDir, vec3_dot(&d, &routeDir));       \
        off.x = d.x - part.x;                                         \
        off.y = d.y - part.y;                                         \
        off.z = 0.0f;                                                 \
        sDrivingClampedLen = vec3_length(&off);                       \
        if (sDrivingClampedLen > limit) {                             \
            sDrivingClampedLen = limit;                               \
            vec3_normalize(&off, &off);                               \
            vec3_scale(&off, sDrivingClampedLen);                     \
            vec3_sum(p, &routePoint, &part);                          \
            vec3_sum(p, p, &off);                                     \
        }                                                             \
    }

static inline s32 Driving_scores(Player* p, s32 wasDown) {
    return (!wasDown && p->unk198 != 0 && p->unk19C != 0) || p->unk1CC != 0;
}

// Whether a wheel's ground is a place to respawn at (not water or the like: kinds 0x2D, 0x2E, 0x33).
static inline s32 Driving_isSafe(GroundProbe* probe) {
    return probe->surface == NULL ||
           (probe->surface->kind != 0x2D && probe->surface->kind != 0x33 && probe->surface->kind != 0x2E);
}

// vfunc4: drives the player. The stick steers (the turn buttons twice as hard) and pitches the
// bike in the air (levelling it toward 30 degrees nose up otherwise); the speed eases toward the
// ground's top speed (none uphill past 30 degrees, a rail at an angle pulls harder), brakes or
// slides on the ground's grip; gravity (key 0x34, a third with the moon cheat). On easy routes the
// bike is kept within 12/13 units of the route line. Rays at the front and back stop it at
// walls; the front and back wheels (probes 0/3 and 1/4, the second ground of Player::unk234 too)
// follow the ground, which sets the surface's factors and name; deadly ground or a fall upside
// down resets it. Landing scores the jump's trick (TrickCounter) and plays its effects; the
// bike leans into turns. The position is kept as the safe respawn point on safe ground.
void DrivingMotion::update(s32 dt) {
    Player* player = (Player*)obj;
    Vec3f pos;
    Vec3f vel;
    Vec3f along;
    Vec3f slide;
    Vec3f oldVel;
    Vec3f dir;
    Vec3f up;
    Vec3f move;
    Vec3f next;
    Vec3f front;
    Vec3f oldFront;
    Vec3f back;
    Vec3f oldBack;
    Vec3f head;
    Vec3f oldDir;
    Vec3f oldPos;
    Vec3f vertical;
    Vec3f side;
    f32 speed;
    f32 steer;
    f32 pitchIn;
    f32 fdt;
    f32 t;
    f32 yaw;
    f32 pitch;
    s32 level;
    s32 followRoute;
    GameSubContext* sub;

    if (Driving_isState33(player)) {
        unkA0 = 0;
    } else {
        unkA0 += dt;
    }
    sub = gGameSubContext;
    player->unk1B8 = 1;
    level = sub->levelIndex;
    followRoute = FALSE;
    if (gGameSettings->difficulty == 0 && sub->unk164 == 0 && sub->unk168 == 0 &&
        (level == 1 || level == 3 || level == 5 || level == 7 || level == 9)) {
        followRoute = TRUE;
    }
    steer = player->unk1D0;
    steer *= unk44;
    pitchIn = player->unk1D4;
    pitchIn *= unk44;
    fdt = dt;
    t = fdt * 0.001f;
    yaw = unkC * t;
    obj->getOrientation(&dir, &up);
    pos = obj->pos;
    obj->getMotion(&vel, &speed);
    oldPos = pos;
    oldVel = vel;
    yaw *= steer;
    f32 drag = 0.99f;
    if (gRoundClock->unk38 != 0) {
        if (unk6C != 0) {
            reset();
            return;
        }
        if (probes2[0]->surface != NULL && (u32)(probes2[0]->surface->kind - 0x2D) < 2) {
            reset();
            return;
        }
    } else if ((u32)unk6C >= 0x5B) {
        reset();
        return;
    }

    // Pitch: the stick in the air, else level toward 30 degrees nose up.
    vertical.x = 0.0f;
    vertical.y = 0.0f;
    vertical.z = 1.0f;
    VEC3_OFFSET(oldBack, pos, dir, -1.0f);
    VEC3_OFFSET(oldFront, pos, dir, 2.0f);
    oldDir = dir;
    pitch = 0.0f;
    if (Driving_noTarget(player) && Driving_posing(player) == 0) {
        f32 target;

        if (absf(pitchIn) > 0.1f) {
            target = -(pitchIn * 0.0078125f);
        } else {
            Vec3f cross;
            Vec3f level;

            target = 0.0f;
            level = vertical;
            vec3_cross(&side, &dir, &up);
            vec3_normalize(&side, &side);
            vec3_rotate_axis_angle(&level, &level, &side, -0.5235983f);
            vec3_cross(&cross, &level, &up);
            vec3_rotate_axis_angle(&up, &up, &side, vec3_dot(&side, &cross) * 0.5f);
            vec3_cross(&side, &dir, &up);
            vec3_normalize(&side, &side);
            vec3_cross(&dir, &up, &side);
            vec3_normalize(&dir, &dir);
        }
        pitch = player->unk230;
        if (pitch < target) {
            pitch += t * 0.0078125f;
            if (pitch > target) {
                pitch = target;
            }
        } else if (pitch > target) {
            pitch -= t * 0.0078125f;
            if (pitch < target) {
                pitch = target;
            }
        }
        player->unk230 = pitch;
        pitch *= fdt;
    } else {
        player->unk230 = 0.0f;
    }
    if (up.z > 0.0f) {
        up = vertical;
    } else if (up.z < 0.0f) {
        up = vertical;
        up.z = -1.0f;
    }
    vec3_cross(&side, &dir, &up);
    vec3_normalize(&side, &side);
    vec3_cross(&up, &side, &dir);
    vec3_normalize(&up, &up);
    vec3_cross(&dir, &up, &side);
    vec3_normalize(&dir, &dir);

    // Speed along the heading: accelerate toward the ground's top speed, or brake.
    vec3_project(&along, &vel, &dir);
    if (vec3_dot(&along, &dir) > 0.0f) {
        speed = vec3_length(&along);
    } else {
        speed = -vec3_length(&along);
    }
    s32 pulled = FALSE;
    if (!Driving_noTarget(player)) {
        f32 grip = probes2[1]->normal.z;
        f32 top;

        if (grip < 0.0f) {
            grip = 0.0f;
        }
        if (player->unk158 == 0) {
            CollideObject* rail = player->unk234;

            if (rail != NULL && rail->desc->unk70 == 0x32) {
                Vec3f railUp;
                Vec3f railDir;
                Vec3f myUp;
                Vec3f myDir;
                Vec3f unused1;  // two vectors nothing uses: they set the frame
                Vec3f unused2;

                rail->getOrientation(&railDir, &railUp);
                player->getOrientation(&myDir, &myUp);
                railDir.z = 0.0f;
                myDir.z = 0.0f;
                if (vec3_isZero(&railDir)) {
                    railDir.x = 1.0f;
                }
                if (vec3_isZero(&myDir)) {
                    myDir.x = 1.0f;
                }
                vec3_normalize(&railDir, &railDir);
                vec3_normalize(&myDir, &myDir);
                top = absf(vec3_dot(&railDir, &myDir));
                if (top < 0.707f) {
                    top = 45.0f;
                    grip = 20.0f;
                    pulled = TRUE;
                } else {
                    top = 0.5f;
                    grip = 5.0f;
                }
            } else if (level != 0) {
                if (dir.z > 0.866f) {
                    top = 0.0f;
                } else if (dir.z > 0.5f) {
                    top = unk10 * ((0.866f - dir.z) * 2.7322404f);
                    top *= unk2C;
                } else if (Driving_turning(player)) {
                    top = minf(speed, unk2C * unk10);
                } else {
                    top = unk2C * unk10;
                }
            } else {
                top = unk2C * unk10;
            }
            if (pulled) {
                if (speed < top) {
                    speed = top;
                }
            } else {
                if (player->unk154 == 0) {
                    f32 full = top;

                    top = -(pitchIn * 1.1111112f) * full + full;
                    top *= 0.5f;
                    if (top < 0.0f) {
                        top = 0.0f;
                    }
                }
                if (speed < top) {
                    speed += t * ((top - speed) * (unk14 * grip));
                    if (speed > top) {
                        speed = top;
                    }
                } else if (pitchIn > 0.0f) {
                    speed += t * ((top - speed) * (unk14 * grip));
                }
            }
        } else {
            f32 old = speed;
            f32 brake = t * (unk18 * grip);

            top = 0.0f;
            if (speed > top) {
                speed -= brake;
            } else if (speed < top) {
                speed += brake;
            }
            if (speed * old < 0.0f) {
                speed = 0.0f;
            }
        }
    }

    // Turn and pitch; tricks count the turns in the air.
    if (Driving_turning(player)) {
        yaw *= 2.0f;
    }
    if (Driving_pitchHeld(player)) {
        pitch *= 2.0f;
    }
    yaw *= Driving_noTarget(player) ? 1.2f : unk28;
    vec3_rotate_axis_angle(&dir, &dir, &side, pitch);
    vec3_rotate_axis_angle(&up, &up, &side, pitch);
    if (Driving_posing(player) == 0) {
        Vec3f newDir;
        Vec3f newSide;

        vec3_rotate_axis_angle(&dir, &newDir, &vertical, yaw);
        vec3_rotate_axis_angle(&side, &newSide, &vertical, yaw);
        dir = newDir;
        side = newSide;
    }
    if (Driving_noTarget(player)) {
        if (Driving_posing(player) != 0) {
            player->tricks.addTurns(pitch, 0.0f);
        } else {
            player->tricks.addTurns(pitch, yaw);
        }
    }
    Vec3f centre;
    centre = pos;
    vec3_sum(&centre, &centre, &up);
    vec3_sum(&centre, &centre, &up);
    vec3_diff(&pos, &pos, &centre);
    vec3_rotate_axis_angle(&pos, &pos, &side, pitch);
    vec3_sum(&pos, &pos, &centre);

    // On the ground: the velocity is the heading at `speed` plus a sideways slide the ground's
    // grip damps (playing the ground's effect while it slides).
    if (Driving_onGround(player)) {
        f32 len;
        f32 damp;
        f32 thresh;

        vec3_project(&along, &vel, &dir);
        vec3_diff(&slide, &vel, &along);
        vec3_scaled(&along, &dir, speed);
        {
            Vec3f n;
            Vec3f unit;
            Vec3f part;

            n = probes2[0]->normal;
            vec3_normalize(&n, &unit);
            vec3_scaled(&part, &unit, vec3_dot(&slide, &unit));
            vec3_diff(&slide, &slide, &part);
        }
        len = vec3_length(&slide);
        damp = unk38;
        thresh = unk34;
        if (Driving_turning(player)) {
            thresh *= 0.125f;
            damp *= 0.75f;
        }
        if (len < thresh) {
            vec3_clear(&slide);
        } else {
            player->playEffect(surfaceName);
            if (thresh != 0.0f) {
                len -= damp * (len / thresh) * t;
            }
            if (len < 0.0f) {
                len = 0.0f;
            }
            vec3_normalize(&slide, &slide);
            vec3_scale(&slide, len);
        }
        vec3_sum(&vel, &slide, &along);
        speed = vec3_length(&vel);
    }
    // Pedalling in the air keeps some push along the flat heading.
    if (Driving_noTarget(player)) {
        if (Driving_pedalling(player)) {
            Vec2f flat;
            f32 len;

            flat.x = dir.x;
            flat.y = dir.y;
            len = sqrtf(flat.x * flat.x + flat.y * flat.y);
            if (len != 0.0f) {
                f32 push = (unk10 - speed) * unk14 * len * t * 0.25f;

                if (push < 0.0f) {
                    push = 0.0f;
                }
                vel.x += push * flat.x;
                vel.y += push * flat.y;
            }
        }
    }

    // Gravity and the move.
    Vec3f gravity;
    gravity.x = 0.0f;
    gravity.y = 0.0f;
    gravity.z = obj->getVar(OBB_VAR_GRAVITY);
    if (gCheatCodes->moon != 0) {
        gravity.z /= 3.0f;
    }
    vec3_scale(&gravity, t);
    vec3_sum(&vel, &vel, &gravity);
    vec3_scaled(&move, &vel, t);
    vec3_sum(&next, &pos, &move);
    if (followRoute) {
        Vec3f ahead;
        vec3_addScaled(&ahead, &next, &dir, 4.0f);
        Vec3f oldAhead;
        Vec3f oldNext;
        oldAhead = ahead;
        oldNext = next;
        ahead.z = 0.0f;
        next.z = 0.0f;
        CLAMP_TO_ROUTE(&ahead, 12.0f);
        CLAMP_TO_ROUTE(&next, 13.0f);
        ahead.z = oldAhead.z;
        next.z = oldNext.z;
        vec3_diff(&dir, &ahead, &next);
        vec3_normalize(&dir, &dir);
    }

    // Walls ahead and behind: a deadly surface (0x20; kind 0x33 also costs 25) resets the player; a steep
    // wall pushes the bike back out of it and takes the velocity's part into it away.
    VEC3_OFFSET(front, next, dir, 2.0f);
    VEC3_OFFSET(back, next, dir, -1.0f);
    Vec3f hit;
    GolTriangle tri;
    Vec3f normal;
    GroundSurface* surface;
    Vec3f from;
    Vec3f to;
    vec3_clear(&normal);
    from = oldPos;
    to = front;
    from.z += 0.5f;
    to.z += 0.5f;
    vec3_addScaled(&to, &to, &dir, 0.75f);
    surface = NULL;
    if (gWorldCollision->rayCast(&from, &to, &tri, &hit, &normal, (s32*)&surface)) {
        if (surface != NULL && surface->unk20 != 0) {
            if (surface->kind == 0x33) {
                sub->takeDamage(25);
            }
            unk3C = 1;
            reset();
            return;
        }
        if (normal.z < 0.707f) {
            Vec3f depth;

            vec3_diff(&depth, &hit, &to);
            if (vec3_dot(&normal, &depth) >= 0.0f) {
                Vec3f push;

                vec3_project(&push, &depth, &normal);
                vec3_scale(&push, 1.1f);
                vec3_sum(&front, &push, &front);
                vec3_sum(&back, &push, &back);
                vec3_sum(&to, &push, &to);
                vec3_diff(&dir, &front, &back);
                vec3_normalize(&dir, &dir);
                vec3_addScaled(&next, &front, &dir, -2.0f);
                {
                    Vec3f into;
                    vec3_project(&into, &vel, &normal);
                    vec3_diff(&vel, &vel, &into);
                }
            }
        }
    }
    VEC3_OFFSET(back, next, dir, -1.0f);
    Vec3f backHit;
    Vec3f backFrom;
    Vec3f backTo;
    vec3_clear(&normal);
    backFrom = pos;
    backTo = back;
    backFrom.z += 0.5f;
    backTo.z += 0.5f;
    vec3_addScaled(&backFrom, &backFrom, &oldDir, -0.75f);
    vec3_addScaled(&backTo, &backTo, &dir, -0.75f);
    surface = NULL;
    if (gWorldCollision->rayCast(&backFrom, &backTo, &tri, &backHit, &normal, (s32*)&surface)) {
        if (surface != NULL && surface->unk20 != 0) {
            if (surface->kind == 0x33) {
                sub->takeDamage(25);
            }
            unk3C = 1;
            reset();
            return;
        }
        if (normal.z < 0.3f) {
            Vec3f depth;

            vec3_diff(&depth, &backHit, &backTo);
            if (vec3_dot(&normal, &depth) >= 0.0f) {
                Vec3f push;

                vec3_project(&push, &depth, &normal);
                vec3_scale(&push, 1.1f);
                vec3_sum(&back, &push, &back);
                vec3_sum(&front, &push, &front);
                vec3_sum(&backTo, &push, &backTo);
                vec3_diff(&dir, &front, &back);
                vec3_normalize(&dir, &dir);
                vec3_addScaled(&next, &back, &dir, 1.0f);
                {
                    Vec3f into;
                    vec3_project(&into, &vel, &normal);
                    vec3_diff(&vel, &vel, &into);
                }
            }
        }
    }
    VEC3_OFFSET(front, next, dir, 2.0f);
    VEC3_OFFSET(back, next, dir, -1.0f);

    // The front wheel.
    s32 wasAirborne = Driving_noTarget(player);
    s32 wasDown = player->unk198 != 0 && player->unk19C != 0;
    Vec3f frontGround;
    s32 onFront;
    s32 found;
    if (Driving_PickGround(&front, &frontGround, probes[0], probes[3], &onFront)) {
        found = TRUE;
        unk6C = 0;
    } else {
        found = FALSE;
        unk6C++;
    }
    if (onFront) {
        probes2[0] = probes[0];
    } else {
        probes2[0] = probes[3];
    }
    if (frontGround.z > front.z) {
        front = frontGround;
        if (found) {
            if (Driving_isSafe(probes2[0])) {
                Vec2f moved;

                moved.x = pos.x - unk7C.x;
                moved.y = pos.y - unk7C.y;
                if (unk94 != 0) {
                    Vec2f past;

                    past.x = pos.x - unk88.x;
                    past.y = pos.y - unk88.y;
                    if (past.x * past.x + past.y * past.y > 100.0f) {
                        unk7C = unk88;
                        unk94 = 0;
                    }
                } else if (moved.x * moved.x + moved.y * moved.y > 100.0f) {
                    unk94 = 1;
                    unk88 = pos;
                }
            }
        }
        if (probes2[0]->surface != NULL && probes2[0]->surface->unk20 != 0) {
            if (probes2[0]->surface->kind == 0x33) {
                sub->takeDamage(25);
            }
            unk3C = 1;
            reset();
            return;
        }
        if (player->unk1A0 == 0) {
            Vec3f n;
            f32 c;

            n = probes2[0]->normal;
            if (vec3_isZero(&n)) {
                n.z = 1.0f;
            }
            c = vec3_dot(&dir, &n);
            if (c > 0.996f && n.z > 0.707f && gGameSettings->difficulty != 0) {
                // Head on: stops level against the wall, respawns if the timer allows, and crashes into it.
                dir.z = 0.0f;
                vec3_normalize(&dir, &dir);
                n = probes2[0]->normal;
                if (vec3_isZero(&up)) {
                    up.z = 1.0f;
                }
                vec3_clear(&vel);
                vec3_cross(&dir, &up, &side);
                player->unk234 = NULL;
                speed = 0.0f;
                obj->setMotion(&vel, speed);
                obj->turnTo(&dir, &up);
                obj->moveTo(&pos, 1);
                respawn();
                player->crash(obj);
                player->setTargetPoint(&probes2[0]->ground);
                player->handleEvent(OBB_EV_Slam);
                player->unk1B8 = 0;
                return;
            } else if (vel.z < -18.0f && c < -0.5f) {
                player->handleEvent(OBB_EV_LandFront);
            }
        }
        player->unk198 = 1;
        player->func_80107810();
        vec3_diff(&dir, &front, &next);
        vec3_normalize(&dir, &dir);
    } else {
        player->unk198 = 0;
    }

    // The back wheel: its ground sets the surface's factors.
    Vec3f backGround;
    s32 onBack;
    Driving_PickGround(&back, &backGround, probes[1], probes[4], &onBack);
    if (backGround.z > back.z) {
        back = backGround;
        if (onBack) {
            probes2[1] = probes[1];
        } else {
            probes2[1] = probes[4];
        }
        if (probes2[1]->surface != NULL) {
            if (player->isOnRamp()) {
                unk2C = 1.0f;
                unk30 = 1.0f;
            } else {
                unk2C = SURFACE_F32(probes2[1]->surface, 0x4);
                unk30 = SURFACE_F32(probes2[1]->surface, 0xC);
            }
            unk28 = SURFACE_F32(probes2[1]->surface, 0x8);
            unk34 = SURFACE_F32(probes2[1]->surface, 0x24);
            unk38 = SURFACE_F32(probes2[1]->surface, 0x28);
            Name8_ToBaseName(surfaceName, (u8*)probes2[1]->surface + 0x18);
            unk3C |= probes2[1]->surface->unk20;
            if (unk3C != 0) {
                if (probes2[1]->surface->kind == 0x33) {
                    sub->takeDamage(25);
                }
                reset();
                return;
            }
        } else {
            surfaceName[0] = '\0';
            unk3C = 0;
            unk2C = 1.0f;
            unk30 = 1.0f;
            unk28 = 1.0f;
            unk34 = 12.0f;
            unk38 = 60.0f;
        }
        if (player->unk1A4 == 0) {
            Vec3f n;
            f32 c;

            n = probes2[1]->normal;
            if (vec3_isZero(&n)) {
                n.z = 1.0f;
            }
            c = vec3_dot(&dir, &n);
            if (c > 0.996f && n.z > 0.707f && gGameSettings->difficulty != 0) {
                dir.z = 0.0f;
                vec3_normalize(&dir, &dir);
                up = probes2[1]->normal;
                vec3_clear(&vel);
                vec3_cross(&dir, &up, &side);
                player->unk234 = NULL;
                speed = 0.0f;
                obj->setMotion(&vel, speed);
                obj->turnTo(&dir, &up);
                obj->moveTo(&pos, 1);
                respawn();
                player->crash(obj);
                player->setTargetPoint(&probes2[1]->ground);
                player->handleEvent(OBB_EV_Slam);
                player->unk1B8 = 0;
                return;
            } else if (vel.z < -18.0f && c > 0.5f) {
                player->handleEvent(OBB_EV_LandBack);
            }
        }
        player->unk19C = 1;
        player->func_80107810();
    } else {
        player->unk19C = 0;
    }

    // Settle between the wheels; upside down under the ground is a crash.
    vec3_diff(&dir, &front, &back);
    vec3_normalize(&dir, &dir);
    next = back;
    vec3_sum(&next, &next, &back);
    vec3_sum(&next, &next, &front);
    vec3_scale(&next, 0.33333334f);
    VEC3_OFFSET(head, next, up, 3.0f);
    Vec3f headGround;
    s32 onHead;
    Driving_PickGround(&head, &headGround, probes[5], probes[5], &onHead);
    if (headGround.z > head.z && up.z < 0.0f) {
        if (probes[5]->surface != NULL) {
            unk3C = probes[5]->surface->unk20;
            if (unk3C != 0) {
                if (probes[5]->surface->kind == 0x33) {
                    sub->takeDamage(25);
                }
                reset();
                return;
            }
        }
        if (!respawn()) {
            Vec3f at;
            s32 crashes;

            dir.z = 0.0f;
            vec3_normalize(&dir, &dir);
            up = probes[5]->normal;
            vec3_clear(&vel);
            vec3_cross(&dir, &up, &side);
            at = probes[5]->ground;
            at.z += 1.0f;
            player->unk234 = NULL;
            speed = 0.0f;
            obj->setMotion(&vel, speed);
            obj->turnTo(&dir, &up);
            obj->moveTo(&at, 1);
            player->setTargetPoint(&probes[5]->ground);
            crashes = !player->isFast() && !player->isPassThrough();
            if (!crashes) {
                return;
            }
        }
        player->crash(obj);
        player->handleEvent(OBB_EV_Slam);
        player->unk1B8 = 0;
        return;
    }
    if (timer < 0x294) {
        timer += dt;
    }
    pos = next;
    // On easy routes the heading stays within the route's direction.
    if (Driving_posing(player) == 0) {
        if (followRoute) {
            if (!Driving_noTarget(player)) {
                Vec3f route;
                Vec3f heading;
                Vec3f part;
                Vec3f rest;
                f32 c;

                heading = dir;
                route = player->unk500;
                vec3_normalize(&heading, &heading);
                vec3_normalize(&route, &route);
                c = vec3_dot(&heading, &route);
                if (c < 0.0f) {
                    c = -c;
                }
                vec3_scaled(&part, &route, c);
                vec3_diff(&rest, &dir, &part);
                if (vec3_length(&rest) > c) {
                    vec3_normalize(&rest, &rest);
                    vec3_scale(&rest, c);
                }
                vec3_sum(&dir, &part, &rest);
            }
        }
    }
    // Over the ground's top speed both wheels drag on its grip.
    if (Driving_hasTargets(player)) {
        speed = vec3_length(&vel);
        if (speed > unk2C * unk10 && !player->isOnRamp()) {
            if (Driving_coasting(player)) {
                vec3_scale(&vel, drag);
            }
            vec3_scale(&vel, 1.0f - (1.0f - unk30) * (1.0f - t));
        }
    }
    // Landing (hard 0x87, soft 0x88) and taking off (0x86).
    if (Driving_landed(player, wasDown)) {
        Vec3f n;
        f32 v;

        n = probes2[0]->normal;
        if (vec3_isZero(&n)) {
            n.z = 1.0f;
        }
        v = vec3_dot(&vel, &n);
        if (v < -20.0f) {
            player->handleEvent(OBB_EV_LandHard);
        } else if (v < -6.0f) {
            player->handleEvent(OBB_EV_LandSoft);
        }
    } else if (!wasAirborne && Driving_noTarget(player)) {
        player->handleEvent(OBB_EV_Launched);
    }
    // A landing (or a pending award) scores the jump's trick.
    if (Driving_scores(player, wasDown)) {
        s32 points;

        player->unk1CC = 0;
        points = player->tricks.award();
        if (points != 0) {
            char name[8];
            ParticleEffect* fx;

            player->playSound(S_STUNT);
            if (points > 100) {
                player->handleEvent(0x4D);
            } else {
                player->handleEvent(0x4C);
            }
            Name8_Copy(name, "FXfont");
            fx = (ParticleEffect*)player->findEffect(name);
            if (fx != NULL) {
                fx->emitText(player->tricks.name, (s32)player);
            }
            Name8_Copy(name, "FXbundle");
            fx = (ParticleEffect*)player->findEffect(name);
            if (fx != NULL) {
                if (points >= 500) {
                    if (points >= 1000) {
                        fx->emit((s32)player, NULL, -1);
                    }
                    fx->emit((s32)player, NULL, -1);
                }
                fx->emit((s32)player, NULL, -1);
            }
            gLevelTable->unk68 += points;
            gLevelTable->unk84 += points;
        }
        TrickCounter_startJump(&player->tricks);
    }
    // Lean into the turn.
    {
        Vec3f leaned;
        f32 target = steer * -0.45f;

        if (Driving_turning(player)) {
            f32 k = t * 3.0f;

            target = 0.0f;
            lean = target * k + lean * (1.0f - k);
        } else {
            f32 k = t * 6.0f;

            lean = target * k + lean * (1.0f - k);
        }
        player->unk22C = lean;
        vec3_rotate_axis_angle(&up, &leaned, &dir, lean);
        if (vec3_isZero(&dir)) {
            dir.x = 1.0f;
        }
        if (vec3_isZero(&leaned)) {
            leaned.z = 1.0f;
        }
        player->unk234 = NULL;
        obj->setMotion(&vel, speed);
        obj->turnTo(&dir, &leaned);
        obj->moveTo(&pos, 1);
    }
}

// Finds the ground under `pos` in the world (probeB) and, when the player has a second ground
// (Player::unk234), in that too (probeA); `*onA` is set when the second is found and higher.
// The chosen ground goes to `out` and probeA's ground; the result is the world probe's (TRUE
// when the second ground is chosen).
s32 Driving_PickGround(Vec3f* pos, Vec3f* out, GroundProbe* probeA, GroundProbe* probeB, s32* onA) {
    Vec3f a;
    Vec3f b;
    s32 found;
    s32 r;
    Player* player;

    *onA = 0;
    a = *pos;
    b = *pos;
    probeB->pos = *pos;
    found = gWorldCollision->followGround(probeB);
    b = probeB->ground;
    player = gPlayer;
    if (player->unk234 != NULL) {
        CollideObject* world;
        s32 foundA;

        probeA->pos = *pos;
        world = gWorldCollision->world;
        gWorldCollision->setWorld(player->unk234);
        probeA->onGround = 0;
        foundA = gWorldCollision->followGround(probeA);
        gWorldCollision->setWorld(world);
        a = probeA->ground;
        if (foundA != 0) {
            if (a.z > b.z) {
                *onA = 1;
            }
        } else {
            *onA = 0;
        }
    }
    if (*onA == 0) {
        *out = b;
        r = found;
    } else {
        *out = a;
        r = 1;
    }
    probeA->ground = *out;
    return r;
}

// Sets the kind and object; the start (and 0x7C) is where the object is.
void DrivingMotion::init(s32 kind, ScriptedObject* obj) {
    MotionState::init(kind, obj);
    unk6C = 0;
    start = this->obj->pos;
    unk7C = this->obj->pos;
    unk94 = 0;
}
