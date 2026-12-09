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
#ifdef NON_MATCHING
void DrivingMotion::reset() {  // differs: a zero kept in a saved float across the calls (the ROM reuses the reloaded z and stores $zero)
    Vec3f pos;
    Vec3f vel;
    Vec3f dir;
    Vec3f up;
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
    up.z = 1.0f;
    if (vec3_isZero(&dir)) {
        dir.x = 1.0f;
    }
    ((Player*)obj)->unk234 = NULL;
    obj->setMotion(&vel, 0.0f);
    obj->turnTo(&dir, &up);
    obj->moveTo(&pos, 1);
    ((Player*)obj)->unk230 = 0.0f;
    ((Player*)obj)->stun(5000);
    gChaseCamera->setBlendRate(3.0f);
}
#else
INCLUDE_ASM("src/seg2/driving_motion", reset__13DrivingMotion);
#endif

// Words of GroundSurface (world_collision's) that its header does not have yet (reported).
#define SURFACE_F32(s, off) (*(f32*)((u8*)(s) + (off)))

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

// out = n * dot(v, n), the part of `v` along the unit vector `n`.
static inline void vec3_project(Vec3f* out, Vec3f* v, Vec3f* n) {
    f32 d = vec3_dot(v, n);

    out->x = n->x * d;
    out->y = n->y * d;
    out->z = n->z * d;
}

static inline void vec3_addScaled(Vec3f* v, Vec3f* d, f32 s) {
    v->x += d->x * s;
    v->y += d->y * s;
    v->z += d->z * s;
}

static inline void vec3_diff(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline s32 Driving_noTarget(Player* p) {
    return p->unk1A4 == 0 && p->unk1A0 == 0;
}

static inline s32 Driving_throwing(Player* p) {
    return p->unk184 | p->unk188 | p->unk18C | p->unk190;
}

static inline s32 Driving_turning(Player* p) {
    return p->unk164 != 0 || p->unk168 != 0;
}

// Keeps `p` (flat) within `max` units of the route line: the player's route point (0x50C) along
// the route's direction (0x500).
static inline void Driving_clampToRoute(Player* pl, Vec3f* p, f32 max) {
    Vec3f dir = pl->unk500;
    Vec3f point = pl->unk50C;
    Vec3f d;
    Vec3f along;
    Vec3f off;

    point.z = 0.0f;
    dir.z = 0.0f;
    vec3_diff(&d, p, &point);
    vec3_project(&along, &d, &dir);
    vec3_diff(&off, &d, &along);
    sDrivingClampedLen = vec3_length(&off);
    if (sDrivingClampedLen > max) {
        sDrivingClampedLen = max;
        vec3_normalize(&off, &off);
        p->x = point.x + along.x + off.x * sDrivingClampedLen;
        p->y = point.y + along.y + off.y * sDrivingClampedLen;
        p->z = point.z + along.z + off.z * sDrivingClampedLen;
    }
}

// A wall ray from `from` to `to`: a deadly surface (0x20; kind 0x33 also costs 25) resets the
// player (TRUE); a wall steeper than `steep` pushes the points back out of it (front, back, `to`
// by 1.1 times the depth) and takes the velocity's part into it away.
static inline s32 Driving_wallRay(DrivingMotion* m, GameSubContext* sub, Vec3f* from, Vec3f* to, f32 steep,
                                  Vec3f* front, Vec3f* back, Vec3f* dir, Vec3f* vel, s32 fromFront, Vec3f* next) {
    GolTriangle tri;
    Vec3f hit;
    Vec3f normal;
    Vec3f pen;
    Vec3f n;
    Vec3f push;
    GroundSurface* surface = NULL;

    normal.z = 0.0f;
    normal.y = 0.0f;
    normal.x = 0.0f;
    if (!gWorldCollision->rayCast(from, to, &tri, &hit, &normal, (s32*)&surface)) {
        return FALSE;
    }
    if (surface != NULL && surface->unk20 != 0) {
        if (surface->kind == 0x33) {
            sub->takeDamage(25);
        }
        m->unk3C = 1;
        m->reset();
        return TRUE;
    }
    if (normal.z < steep) {
        vec3_diff(&pen, &hit, to);
        if (vec3_dot(&normal, &pen) >= 0.0f) {
            vec3_normalize(&normal, &n);
            vec3_project(&push, &pen, &n);
            push.x *= 1.1f;
            push.y *= 1.1f;
            push.z *= 1.1f;
            vec3_addScaled(front, &push, 1.0f);
            vec3_addScaled(back, &push, 1.0f);
            vec3_addScaled(to, &push, 1.0f);
            vec3_diff(dir, front, back);
            vec3_normalize(dir, dir);
            if (fromFront) {
                *next = *front;
                vec3_addScaled(next, dir, -2.0f);
            } else {
                *next = *back;
                vec3_addScaled(next, dir, 1.0f);
            }
            vec3_normalize(&normal, &n);
            vec3_project(&push, vel, &n);
            vel->x -= push.x;
            vel->y -= push.y;
            vel->z -= push.z;
        }
    }
    return FALSE;
}

// Hitting a wall head on (the wheel's ground faces along the heading): stops level against it,
// respawns if the timer allows, and crashes into it.
static inline void Driving_hitWall(DrivingMotion* m, Player* player, Vec3f* dir, Vec3f* up, Vec3f* side,
                                   Vec3f* pos, Vec3f* vel, GroundProbe* probe) {
    dir->z = 0.0f;
    vec3_normalize(dir, dir);
    vel->z = 0.0f;
    vel->y = 0.0f;
    vel->x = 0.0f;
    vec3_cross(dir, up, side);
    player->unk234 = NULL;
    m->obj->setMotion(vel, 0.0f);
    m->obj->turnTo(dir, up);
    m->obj->moveTo(pos, 1);
    m->respawn();
    player->crash(m->obj);
    player->setTargetPoint(&probe->ground);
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
#ifdef NON_MATCHING
void DrivingMotion::update(s32 dt) {  // differs: draft (0x3270 bytes): written from the asm section by section, unverified
    Player* player = (Player*)obj;
    GameSubContext* sub;
    Vec3f pos;
    Vec3f vel;
    Vec3f dir;
    Vec3f up;
    Vec3f side;
    Vec3f vertical;
    Vec3f pos0;
    Vec3f dir0;
    Vec3f next;
    Vec3f front;
    Vec3f back;
    Vec3f a;
    Vec3f b;
    Vec3f n;
    f32 speed;
    f32 steer;
    f32 pitchIn;
    f32 fdt;
    f32 t;
    f32 yaw;
    f32 pitch;
    s32 level;
    s32 followRoute;
    s32 wasAirborne;
    s32 wasDown;
    s32 frontFound;
    s32 onA;
    s32 onB;
    s32 onC;

    if (player->state == 0x33) {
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
    steer = player->unk1D0 * unk44;
    fdt = dt;
    pitchIn = player->unk1D4 * unk44;
    t = fdt * 0.001f;
    obj->getOrientation(&dir, &up);
    pos = obj->pos;
    obj->getMotion(&vel, &speed);
    pos0 = pos;
    yaw = unkC * t * steer;
    if (gRoundClock->unk38 != 0) {
        GroundSurface* s;

        if (unk6C != 0) {
            reset();
            return;
        }
        s = probes2[0]->surface;
        if (s != NULL && (u32)(s->kind - 0x2D) < 2) {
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
    back = pos;
    vec3_addScaled(&back, &dir, -1.0f);
    front = pos;
    vec3_addScaled(&front, &dir, 2.0f);
    dir0 = dir;
    pitch = 0.0f;
    if (!(Driving_noTarget(player) && Driving_throwing(player) == 0)) {
        player->unk230 = 0.0f;
    } else {
        f32 target = 0.0f;
        f32 rate;

        if ((pitchIn < 0.0f ? -pitchIn : pitchIn) > 0.1f) {
            target = -(pitchIn * 0.0078125f);
        } else {
            b = vertical;
            vec3_cross(&side, &dir, &up);
            vec3_normalize(&side, &side);
            vec3_rotate_axis_angle(&b, &b, &side, -0.5235983f);
            vec3_cross(&a, &b, &up);
            vec3_rotate_axis_angle(&up, &up, &side, vec3_dot(&side, &a) * 0.5f);
            vec3_cross(&side, &dir, &up);
            vec3_normalize(&side, &side);
            vec3_cross(&dir, &up, &side);
            vec3_normalize(&dir, &dir);
        }
        rate = player->unk230;
        if (rate < target) {
            rate += t * 0.0078125f;
            if (target < rate) {
                rate = target;
            }
        } else if (target < rate) {
            rate -= t * 0.0078125f;
            if (rate < target) {
                rate = target;
            }
        }
        player->unk230 = rate;
        pitch = rate * fdt;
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
    vec3_normalize(&dir, &a);
    vec3_project(&b, &vel, &a);
    if (vec3_dot(&b, &dir) > 0.0f) {
        speed = vec3_length(&b);
    } else {
        speed = -vec3_length(&b);
    }
    if (!Driving_noTarget(player)) {
        f32 grip = probes2[1]->normal.z;
        s32 hard = FALSE;

        if (grip < 0.0f) {
            grip = 0.0f;
        }
        if (player->unk158 == 0) {
            CollideObject* rail = player->unk234;
            f32 top;

            if (rail != NULL && rail->desc->unk70 == 0x32) {
                Vec3f railDir;
                Vec3f railUp;
                Vec3f myDir;
                Vec3f myUp;
                f32 c;

                rail->getOrientation(&railDir, &railUp);
                player->getOrientation(&myDir, &myUp);
                railDir.z = 0.0f;
                myDir.z = 0.0f;
                if (railDir.x == 0.0f && railDir.y == 0.0f) {
                    railDir.x = 1.0f;
                }
                if (myDir.x == 0.0f && myDir.y == 0.0f && myDir.z == 0.0f) {
                    myDir.x = 1.0f;
                }
                vec3_normalize(&railDir, &railDir);
                vec3_normalize(&myDir, &myDir);
                c = vec3_dot(&railDir, &myDir);
                if (c < 0.0f) {
                    c = -c;
                }
                if (c < 0.707f) {
                    top = 45.0f;
                    grip = 20.0f;
                    hard = TRUE;
                } else {
                    top = 0.5f;
                    grip = 5.0f;
                }
            } else if (level != 0) {
                if (dir.z > 0.866f) {
                    top = 0.0f;
                } else if (dir.z > 0.5f) {
                    top = unk10 * ((0.866f - dir.z) * 2.7322404f) * unk2C;
                } else if (Driving_turning(player)) {
                    top = unk2C * unk10;
                    if (speed < top) {
                        top = speed;
                    }
                } else {
                    top = unk2C * unk10;
                }
            } else {
                top = unk2C * unk10;
            }
            if (hard) {
                if (speed < top) {
                    speed = top;
                }
            } else {
                if (player->unk154 == 0) {
                    top = (-(pitchIn * 1.1111112f) * top + top) * 0.5f;
                    if (top < 0.0f) {
                        top = 0.0f;
                    }
                }
                if (speed < top) {
                    speed += t * ((top - speed) * (unk14 * grip));
                    if (top < speed) {
                        speed = top;
                    }
                } else if (pitchIn > 0.0f) {
                    speed += t * ((top - speed) * (unk14 * grip));
                }
            }
        } else {
            f32 brake = t * (unk18 * grip);

            if (speed > 0.0f) {
                speed -= brake;
            } else if (speed < 0.0f) {
                speed += brake;
            }
            if (speed * speed < 0.0f) {
                speed = 0.0f;
            }
        }
    }

    // Turn and pitch; tricks count the turns in the air.
    if (Driving_turning(player)) {
        yaw *= 2.0f;
    }
    if ((player->unk16C != 0 || player->unk170 != 0) && Driving_noTarget(player)) {
        pitch *= 2.0f;
    }
    yaw *= Driving_noTarget(player) ? 1.2f : unk28;
    vec3_rotate_axis_angle(&dir, &dir, &side, pitch);
    vec3_rotate_axis_angle(&up, &up, &side, pitch);
    if (Driving_throwing(player) == 0) {
        vec3_rotate_axis_angle(&dir, &a, &vertical, yaw);
        vec3_rotate_axis_angle(&side, &b, &vertical, yaw);
        dir = a;
        side = b;
    }
    if (Driving_noTarget(player)) {
        player->tricks.addTurns(pitch, Driving_throwing(player) != 0 ? 0.0f : yaw);
    }
    a = pos;
    vec3_addScaled(&a, &up, 1.0f);
    vec3_addScaled(&a, &up, 1.0f);
    vec3_addScaled(&pos, &a, -1.0f);
    vec3_rotate_axis_angle(&pos, &pos, &side, pitch);
    vec3_addScaled(&pos, &a, 1.0f);

    // On the ground: the velocity is the heading at `speed` plus a sideways slide the ground's
    // grip damps (playing the ground's effect while it slides).
    if (player->unk19C != 0 && player->unk198 != 0) {
        Vec3f along;
        Vec3f slide;
        f32 len;
        f32 damp;
        f32 thresh;

        vec3_normalize(&dir, &a);
        vec3_project(&along, &vel, &a);
        slide.x = vel.x - along.x;
        slide.y = vel.y - along.y;
        slide.z = vel.z - along.z;
        along.x = dir.x * speed;
        along.y = dir.y * speed;
        along.z = dir.z * speed;
        b = probes2[0]->normal;
        vec3_normalize(&b, &n);
        vec3_project(&a, &slide, &n);
        vec3_addScaled(&slide, &a, -1.0f);
        len = vec3_length(&slide);
        damp = unk38;
        thresh = unk34;
        if (Driving_turning(player)) {
            thresh *= 0.125f;
            damp *= 0.75f;
        }
        if (len < thresh) {
            slide.z = 0.0f;
            slide.y = 0.0f;
            slide.x = 0.0f;
        } else {
            player->playEffect(surfaceName);
            if (thresh != 0.0f) {
                len -= damp * (len / thresh) * t;
            }
            if (len < 0.0f) {
                len = 0.0f;
            }
            vec3_normalize(&slide, &slide);
            slide.x *= len;
            slide.y *= len;
            slide.z *= len;
        }
        vel.x = slide.x + along.x;
        vel.y = slide.y + along.y;
        vel.z = slide.z + along.z;
        speed = vec3_length(&vel);
    }
    // Pedalling in the air keeps some push along the flat heading.
    if (Driving_noTarget(player) && player->unk154 != 0 && player->unk158 == 0) {
        f32 flat = sqrtf(dir.x * dir.x + dir.y * dir.y);

        if (flat != 0.0f) {
            f32 push = (unk10 - speed) * unk14 * flat * t * 0.25f;

            if (push < 0.0f) {
                push = 0.0f;
            }
            vel.x += push * dir.x;
            vel.y += push * dir.y;
        }
    }

    // Gravity and the move.
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = obj->getVar(OBB_VAR_GRAVITY);
    if (gCheatCodes->moon != 0) {
        a.z = a.z / 3.0f;
    }
    vec3_addScaled(&vel, &a, t);
    next = pos;
    vec3_addScaled(&next, &vel, t);
    if (followRoute) {
        Vec3f ahead = next;
        f32 aheadZ;
        f32 nextZ;

        vec3_addScaled(&ahead, &dir, 4.0f);
        aheadZ = ahead.z;
        nextZ = next.z;
        ahead.z = 0.0f;
        next.z = 0.0f;
        Driving_clampToRoute(player, &ahead, 12.0f);
        Driving_clampToRoute(player, &next, 13.0f);
        next.z = nextZ;
        ahead.z = aheadZ;
        vec3_diff(&dir, &ahead, &next);
        vec3_normalize(&dir, &dir);
    }

    // Walls ahead and behind.
    back = next;
    vec3_addScaled(&back, &dir, -1.0f);
    front = next;
    vec3_addScaled(&front, &dir, 2.0f);
    a = pos0;
    b = front;
    a.z += 0.5f;
    b.z += 0.5f;
    vec3_addScaled(&b, &dir, 0.75f);
    if (Driving_wallRay(this, sub, &a, &b, 0.707f, &front, &back, &dir, &vel, TRUE, &next)) {
        return;
    }
    back = next;
    vec3_addScaled(&back, &dir, -1.0f);
    a = pos;
    b = back;
    vec3_addScaled(&a, &dir0, -0.75f);
    a.z += 0.5f;
    b.z += 0.5f;
    vec3_addScaled(&b, &dir, -0.75f);
    if (Driving_wallRay(this, sub, &a, &b, 0.3f, &front, &back, &dir, &vel, FALSE, &next)) {
        return;
    }
    back = next;
    vec3_addScaled(&back, &dir, -1.0f);
    front = next;
    vec3_addScaled(&front, &dir, 2.0f);

    // The front wheel.
    wasAirborne = Driving_noTarget(player);
    wasDown = player->unk198 != 0 && player->unk19C != 0;
    frontFound = TRUE;
    if (Driving_PickGround(&front, &a, probes[0], probes[3], &onA)) {
        unk6C = 0;
    } else {
        frontFound = FALSE;
        unk6C++;
    }
    probes2[0] = onA ? probes[0] : probes[3];
    if (front.z < a.z) {
        GroundSurface* s;

        front = a;
        if (frontFound) {
            s = probes2[0]->surface;
            if (s == NULL || (s->kind != 0x2D && s->kind != 0x33 && s->kind != 0x2E)) {
                f32 dx = pos.x - unk7C.x;
                f32 dy = pos.y - unk7C.y;

                if (unk94 != 0) {
                    f32 ex = pos.x - unk88.x;
                    f32 ey = pos.y - unk88.y;

                    if (ex * ex + ey * ey > 100.0f) {
                        unk7C = unk88;
                        unk94 = 0;
                    }
                } else if (dx * dx + dy * dy > 100.0f) {
                    unk94 = 1;
                    unk88 = pos;
                }
            }
        }
        s = probes2[0]->surface;
        if (s != NULL && s->unk20 != 0) {
            if (s->kind == 0x33) {
                sub->takeDamage(25);
            }
            unk3C = 1;
            reset();
            return;
        }
        if (player->unk1A0 == 0) {
            f32 c;

            n = probes2[0]->normal;
            if (n.x == 0.0f && n.y == 0.0f && n.z == 0.0f) {
                n.z = 1.0f;
            }
            c = vec3_dot(&dir, &n);
            if (c > 0.996f && n.z > 0.707f && gGameSettings->difficulty != 0) {
                if (up.x == 0.0f && up.y == 0.0f && up.z == 0.0f) {
                    up.z = 1.0f;
                }
                Driving_hitWall(this, player, &dir, &up, &side, &pos, &vel, probes2[0]);
                player->handleEvent(OBB_EV_Slam);
                player->unk1B8 = 0;
                return;
            }
            if (vel.z < -18.0f && c < -0.5f) {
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
    Driving_PickGround(&back, &b, probes[1], probes[4], &onB);
    if (back.z < b.z) {
        GroundSurface* s;

        back = b;
        probes2[1] = onB ? probes[1] : probes[4];
        s = probes2[1]->surface;
        if (s == NULL) {
            surfaceName[0] = '\0';
            unk3C = 0;
            unk2C = 1.0f;
            unk30 = 1.0f;
            unk28 = 1.0f;
            unk34 = 12.0f;
            unk38 = 60.0f;
        } else {
            if (player->isOnRamp()) {
                unk2C = 1.0f;
                unk30 = 1.0f;
            } else {
                unk2C = SURFACE_F32(s, 0x4);
                unk30 = SURFACE_F32(s, 0xC);
            }
            unk28 = SURFACE_F32(s, 0x8);
            unk34 = SURFACE_F32(s, 0x24);
            unk38 = SURFACE_F32(s, 0x28);
            Name8_ToBaseName(surfaceName, (u8*)s + 0x18);
            unk3C |= s->unk20;
            if (unk3C != 0) {
                if (probes2[1]->surface->kind == 0x33) {
                    sub->takeDamage(25);
                }
                reset();
                return;
            }
        }
        if (player->unk1A4 == 0) {
            f32 c;

            n = probes2[1]->normal;
            if (n.x == 0.0f && n.y == 0.0f && n.z == 0.0f) {
                n.z = 1.0f;
            }
            c = vec3_dot(&dir, &n);
            if (c > 0.996f && n.z > 0.707f && gGameSettings->difficulty != 0) {
                up = probes2[1]->normal;
                Driving_hitWall(this, player, &dir, &up, &side, &pos, &vel, probes2[1]);
                player->handleEvent(OBB_EV_Slam);
                player->unk1B8 = 0;
                return;
            }
            if (vel.z < -18.0f && c > 0.5f) {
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
    vec3_addScaled(&next, &back, 1.0f);
    vec3_addScaled(&next, &front, 1.0f);
    next.x *= 0.33333334f;
    next.y *= 0.33333334f;
    next.z *= 0.33333334f;
    a = next;
    vec3_addScaled(&a, &up, 3.0f);
    Driving_PickGround(&a, &b, probes[5], probes[5], &onC);
    if (a.z < b.z && up.z < 0.0f) {
        GroundSurface* s = probes[5]->surface;

        if (s != NULL) {
            unk3C = s->unk20;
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

            dir.z = 0.0f;
            vec3_normalize(&dir, &dir);
            up = probes[5]->normal;
            vel.z = 0.0f;
            vel.y = 0.0f;
            vel.x = 0.0f;
            vec3_cross(&dir, &up, &side);
            at = probes[5]->ground;
            at.z += 1.0f;
            player->unk234 = NULL;
            speed = 0.0f;
            obj->setMotion(&vel, speed);
            obj->turnTo(&dir, &up);
            obj->moveTo(&at, 1);
            player->setTargetPoint(&probes[5]->ground);
            if (player->isFast() || player->isPassThrough()) {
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
    if (Driving_throwing(player) == 0 && followRoute && !Driving_noTarget(player)) {
        Vec3f route;
        Vec3f h;
        Vec3f rest;
        f32 c;

        h = dir;
        route = player->unk500;
        vec3_normalize(&h, &h);
        vec3_normalize(&route, &route);
        c = vec3_dot(&h, &route);
        if (c < 0.0f) {
            c = -c;
        }
        a.x = route.x * c;
        a.y = route.y * c;
        a.z = route.z * c;
        vec3_diff(&rest, &dir, &a);
        if (c < vec3_length(&rest)) {
            vec3_normalize(&rest, &rest);
            rest.x *= c;
            rest.y *= c;
            rest.z *= c;
        }
        dir.x = a.x + rest.x;
        dir.y = a.y + rest.y;
        dir.z = a.z + rest.z;
    }
    // Over the ground's top speed both wheels drag on its grip.
    if (player->unk1A0 != 0 && player->unk1A4 != 0) {
        speed = vec3_length(&vel);
        if (unk2C * unk10 < speed && !player->isOnRamp()) {
            f32 f;

            if (player->unk154 == 0 && player->unk178 == 0) {
                vel.x *= 0.99f;
                vel.y *= 0.99f;
                vel.z *= 0.99f;
            }
            f = 1.0f - (1.0f - unk30) * (1.0f - t);
            vel.x *= f;
            vel.y *= f;
            vel.z *= f;
        }
    }
    // Landing (hard 0x87, soft 0x88) and taking off (0x86).
    if (!wasDown && player->unk198 != 0 && player->unk19C != 0) {
        f32 v;

        n = probes2[0]->normal;
        if (n.x == 0.0f && n.y == 0.0f && n.z == 0.0f) {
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
    if ((!wasDown && player->unk198 != 0 && player->unk19C != 0) || player->unk1CC != 0) {
        s32 points;

        player->unk1CC = 0;
        points = player->tricks.award();
        if (points != 0) {
            char name[8];
            ParticleEffect* fx;

            player->playSound(S_STUNT);
            player->handleEvent(points >= 101 ? 0x4D : 0x4C);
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
        f32 target = steer * -0.45f;
        f32 k;

        if (Driving_turning(player)) {
            k = t * 3.0f;
            target = 0.0f;
        } else {
            k = t * 6.0f;
        }
        lean = target * k + lean * (1.0f - k);
        player->unk22C = lean;
        vec3_rotate_axis_angle(&up, &b, &dir, lean);
        if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
            dir.x = 1.0f;
        }
        if (b.x == 0.0f && b.y == 0.0f && b.z == 0.0f) {
            b.z = 1.0f;
        }
        player->unk234 = NULL;
        obj->setMotion(&vel, speed);
        obj->turnTo(&dir, &b);
        obj->moveTo(&pos, 1);
    }
}
#else
INCLUDE_ASM("src/seg2/driving_motion", update__13DrivingMotionl);
#endif

// Sets the kind and object; the start (and 0x7C) is where the object is.
void DrivingMotion::init(s32 kind, ScriptedObject* obj) {
    MotionState::init(kind, obj);
    unk6C = 0;
    start = this->obj->pos;
    unk7C = this->obj->pos;
    unk94 = 0;
}

// Finds the ground under `pos` in the world (probeB) and, when the player has a second ground
// (Player::unk234), in that too (probeA); `*onA` is set when the second is found and higher.
// The chosen ground goes to `out` and probeA's ground; the result is the world probe's (TRUE
// when the second ground is chosen).
#ifdef NON_MATCHING
s32 Driving_PickGround(Vec3f* pos, Vec3f* out, GroundProbe* probeA, GroundProbe* probeB, s32* onA) {  // differs: gPlayer and gWorldCollision loads swap registers; 4 instructions longer
    Vec3f a;
    Vec3f b;
    s32 found;
    s32 r;

    *onA = 0;
    a = *pos;
    b = *pos;
    probeB->pos = *pos;
    found = gWorldCollision->followGround(probeB);
    b = probeB->ground;
    if (gPlayer->unk234 != NULL) {
        CollideObject* world;
        s32 foundA;

        probeA->pos = *pos;
        world = gWorldCollision->world;
        gWorldCollision->setWorld(gPlayer->unk234);
        probeA->onGround = 0;
        foundA = gWorldCollision->followGround(probeA);
        gWorldCollision->setWorld(world);
        a = probeA->ground;
        if (foundA == 0) {
            *onA = 0;
        } else if (b.z < a.z) {
            *onA = 1;
        }
    }
    r = 1;
    if (*onA == 0) {
        *out = b;
        r = found;
    } else {
        *out = a;
    }
    probeA->ground = *out;
    return r;
}
#else
INCLUDE_ASM("src/seg2/driving_motion", Driving_PickGround);
#endif

// The vtable stays asm (the header's #pragma interface keeps the compiler from emitting it), so
// it precedes the constructor's literals as in the ROM.
INCLUDE_RODATA("src/seg2/driving_motion", _vt.13DrivingMotion);

DrivingMotion::~DrivingMotion() {
}

#ifdef NON_MATCHING
DrivingMotion::DrivingMotion() {  // differs: the player is loaded before the float literals
    Player* player;

    kind = 0x3A;
    timer = 0x294;
    obj = NULL;
    lean = 0.0f;
    unkA0 = 1000;
    player = gPlayer;
    probes[0] = &player->unk260;
    probes[1] = &player->unk2CC;
    probes[2] = &player->unk338;
    probes2[0] = probes[3] = &player->unk3A4;
    unk34 = 12.0f;
    unk38 = 60.0f;
    probes2[1] = probes[4] = &player->unk410;
    probes2[2] = probes[5] = &player->unk47C;
}
#else
INCLUDE_ASM("src/seg2/driving_motion", __13DrivingMotion);
#endif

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

s32 DrivingMotion::hasPendingSafePos() {
    return unk94;
}

void DrivingMotion::getPendingSafePos(Vec3f* out) {
    *out = unk88;
}

void DrivingMotion::getSafePos(Vec3f* out) {
    *out = unk7C;
}
