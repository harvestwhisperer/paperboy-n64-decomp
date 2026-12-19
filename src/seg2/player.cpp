#include "common.h"
#include "ultra_gu.h"
#include "types/route.h"
#include "types/object_behavior.h"
#include "types/object_desc_db.h"
#include "src/seg2/player.h"
#include "types/player.h"
#include "types/game.h"
#include "types/sfx.h"
#include "types/gol_animated_entity.h"
#include "types/object_name_table.h"
#include "types/chase_camera.h"
#include "types/player_input.h"
#include "types/particle_effect.h"
#include "types/track_obj.h"
#include "types/sound_front_end.h"
#include "types/input_router.h"
#include "types/anim_world_object.h"
#include "types/odb_file.h"
#include "types/motion_state.h"
#include "src/main/name_utils.h"
#include "src/main/sound_front_end.h"
#include "src/main/music_player.h"
#include "src/main/sfx_player.h"
#include "src/main/game_context.h"
#include "src/seg2/object_name_table.h"
#include "src/seg2/game_settings.h"
#include "types/round_clock.h"
#include "src/seg2/round_clock.h"
#include "src/seg2/chase_camera.h"
#include "src/seg2/camera_rig.h"
#include "src/seg2/input_router.h"
#include "src/seg2/player_input.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/route_map.h"
#include "src/seg2/collision_grid.h"
#include "src/seg2/collision_manager.h"
#include "types/collision_manager.h"
#include "types/path.h"
#include "src/seg2/cheat_codes.h"
#include "src/seg2/game_object_manager.h"
#include "types/game_object_manager.h"
#include "src/seg2/object_desc.h"
#include "src/seg2/object_desc_db.h"
#include "src/seg2/route.h"
#include "src/seg2/path.h"
#include "src/seg2/object_record_list.h"
#include "types/object_record_list.h"
#include "types/newspaper.h"
#include "types/n64_material_set.h"
#include "types/level_table.h"
#include "types/game_session.h"
#include "src/seg2/world_collision.h"
#include "src/seg2/game_session.h"
#include "src/seg2/level_table.h"
#include "types/gol_oriented_entity.h"
#include "types/camera_rig.h"
#include "types/app.h"
#include "types/render/gol_render_device.h"
#include "types/route.h"
#include "ids/sounds.h"
#include "ids/songs.h"
#include "ids/tokens/obb.h"

// Words of other owners' objects that their headers do not have yet (reported).
#define FIELD(type, obj, off) (*(type*)((u8*)(obj) + (off)))

extern "C" {
extern const char D_800BA384[];
extern const char D_800BA388[];
extern const char D_800BA418[];
extern const char D_800BA46C[];
extern const char D_800BA478[];
extern const char D_800BA504[];
extern const char D_800BA634[];
extern const char D_800BA63C[];
extern const char D_800BA544[];
extern const Vec3f D_800BA538;
extern const Vec3f D_800BA54C;
extern char D_80129620[];
}

INCLUDE_RODATA("src/seg2/player", D_800B9CD0);

INCLUDE_RODATA("src/seg2/player", D_800B9CDC);

// Adds the angle changes of a jump: each angle wraps at pi/2, counting a quarter turn in its
// direction (and playing sound 0xDE on the first and every 16th) when the rate has that sign.
void TrickCounter::addTurns(f32 da, f32 db) {
    f32 a = angle[0] + da;
    f32 b = angle[1] + db;

    if (a > 1.5707964f) {
        if (rate[0] > 0.0f) {
            if (!(++turns[0] & 0x11)) {
                gPlayer->playSound(S_THROW);
            }
        }
        rate[0] = da;
        angle[0] = a - 1.5707964f;
    } else if (a < 0.0f) {
        if (rate[0] < 0.0f) {
            if (!(++turns[1] & 0x11)) {
                gPlayer->playSound(S_THROW);
            }
        }
        rate[0] = da;
        angle[0] = a + 1.5707964f;
    } else {
        angle[0] = a;
    }
    if (b > 1.5707964f) {
        if (rate[1] > 0.0f) {
            if (!(++turns[2] & 0x11)) {
                gPlayer->playSound(S_THROW);
            }
        }
        rate[1] = db;
        angle[1] = b - 1.5707964f;
    } else if (b < 0.0f) {
        if (rate[1] < 0.0f) {
            if (!(++turns[3] & 0x11)) {
                gPlayer->playSound(S_THROW);
            }
        }
        rate[1] = db;
        angle[1] = b + 1.5707964f;
    } else {
        angle[1] = b;
    }
}

// Ends a jump: finishes the last turns, finds the first trick of gTricks whose four turn
// counts are reached, awards it (sound, name, label, points) and returns its points.
#ifdef NON_MATCHING
s32 TrickCounter::award() {  // differs: the award block and the loop are laid out differently (an extra frame slot)
    Trick* t;
    s32 pts = 0;
    s32 i;

    if (turns[2] > 0 && angle[1] > 1.0471976f) {
        turns[2]++;
    } else if (turns[3] > 0 && angle[1] < 0.5235988f) {
        turns[3]++;
    }
    i = 0;
    if ((turns[0] | turns[1] | turns[2] | turns[3]) != 0) {
        t = gTricks;
        while (i < gTrickCount) {
            if (turns[0] < t->count[0] || turns[1] < t->count[1] || turns[2] < t->count[2] ||
                turns[3] < t->count[3]) {
                t++;
                i++;
                continue;
            }
            pts = t->points;
            gRoundClock->addSecondsWhileRunning(t->sfx);
            func_80107500(t->label, pts, t->sfx);
            name = t->name;
            break;
        }
    }
    points += pts;
    return pts;
}
#else
INCLUDE_ASM("src/seg2/player", award__12TrickCounter);
#endif

INCLUDE_RODATA("src/seg2/player", D_800BA384);

INCLUDE_RODATA("src/seg2/player", D_800BA388);

// Whether the player has no target to throw at (inline in the original: hasNoTarget).
static inline s32 Player_noTarget(Player* p) {
    return p->unk1A4 == 0 && p->unk1A0 == 0;
}

// Whether actions 0x164 or 0x168 are held (inline in the original: isSkidTurning).
static inline s32 Player_turning(Player* p) {
    return p->unk164 != 0 || p->unk168 != 0;
}

// vfunc28: starts the round: the paper objects ("gopapr", faster when 0x280 of gCheatCodes is set),
// the paper counts and the round's settings from the player's properties 0x43..0x4A.
#ifdef NON_MATCHING
void Player::startObject() {  // differs: unverified draft (register use and order widely)
    Vec3f p = pos;
    f32 speed;
    ObjectDesc* list;
    ScriptedObject* first;
    ScriptedObject* o;
    s8 a;
    s8 b;

    if (gGameSettings->difficulty == 0) {
        switch (gGameSubContext->levelIndex) {
            case 1:
            case 3:
            case 5:
            case 7:
            case 9: {
                f32 out;
                unk518 = 0;
                items->project(&unk518, p, &unk500, &unk50C, &out);
                gChaseCamera->unk454 = out;
                gChaseCamera->unk448 = unk500;
                break;
            }
        }
    }
    ScriptedObject::startObject();
    speed = 1.5f;
    if (gGameSettings->difficulty == 0) {
        speed = 2.0f;
    }
    Name8_Copy(unk1E0, "gopapr");
    list = gObjectDescDb->find(unk1E0);
    first = (ScriptedObject*)list->nextObject();
    if (gCheatCodes->sunday != 0) {
        first->scaleParts(4.0f);
    } else {
        first->scaleParts(speed);
    }
    for (o = first; o != NULL;) {
        if (gCheatCodes->sunday != 0) {
            o->setScale(o->getScale() * 4.0f);
        }
        o->flags |= 0x10000;
        o = (ScriptedObject*)list->nextObject();
        if (o == first) {
            break;
        }
    }
    unk4EC = 10;
    unk4F0 = 25;
    unk4E8 = 0;
    unk4F4 = 40;
    if (hasVar(OBB_VAR_BUMPDAMAGE)) {
        unk4E8 = getVar(OBB_VAR_BUMPDAMAGE);
    }
    if (hasVar(OBB_VAR_HITDAMAGE)) {
        unk4EC = getVar(OBB_VAR_HITDAMAGE);
    }
    if (hasVar(OBB_VAR_SLAMDAMAGE)) {
        unk4F0 = getVar(OBB_VAR_SLAMDAMAGE);
    }
    if (hasVar(OBB_VAR_SMASHDAMAGE)) {
        unk4F4 = getVar(OBB_VAR_SMASHDAMAGE);
    }
    gGameSubContext->unkFC = 1;
    if (hasVar(OBB_VAR_LIVES)) {
        gGameSubContext->unkFD = getVar(OBB_VAR_LIVES);
        gGameSubContext->unkFC = getVar(OBB_VAR_LIVES);
    }
    gGameSubContext->unk104 = 1;
    if (hasVar(OBB_VAR_DEATHENDSLEVEL)) {
        gGameSubContext->unk104 = getVar(OBB_VAR_DEATHENDSLEVEL);
    }
    a = 1;
    if (hasVar(OBB_VAR_RESETHEALTH)) {
        a = getVar(OBB_VAR_RESETHEALTH);
    }
    b = 0;
    if (a != 0) {
        gGameSubContext->resetHealth();
    }
    if (hasVar(OBB_VAR_RESETLIVES)) {
        b = getVar(OBB_VAR_RESETLIVES);
    }
    if (b != 0) {
        gGameSubContext->resetLives();
    }
    enterBehavior(1);
    if (gGameSettings->unk18 == 0) {
        setBrightness(0x200);
    }
    if (gCheatCodes->little != 0) {
        setScale(getScale() * 0.5f);
    }
}
#else
INCLUDE_ASM("src/seg2/player", startObject__6Player);
#endif

// vfunc26: the update. Cheats start a jump/turbo; the riding animation follows the speed and
// the music's tempo the turbo; the paper count shows as the bike's transparency (key 0x37);
// throws enter and leave the throwing behaviour; time spent in the style animations (0x94..0x9D)
// adds score and seconds and is rated ("POSER".."CHEAT") when it ends; ramps (0x8D) puff
// turbo smoke; stun and aim timers run down; on easy levels 1-9 (odd) the camera follows the
// route; the throw buttons' edges are latched.
#ifdef NON_MATCHING
void Player::advance(s32 dt) {  // differs: draft: 11 instructions short; registers and the behaviour ladder laid out differently
    s32 go = FALSE;
    s32 kind;
    u32 papers;

    if (!func_800FA900()) {
        if (!Player_noTarget(this) && (s8)getVar(OBB_VAR_POWERUP) == 0) {
            go = TRUE;
        }
    }
    if (go) {
        if (gCheatCodes->allJump != 0) {
            takePowerup(5);
        } else if (gCheatCodes->goFast != 0) {
            takePowerup(9);
        }
    }
    if (state == 1) {
        obj->obj->animEntity->speed = speed * 0.003f;
    }
    MusicPlayer* music = gMusicPlayer;
    if (isFast()) {
        MusicPlayer_SetTempoFlag(music, 4);
    } else {
        MusicPlayer_ClearTempoFlag(music, 4);
    }
    papers = getVar(OBB_VAR_PAPERS);
    if ((u8)papers > 10) {
        papers = 10;
    }
    obj->obj->materials->getMaterial(0)->dstBlend = (u8)papers * 25;
    if (!Player_noTarget(this)) {
        if (state == 0x6A) {
            enterBehavior(0);
        }
    } else if (!(actions & 2) && !Player_noTarget(this)) {
        if (state == 0) {
            enterBehavior(1);
        }
    } else if (state == 1) {
        enterBehavior(0);
    }
    if (action != 0) {
        gChaseCamera->unk2D8 = 0;
    } else {
        gChaseCamera->unk2D8 = 1;
    }
    kind = ((AnimWorldObject*)obj)->data->getAt(anim);
    switch (kind) {
        case 0x94:
        case 0x97:
        case 0x9A:
        case 0x9D:
            unk238 += dt;
            break;
        default:
            if (unk238 != 0) {
                s32 points = unk238 / 6;

                gLevelTable->unk68 += points;
                gLevelTable->unk84 += points;
                gRoundClock->addSecondsWhileRunning(unk238 / 500);
                switch (unk238 / 500) {
                    case 0:
                        showText("POSER");
                        break;
                    case 1:
                        showText("OKAY");
                        break;
                    case 2:
                        showText("DECENT");
                        break;
                    case 3:
                        showText("BETTER");
                        break;
                    case 4:
                        showText("ROCK STAR");
                        break;
                    case 5:
                        showText("GENIUS");
                        break;
                    case 6:
                        showText("FREAK");
                        break;
                    case 7:
                        showText("MASTER");
                        break;
                    case 8:
                        showText("CHEAT");
                        break;
                }
            }
        case 0xA3:
        case 0xA5:
        case 0xA7:
        case 0xA9:
            unk238 = 0;
            break;
    }
    if (kind == 0x8D) {
        char name[8];

        Name8_Copy(name, "FXturbo");
        ((ParticleEffect*)findEffect(name))->emit(0, NULL, -1);
    }
    if (unk1D8 > 0) {
        unk1D8 -= dt;
        if (unk1D8 <= 0) {
            endStun();
        } else {
            unk1DC = unk1DC == 0;
        }
    }
    if (unk258 > 0) {
        unk258 -= dt;
        if (unk258 <= 0) {
            gObjectNameTable->find(D_800BA418)->disappear();
            unk25C = 0;
        } else {
            unk25C = (s32)findAimTarget();
        }
    }
    ScriptedObject::advance(dt);
    if (gGameSettings->difficulty == 0) {
        switch (gGameSubContext->levelIndex) {
            case 1:
            case 3:
            case 5:
            case 7:
            case 9: {
                Vec3f p = pos;
                f32 along;

                items->project(&unk518, p, &unk500, &unk50C, &along);
                gChaseCamera->unk454 = along;
                gChaseCamera->unk448.x = unk500.x;
                gChaseCamera->unk448.y = unk500.y;
                gChaseCamera->unk448.z = unk500.z;
                break;
            }
        }
    }
    if (unk1A8 != 0) {
        unk1A8 = 0;
        unk1A0 = unk198;
    } else if (unk198 != unk1A0) {
        unk1A8 = 1;
    }
    if (unk1AC != 0) {
        unk1AC = 0;
        unk1A4 = unk19C;
    } else if (unk19C != unk1A4) {
        unk1AC = 1;
    }
    updateRiding();
}
#else
INCLUDE_ASM("src/seg2/player", advance__6Playerl);
#endif

INCLUDE_RODATA("src/seg2/player", D_800BA418);

INCLUDE_RODATA("src/seg2/player", D_800BA41C);

INCLUDE_RODATA("src/seg2/player", jtbl_800BA420);

INCLUDE_RODATA("src/seg2/player", jtbl_800BA448);

INCLUDE_RODATA("src/seg2/player", D_800BA46C);

INCLUDE_RODATA("src/seg2/player", D_800BA478);

// Shows the arrows of the two throw buttons (0x1A left, 0x1C right) when a target can take a
// paper and the round's HUD allows it.
void Player::updateArrows() {
    s32 left = PlayerInput_IsHeld(0x1A);
    s32 right = PlayerInput_IsHeld(0x1C);
    s32 l = 0;
    s32 r = 0;
    s32 ok = 0;

    if (gRouteMap->unk60 != 0 && gRoundClock->running != 0) {
        ok = (u32)vars[3] > 0;
    }
    if (left) {
        l = 0;
        if (ok) {
            l = handlesEvent(0x79, state) != 0;
        }
    }
    if (right) {
        r = 0;
        if (ok) {
            r = handlesEvent(0x7C, state) != 0;
        }
    }
    if (unk1C4 != 0) {
        if (!l) {
            hideArrow();
        }
    } else if (unk1C8 != 0) {
        if (!r) {
            hideArrow();
            if (l) {
                showArrowLeft();
            }
        }
    } else if (l) {
        showArrowLeft();
    } else if (r) {
        showArrowRight();
    }
}

// Reads the held control inputs into the action states.
void Player::readInputs() {
    unk154 = PlayerInput_IsHeld(0x12);
    unk158 = PlayerInput_IsHeld(0x14);
    unk15C = PlayerInput_IsHeld(0xC);
    unk160 = PlayerInput_IsHeld(0xA);
    unk164 = unk154 && unk158 && unk15C;
    unk168 = unk154 && unk158 && unk160;
    unk16C = unk154 && unk158 && PlayerInput_IsHeld(0x10);
    unk170 = unk154 && unk158 && PlayerInput_IsHeld(0xE);
    unk174 = 0;
    unk178 = PlayerInput_IsHeld(0x16);
    unk17C = PlayerInput_IsHeld(0x1A);
    unk180 = PlayerInput_IsHeld(0x1C);
    unk184 = 0;
    unk188 = 0;
    unk18C = 0;
    unk190 = 0;
}

Player::Player()
    : unk154(0), unk158(0), unk15C(0), unk160(0), unk164(0), unk168(0), unk16C(0), unk170(0),
      unk174(0), unk178(0), unk17C(0), unk180(0), unk184(0), unk188(0), unk18C(0), unk190(0),
      unk198(0), unk19C(0), unk1A0(0), unk1A4(0), unk1A8(0), unk1AC(0), unk1B0(0), unk1B4(0),
      unk1B8(1), unk1BC(0), unk1C0(0), unk1CC(0), unk1D8(0), unk1DC(0), unk234(NULL), unk51C(0xA0) {
    gPlayer = this;
}

// vfunc35: throws a paper object `name` (the one kept for the player's paper kind 0x1E0 is reused,
// others are made from the object database): `v` and `offset` are in the player's level frame;
// the throw turns by the throw angle (mirrored for a throw to the left), is doubled forward for
// a long throw (offset over 50 units) and lifted toward the ground ahead within 7.5 units. The
// aimed object (0x25C, while 0x258 > 0) becomes its target.
#ifdef NON_MATCHING
void Player::shoot(Vec3f* offset, Vec3f* v, const char* name) {  // differs: same length; frame 0x18 larger (the frame entity's slot is not shared) and the saved registers are allocated differently
    char paper[8];
    Vec3f launch;
    Vec3f aim;
    Vec3f pos;
    Vec3f vel;
    Vec3f ground;
    Vec3f ahead;
    GolTriangle tri;
    Vec3f step;
    f32 speed;
    ScriptedObject* obj;
    s32 far;
    f32 angle;
    f32 rise;

    if ((flags >> 4) & 1) {
        return;
    }
    far = FALSE;
    if (sqrtf(offset->x * offset->x + offset->y * offset->y + offset->z * offset->z) > 50.0f) {
        far = TRUE;
    }
    Name8_Copy(paper, name);
    if (Name8_ICompare(paper, unk1E0) != 0) {
        obj = gGameObjectManager->makeObject(gObjectRecordList->add(gObjectDescDb->find(paper)), 1);
        obj->makeGroups();
        obj->startObject();
    } else {
        obj = (ScriptedObject*)gObjectDescDb->find(paper)->nextObject();
        obj->restore();
        if (obj->hasVar(OBB_VAR_SPITEFFECT)) {
            obj->setVar(OBB_VAR_SPITEFFECT, 10);
        }
        obj->enterBehavior(1);
        obj->enterBehavior(0);
    }
    other = obj;
    if (unk258 > 0 && unk25C != 0) {
        obj->setVar(OBB_VAR_POWERUP, 4);
        obj->setTargetObject((ScriptedObject*)unk25C);
    } else {
        obj->setVar(OBB_VAR_POWERUP, 0);
    }
    obj->enterBehavior(0);
    obj->handleEvent(OBB_EV_Created);
    {
        GolOrientedEntity frame;

        getOrientation(&pos, &vel);
        vel.x = 0.0f;
        vel.y = 0.0f;
        vel.z = 1.0f;
        frame.setOrientationFixedUp(&vel, &pos);
        frame.localToWorldDir(v, &launch);
        frame.localToWorldDir(offset, &aim);
    }
    Vec3f dir;
    Vec3f up;
    Vec3f side;

    getOrientation(&dir, &up);
    pos = this->pos;
    getMotion(&vel, &speed);
    side.x = dir.y * up.z - dir.z * up.y;
    side.y = dir.z * up.x - dir.x * up.z;
    side.z = dir.x * up.y - dir.y * up.x;
    angle = (((gGameSettings->getThrowAngle() & 0xFF) - 50) * 0.9f) * 0.017453292519943295;
    if (offset->y > 0.0f) {
        angle = -angle;
    }
    vec3_rotate_axis_angle(&aim, &aim, &up, angle);
    vel.z = 0.0f;
    if (far) {
        vel.x += vel.x;
        vel.y += vel.y;
    }
    vel.x += aim.x;
    vel.y += aim.y;
    vel.z += aim.z;
    pos.x += launch.x;
    pos.y += launch.y;
    pos.z += launch.z;
    ground = pos;
    Ground_DropPoint(&ground, &tri);
    step.x = vel.x * 0.75f;
    step.y = vel.y * 0.75f;
    step.z = vel.z * 0.75f;
    ahead.x = ground.x + step.x;
    ahead.y = ground.y + step.y;
    ahead.z = ground.z + step.z;
    Ground_DropPoint(&ahead, &tri);
    rise = ahead.z - ground.z;
    if ((rise < 0.0f ? -rise : rise) < 7.5f) {
        vel.z += rise * 0.75f;
    }
    obj->parent = this;
    obj->turnTo(&dir, &up);
    obj->moveTo(&pos, 1);
    obj->setMotion(&vel, speed);
    obj->unfreeze();
    if (Name8_ICompare(paper, unk1E0) == 0) {
        ((Newspaper*)obj)->start = pos;
    }
}
#else
INCLUDE_ASM("src/seg2/player", shoot__6PlayerP5Vec3fT1PCc);
#endif

static inline s32 Vec_isZero(Vec3f* v) {
    s32 zero = FALSE;

    if (v->x == 0.0f && v->y == 0.0f && v->z == 0.0f) {
        zero = TRUE;
    }
    return zero;
}

static inline void Vec_scaleBy(Vec3f* v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

// Drops `p` onto the ground under it (probe 0x3A4) when there is one.
static inline void Player_dropCorner(Player* pl, Vec3f* p) {
    pl->unk3A4.onGround = 0;
    pl->unk3A4.pos = *p;
    if (gWorldCollision->followGround(&pl->unk3A4)) {
        *p = pl->unk3A4.ground;
    }
}

// vfunc59: the round events: 0 stop the clock and stun, 1 earthquake, 2 papers, 3 marker,
// 4/5 set/clear 0x1BC, 6 end the stun, 7 level the heading (or event 0x88 when aiming), 8 pick the
// riding behaviour from the held actions, 9-11 damage (bump, hit, slam), 12 spit the ground's
// effect, 13 crash behaviour, 14 one driving step, 15 face the nearest house (level kinds 2/4),
// 16 back to riding, 17 crash, 18 settle on the ground under four points, 19 damage 20.
#ifdef NON_MATCHING
void Player::custom(u8 event) {  // differs: draft: 0x54 bytes longer, frame 0x28 larger (the ROM shares the vector slots between cases)
    Vec3f pos;
    Vec3f dir;
    Vec3f up;
    Vec3f side;
    Vec3f house;
    Vec3f d;

    switch (event) {
        case 0:
            gGameSession->stopRoundClock();
            stun(5000);
            return;
        case 1:
            earthquake();
            return;
        case 2:
            unfreezeWithPapers(10000);
            return;
        case 3:
            showMarker(10000);
            return;
        case 4:
            unk1BC = 1;
            return;
        case 5:
            unk1BC = 0;
            return;
        case 6:
            unk1B8 = 0;
            endStun();
            return;
        case 7:
            if (!Player_noTarget(this)) {
                handleEvent(OBB_EV_LandSoft);
                return;
            }
            getOrientation(&pos, &dir);
            pos.z = 0.0f;
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 1.0f;
            if (Vec_isZero(&pos)) {
                pos.x = 1.0f;
            }
            turnTo(&pos, &dir);
            return;
        case 8:
            if (isFast()) {
                return;
            }
            if (unk19C == 0 && unk198 == 0) {
                if (state != 0x6A) {
                    enterBehavior(0x6A);
                }
            } else if (unk178 != 0) {
                if (state != 6) {
                    enterBehavior(6);
                }
            } else if (unk164 != 0) {
                if (state != 9) {
                    enterBehavior(9);
                    setAnimDelay(10);
                }
            } else if (unk168 != 0) {
                if (state != 11) {
                    enterBehavior(11);
                    setAnimDelay(10);
                }
            } else if (actions & 2) {
                if (state != 0) {
                    enterBehavior(0);
                }
            } else if (state != 1) {
                enterBehavior(1);
            }
            break;
        case 9:
            if (!isFast()) {
                unk238 = 0;
                gUiManager->timer = 0;
                gGameSubContext->takeDamage(unk4E8);
            }
            break;
        case 10:
            if (!isFast()) {
                unk238 = 0;
                gUiManager->timer = 0;
                gGameSubContext->takeDamage(unk4EC);
            }
            break;
        case 11:
            if (!isFast()) {
                unk238 = 0;
                gUiManager->timer = 0;
                gGameSubContext->takeDamage(unk4F0);
            }
            break;
        case 12:
            if (unk3A4.surface != NULL) {
                s8 id;

                if (unk3A4.surface->kind == 0x2C) {
                    spitEffect(4, (s32)this);
                    spitEffect(4, (s32)this);
                    id = 4;
                } else {
                    id = 11;
                }
                spitEffect(id, (s32)this);
                return;
            }
            break;
        case 13:
            if (!Player_noTarget(this) && !isFast()) {
                enterBehavior(6);
                return;
            }
            break;
        case 14: {
            MotionState* m = ScriptedObject::actions[action];

            if (m->kind == 0x3A) {
                m->update(1);
                return;
            }
            break;
        }
        case 15: {
            s32 kind = gLevelTable->levels[gGameSubContext->levelIndex]->kind;
            s32 aim = FALSE;

            if (kind == 2 || kind == 4) {
                aim = TRUE;
            }
            if (aim) {
                pos = this->pos;
                getOrientation(&dir, &up);
                if (gRouteMap->getNearestHouse(&house) != -1) {
                    dir.x = house.x - pos.x;
                    dir.y = house.y - pos.y;
                    dir.z = house.z - pos.z;
                    vec3_normalize(&dir, &dir);
                }
                turnTo(&dir, &up);
                return;
            }
            break;
        }
        case 16:
            unk238 = 0;
            if (!isFast()) {
                enterBehavior(0);
                return;
            }
            break;
        case 17:
            crash(NULL);
            return;
        case 18: {
            pos = this->pos;
            getOrientation(&dir, &up);
            side.x = dir.y * up.z - dir.z * up.y;
            side.y = dir.z * up.x - dir.x * up.z;
            side.z = dir.x * up.y - dir.y * up.x;
            d.x = side.x * 2.0f;
            d.y = side.y * 2.0f;
            d.z = side.z * 2.0f;
            D_80128FDC.x = pos.x + d.x;
            D_80128FDC.y = pos.y + d.y;
            D_80128FDC.z = pos.z + d.z;
            d.x = side.x * -2.0f;
            d.y = side.y * -2.0f;
            d.z = side.z * -2.0f;
            D_80128FE8.x = pos.x + d.x;
            D_80128FE8.y = pos.y + d.y;
            D_80128FE8.z = pos.z + d.z;
            d.x = 2.0f * dir.x;
            d.y = 2.0f * dir.y;
            d.z = 2.0f * dir.z;
            D_80128FF4.x = pos.x + d.x;
            D_80128FF4.y = pos.y + d.y;
            D_80128FF4.z = pos.z + d.z;
            d.x = dir.x * -2.0f;
            d.y = dir.y * -2.0f;
            d.z = dir.z * -2.0f;
            D_80129000.x = pos.x + d.x;
            D_80129000.y = pos.y + d.y;
            D_80129000.z = pos.z + d.z;
            Player_dropCorner(this, &D_80128FDC);
            Player_dropCorner(this, &D_80128FE8);
            Player_dropCorner(this, &D_80128FF4);
            Player_dropCorner(this, &D_80129000);
            dir.x = D_80128FF4.x - D_80129000.x;
            dir.y = D_80128FF4.y - D_80129000.y;
            dir.z = D_80128FF4.z - D_80129000.z;
            side.x = D_80128FDC.x - D_80128FE8.x;
            side.y = D_80128FDC.y - D_80128FE8.y;
            side.z = D_80128FDC.z - D_80128FE8.z;
            up.x = side.y * dir.z - side.z * dir.y;
            up.y = side.z * dir.x - side.x * dir.z;
            up.z = side.x * dir.y - side.y * dir.x;
            if (!Vec_isZero(&dir) && !Vec_isZero(&up)) {
                vec3_normalize(&dir, &dir);
                vec3_normalize(&up, &up);
                turnTo(&dir, &up);
            }
            pos.x = D_80128FDC.x + D_80128FE8.x;
            pos.y = D_80128FDC.y + D_80128FE8.y;
            pos.z = D_80128FDC.z + D_80128FE8.z;
            Vec_scaleBy(&pos, 0.5f);
            pos.z += 0.25f;
            moveTo(&pos, 1);
            return;
        }
        case 19:
            gGameSubContext->takeDamage(20);
            break;
    }
}
#else
INCLUDE_ASM("src/seg2/player", custom__6PlayerUc);
#endif

INCLUDE_RODATA("src/seg2/player", D_800BA504);

// The object the player aims at: the one in front of it (scripted_object's nearestInGroup from five
// units ahead) unless it is busy or farther than 30 units, else the nearest that
// canTakePaper accepts.
#ifdef NON_MATCHING
GameObject* Player::findAimTarget() {  // differs: unverified draft (branch layout of the busy/distance tests)
    Vec3f saved = pos;
    Vec3f ahead;
    Vec3f dir;
    Vec3f up;
    ScriptedObject* t;

    getOrientation(&dir, &up);
    dir.x *= 5.0f;
    dir.y *= 5.0f;
    dir.z *= 5.0f;
    ahead.x = saved.x + dir.x;
    ahead.y = saved.y + dir.y;
    ahead.z = saved.z + dir.z;
    moveTo(&ahead, 0);
    t = (ScriptedObject*)nearestInGroup(2);
    if (t != NULL) {
        if (t->getHouse()->subscriber == 0) {
            t = NULL;
        } else {
            House* l = t->getHouse();
            s32 busy = 0;
            if (l->delivered != 0 || l->bonus != 0) {
                busy = 1;
            }
            if (busy) {
                t = NULL;
            } else {
                Vec3f a;
                Vec3f b;
                f32 dx;
                f32 dy;
                f32 dz;
                getObjectCenter(&a);
                t->getObjectCenter(&b);
                dx = a.x - b.x;
                dy = a.y - b.y;
                dz = a.z - b.z;
                if (dx * dx + dy * dy + dz * dz > 900.0f) {
                    t = NULL;
                }
            }
        }
    }
    if (t == NULL) {
        t = (ScriptedObject*)gCollisionManager->table.findNearestAround(this, canTakePaper, 30.0f);
    }
    moveTo(&saved, 0);
    return t;
}
#else
INCLUDE_ASM("src/seg2/player", findAimTarget__6Player);
#endif

// Places the shadow ("SHAD") under the player, between the wheels (0x3A4, 0x410), turned to
// the ground, and fades it with the height.
#ifdef NON_MATCHING
void Player::placeShadow(s32 a1) {  // differs: unverified draft (vector temporaries and order)
    Vec3f p;
    Vec3f at;
    Vec3f me;
    Vec3f dir;
    Vec3f n;
    Vec3f side;
    Vec3f up;
    f32 d;
    f32 fade;
    GameObject* shadow;

    getOrientation(&dir, &up);
    if (gRoundClock->isPaused() == 0 && canThrow() != 0) {
        shadow = gObjectNameTable->find("SHAD");
        if (!(shadow->flags & 1)) {
            shadow->appear();
        }
        getObjectCenter(&me);
        at.x = (unk3A4.ground.x + unk410.ground.x) * 0.5f;
        at.y = (unk3A4.ground.y + unk410.ground.y) * 0.5f;
        at.z = (unk3A4.ground.z + unk410.ground.z) * 0.5f + 0.1f;
        up = unk3A4.normal;
        vec3_normalize(&up, &n);
        d = dir.x * n.x + dir.y * n.y + dir.z * n.z;
        p.x = n.x * d;
        p.y = n.y * d;
        p.z = n.z * d;
        side.x = dir.x - p.x;
        side.y = dir.y - p.y;
        side.z = dir.z - p.z;
        vec3_normalize(&side, &side);
        shadow->moveTo(&at, 1);
        fade = 1.0f - (me.z - at.z) * 0.05f;
        if (fade > 0.0f) {
            shadow->setScale(fade * 3.0f);
            shadow->turnTo(&side, &up);
            if (a1 != 0) {
                shadow->render();
            }
        }
        shadow->disappear();
    }
}
#else
INCLUDE_ASM("src/seg2/player", placeShadow__6Playerl);
#endif

static inline void Vec_scale(Vec3f* v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void Vec_addTo(Vec3f* p, Vec3f* d) {
    p->x = d->x + p->x;
    p->y = d->y + p->y;
    p->z = d->z + p->z;
}

static inline void Vec_cross(Vec3f* a, Vec3f* b, Vec3f* out) {
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

// vfunc58: kind 0x48 starts a jump (no targets, message 0x86, flag 0x10000000, the trick
// counter reset) and pushes the player by `value` * 0.4 along its stick; then the base's.
void Player::perform(s32 kind, u8 value) {
    if (kind == 0x48) {
        Vec3f p;
        Vec3f dir;
        Vec3f up;
        Vec3f side;
        f32 angle;
        f32 s;
        f32 fwd;
        f32 lat;

        unk19C = 0;
        unk198 = 0;
        handleEvent(OBB_EV_Launched);
        actions |= 0x10000000;
        tricks.startJump();
        getMotion(&p, &angle);
        s = value * 0.4f;
        fwd = s * -unk1D4;
        lat = s * unk1D0;
        getOrientation(&dir, &up);
        side.x = dir.y * up.z - dir.z * up.y;
        side.y = dir.z * up.x - dir.x * up.z;
        side.z = dir.x * up.y - dir.y * up.x;
        vec3_normalize(&side, &side);
        Vec_scale(&dir, fwd);
        Vec_scale(&side, lat);
        Vec_addTo(&p, &dir);
        Vec_addTo(&p, &side);
        setMotion(&p, angle);
    }
    ScriptedObject::perform(kind, value);
}

INCLUDE_RODATA("src/seg2/player", D_800BA538);

INCLUDE_RODATA("src/seg2/player", D_800BA544);

INCLUDE_RODATA("src/seg2/player", D_800BA54C);

// TrickCounter::func_80107500, inlined into render.
static inline void Player_showTrick(TrickCounter* t, const char* lbl, s32 a2, s32 a3) {
    UiManager* hud = gUiManager;
    char buf[0x18];

    t->shown = a2;
    t->unk2C = a3;
    t->label = lbl;
    hud->setTrickName(lbl);
    if (t->shown != 0) {
        sprintf(buf, D_800BA384, t->shown);
    } else {
        buf[0] = 0;
    }
    hud->setTrickPoints(buf);
    if (t->unk2C != 0) {
        sprintf(buf, D_800BA388, t->unk2C);
    } else {
        buf[0] = 0;
    }
    hud->setTrickScore(buf);
}

// vfunc27: draws the player and its markers: on delivery levels (kind 0) the bobbing arrows
// ("RRAR") over the nearest house's objects within 50 units (shrinking from 40), on scored levels
// an arrow toward the nearest house; the style trick's name and points while one runs
// ("SUPERMAN", "TABLETOP", "HANDSTAND", "TAILWHIP" by the throw held); the aim marker over the
// target; the shadow without the z-buffer; the player half-transparent while stunned.
#ifdef NON_MATCHING
s32 Player::render() {  // differs: draft: 0x58 bytes longer; one more saved float and a different allocation
    Vec3f p;
    Vec3f d;
    Vec3f a;
    Vec3f b;
    Vec3f c;
    Vec3f e;
    Vec3f f;
    Vec3f g;
    GolRenderDevice* dev;
    GameContext* ctx;
    s32 r;
    s32 show;

    if (!(flags & 1)) {
        return 0;
    }
    show = FALSE;
    if (gRoundClock->running != 0) {
        show = gRouteMap->unk60 > 0;
    }
    if (show) {
        if (gGameSubContext->getState() == 5 && gLevelTable->levels[gGameSubContext->levelIndex]->kind == 0) {
            s32 index = gRouteMap->getNearestHouse(&p);

            if (index != -1) {
                f32 dist;

                d = pos;
                dist = sqrtf((d.x - p.x) * (d.x - p.x) + (d.y - p.y) * (d.y - p.y) + (d.z - p.z) * (d.z - p.z));
                if (dist < 50.0f) {
                    f32 size = 1.0f;
                    House* house;
                    f32 bob;
                    u32 i;

                    if (dist > 40.0f) {
                        size = (50.0f - dist) * 0.1f;
                    }
                    house = gRoute->getHouse(index);
                    bob = __cosf((f32)gRoundClock->clock * 0.012f);
                    gChaseCamera->getOrientation(&a, &b);
                    c = D_800BA538;
                    e = a;
                    e.x = -e.x;
                    e.z = -e.z;
                    e.y = -e.y;
                    for (i = 0; i < house->objCount; i++) {
                        GameObject* o = house->objs[i];
                        GameObject* arrow;
                        f32 scale;

                        p = o->pos;
                        o->getOrientation(&f, &g);
                        d.x = f.y * g.z - f.z * g.y;
                        d.y = f.z * g.x - f.x * g.z;
                        d.z = f.x * g.y - f.y * g.x;
                        switch (o->desc->unk70) {
                            case 1:
                                p.x += 2.0f * f.x;
                                p.y += 2.0f * f.y;
                                p.z += 2.0f * f.z;
                                break;
                            case 2:
                                p.x += 2.0f * d.x;
                                p.y += 2.0f * d.y;
                                p.z += 2.0f * d.z;
                                break;
                            case 3:
                                p.x += f.x * -2.0f;
                                p.y += f.y * -2.0f;
                                p.z += f.z * -2.0f;
                                break;
                            case 4:
                                p.x += d.x * -2.0f;
                                p.y += d.y * -2.0f;
                                p.z += d.z * -2.0f;
                                break;
                        }
                        p.z += bob + 7.0f;
                        arrow = gObjectNameTable->find(D_800BA544);
                        scale = arrow->getScale();
                        arrow->setScale(scale * size);
                        arrow->appear();
                        arrow->moveTo(&p, 1);
                        arrow->turnTo(&c, &e);
                        arrow->render();
                        arrow->disappear();
                        arrow->setScale(scale);
                    }
                }
            }
        }
        if (gLevelTable->isScoredLevel() && gRouteMap->getNearestHouse(&p) != -1) {
            GameObject* arrow = gObjectNameTable->find(D_800BA544);
            f32 scale;

            a = D_800BA54C;
            b = pos;
            d.x = p.x - b.x;
            d.y = p.y - b.y;
            d.z = p.z - b.z;
            vec3_normalize(&d, &d);
            c.x = d.x * 4.0f;
            c.y = d.y * 4.0f;
            c.z = d.z * 4.0f;
            b.x += c.x;
            b.y += c.y;
            b.z = b.z + c.z + 2.0f;
            scale = arrow->getScale();
            arrow->appear();
            arrow->moveTo(&b, 1);
            arrow->obj->obj->entity->setOrientation(&d, &a);
            arrow->setScale(scale * 0.5f);
            arrow->render();
            arrow->setScale(scale);
            arrow->disappear();
        }
    }
    if (unk238 != 0) {
        UiManager* hud;

        sprintf((char*)&p, D_800BA388, unk238);
        if (unk184 != 0) {
            strcpy(D_80129620, "SUPERMAN");
        } else if (unk188 != 0) {
            strcpy(D_80129620, "TABLETOP");
        } else if (unk18C != 0) {
            strcpy(D_80129620, "HANDSTAND");
        } else if (unk190 != 0) {
            strcpy(D_80129620, "TAILWHIP");
        }
        Player_showTrick(&tricks, D_80129620, unk238 / 6, unk238 / 500);
    } else {
        gUiManager->unkC8 = 0;
    }
    if (unk258 > 0 && unk25C != 0) {
        GameObject* mark = gObjectNameTable->find(D_800BA418);

        ((GameObject*)unk25C)->getObjectCenter(&p);
        gCameraRig->project(&p, &d);
        d.x = d.x * 32.0f / gScreenWidth - 16.0f;
        d.y = 12.0f - d.y * 24.0f / gScreenHeight;
        mark->moveTo(&d, 1);
        mark->render();
    }
    ctx = gGameContextPtr;
    ((GolRenderDevice*)ctx->unk48->unk78)->disableZBuffer(0);
    placeShadow(unk1B8);
    ((GolRenderDevice*)ctx->unk48->unk78)->enableZBuffer();
    if (gRoundClock->unk38 != 0) {
        unk1D8 = 0;
    }
    if (unk1D8 > 0) {
        gChaseCamera->setBlendRate((5000 - unk1D8) * 0.0194f + 3.0f);
        ((GolRenderDevice*)ctx->unk48->unk78)->setAlphaOverride(0x40, 1);
        r = obj->draw();
        ((GolRenderDevice*)ctx->unk48->unk78)->clearAlphaOverride();
    } else {
        r = obj->draw();
    }
    if (effects != NULL) {
        effects->draw();
    }
    if ((flags >> 4) & 1) {
        showDebugBoxes();
    }
    return r;
}
#else
INCLUDE_ASM("src/seg2/player", render__6Player);
#endif

// vfunc54: a crash into `other`: unless the player is on a ramp, a comic-book word ("OW",
// "CRASH", "KAPOW", "SMACK", from the random table) in the "FXfont2" effect, sized by the
// camera's setting; then the base's.
#ifdef NON_MATCHING
void Player::crash(GameObject* other) {  // differs: unverified draft (switches and the font sizes)
    char name[8];
    ParticleEffect* fx;
    s32 show;

    if (isOnRamp() == 0) {
        unfreeze();
        show = 0;
        if (getMass() < 101) {
            show = !(flags & 0x80000000);
        }
        if (show) {
            unk230 = 0.0f;
            Name8_Copy(name, "FXfont2");
            tricks.startJump();
            fx = (ParticleEffect*)findEffect(name);
            if (fx != NULL) {
                switch (gChaseCamera->gear) {
                    case 0:
                        fx->unk20 = 1.5f;
                        fx->unk28 = 2.0f;
                        break;
                    case 1:
                        fx->unk20 = 2.0f;
                        fx->unk28 = 2.5f;
                        break;
                    case 2:
                        fx->unk20 = 2.5f;
                        fx->unk28 = 3.0f;
                        break;
                    case 3:
                        fx->unk20 = 3.0f;
                        fx->unk28 = 3.5f;
                        break;
                    case 4:
                        fx->unk20 = 3.5f;
                        fx->unk28 = 4.0f;
                        break;
                }
                gRandIndex = (gRandIndex + 1) & 0x3FF;
                switch (gRandTable[gRandIndex] & 3) {
                    case 0:
                        fx->emitText("OW", (s32)this);
                        break;
                    case 1:
                        fx->emitText("CRASH", (s32)this);
                        break;
                    case 2:
                        fx->emitText("KAPOW", (s32)this);
                        break;
                    case 3:
                        fx->emitText("SMACK", (s32)this);
                        break;
                }
            }
        }
        GameObject::crash(other);
    }
}
#else
INCLUDE_ASM("src/seg2/player", crash__6PlayerP10GameObject);
#endif

INCLUDE_RODATA("src/seg2/player", D_800BA634);

INCLUDE_RODATA("src/seg2/player", D_800BA63C);

// Plays the riding animation of the current ground (getGroundSound) and its sounds, with its
// phase from the speed against the property 0x32's top speed.
void Player::updateRiding() {
    Vec3f p;
    f32 speed;
    f32 top;
    f32 t;
    s32 id;

    if (gRidingSoundDelay != 0) {
        gRidingSoundDelay--;
    }
    id = getGroundSound();
    if (id != unk51C) {
        stopLoops();
    }
    if (id != 0xA0) {
        if (id != unk51C) {
            unk51C = id;
            playSound(id);
            gRidingSoundDelay = 5;
            if (unk51C == 0xBB) {
                playSound(S_SPLASH);
            }
        }
        top = vars[script->findVariableIndex(0x32)];
        speed = 0.0f;
        getMotion(&p, &speed);
        t = speed / top;
        if (t < 0.0f) {
            t = 0.0f;
        } else if (t > 1.0f) {
            t = 1.0f;
        }
        setSoundVolume(id, t);
    }
    if (gRidingSoundDelay == 0 && isSoundPlaying(unk51C) == 0) {
        unk51C = 0xA0;
    }
}

// The riding sound of the ground under the back wheel (0xA0: none, 0xE6: turning).
s32 Player::getGroundSound() {
    if (unk410.surface == NULL || Player_noTarget(this)) {
        return 0xA0;
    }
    if (Player_turning(this)) {
        return 0xE6;
    }
    switch (unk410.surface->kind) {
        case 0x28:
        case 0x2F:
            return 0xBD;
        case 0x27:
            return 0xB7;
        case 0x2E:
            return 0xBA;
        case 0x2B:
        case 0x32:
            return 0xB9;
        case 0x29:
        case 0x2A:
            return 0xB5;
        case 0x2C:
            return 0xBB;
        case 0x30:
            return 0xBC;
        case 0x2D:
        case 0x33:
            return 0xA0;
    }
    return 0xA0;
}

// Rights the player when it lies upside down (its up below the horizon): up becomes +z and the
// facing is kept level; it crashes into itself (vfunc54) and gets message 0x2E. Returns
// whether it did.
s32 Player::rightIfFlipped() {
    Vec3f dir;
    Vec3f up;
    Vec3f side;

    getOrientation(&dir, &up);
    if (up.z < 0.0f) {
        Vec_cross(&dir, &up, &side);
        up.x = 0.0f;
        up.y = 0.0f;
        up.z = 1.0f;
        Vec_cross(&up, &side, &dir);
        turnTo(&dir, &up);
        crash(gPlayer);
        handleEvent(OBB_EV_Slam);
        unk1B8 = 0;
        return 1;
    }
    return 0;
}

// vfunc44: the base's, then (outside a recording) the music for events 0xCB and 0xCC.
void Player::playSound(s32 id) {
    GameObject::playSound(id);
    if (gGameSubContext->unk168 == 0) {
        switch (id) {
            case 0xCB:
                gSfxPlayer->unk4 = 1;
                if (FIELD(s32, gGameSubContext->unk5DC, 0x24) == 7) {
                    gMusicPlayer->play(SONG_WINBOSS9, 0);
                } else {
                    gMusicPlayer->play(SONG_WINLEV, 0);
                }
                MusicPlayer_SetTempoFlag(gMusicPlayer, 0x10);
                break;
            case 0xCC:
                gSfxPlayer->unk4 = 1;
                gMusicPlayer->play(SONG_LOSELEV, 0);
                MusicPlayer_SetTempoFlag(gMusicPlayer, 0x10);
                break;
        }
    }
}

// vfunc22: the base's, with the model name "SCPGIRL" (the girl) in game mode 1.
void Player::openSounds() {
    desc->soundBank[0] = 0;
    if (gGameSettings->unk18 == 1) {
        Name8_Copy(desc->soundBank, "SCPGIRL");
    }
    GameObject::openSounds();
}

INCLUDE_RODATA("src/seg2/player", _vt.6Player);

// Whether either wheel touches something with a nonzero 0x20.
s32 Player::func_80105D48() {
    if (unk3A4.surface != NULL && unk3A4.surface->unk20 != 0) {
        return 1;
    }
    if (unk410.surface != NULL && unk410.surface->unk20 != 0) {
        return 1;
    }
    return 0;
}

// Ends the pause the player started (pause): clears the actions, resumes the music and
// the round, clears the controls and resets the held states; message 0x37.
void Player::unpause() {
    actions = 0;
    if (unk1C0 != 0) {
        RoundClock* r;
        gSoundFrontEnd->resume();
        r = gRoundClock;
        unk1C0 = 0;
        if (r->isPaused() != 0) {
            r->setPaused(0);
        }
    }
    gInputRouter->handlers[1]->clearState();
    readInputs();
    handleEvent(OBB_EV_Unpause);
}

// Whether the ground under the player is a ramp (0x8D, 0x9F, 0xA0).
s32 Player::isOnRamp() {
    s32 kind = ((AnimWorldObject*)obj)->data->getAt(anim);
    if (kind == 0x8D || kind == 0x9F || kind == 0xA0) {
        return 1;
    }
    return 0;
}

// Shows effect `id` at `a2`.
void Player::spitEffect(s8 id, s32 a2) {
    ((ParticleEffect*)findScriptEffect(id))->emit(a2, NULL, -1);
}

// Writes `str` in the "FXfont" effect.
void Player::showText(const char* str) {
    char name[8];
    ParticleEffect* fx;

    Name8_Copy(name, D_800BA63C);
    fx = (ParticleEffect*)findEffect(name);
    if (fx != NULL) {
        fx->emitText(str, (s32)this);
    }
}

void Player::func_80105F10(s32 a1) {
    if (varCount >= 30) {
        vars[29] = a1;
    }
}

// Hides the throw arrow ("GIarrow").
void Player::hideArrow() {
    char name[8];

    unk1C4 = 0;
    unk1C8 = 0;
    Name8_Copy(name, D_800BA634);
    findEffect(name)->disable();
}

// Shows the throw arrow to the right.
void Player::showArrowRight() {
    char name[8];

    unk1C4 = 0;
    unk1C8 = 1;
    Name8_Copy(name, D_800BA634);
    findEffect(name)->enable();
}

// Shows the throw arrow to the left.
void Player::showArrowLeft() {
    char name[8];

    unk1C4 = 1;
    unk1C8 = 0;
    Name8_Copy(name, D_800BA634);
    findEffect(name)->enable();
}

// Ends the pause: resumes the music and the round.
void Player::resume() {
    RoundClock* r;

    gSoundFrontEnd->resume();
    r = gRoundClock;
    unk1C0 = 0;
    if (r->isPaused() != 0) {
        r->setPaused(0);
    }
}

// Starts a pause when the round allows one: pauses the music and the round.
void Player::pause() {
    if (gRoundClock->running != 0) {
        gSoundFrontEnd->pause();
        gRoundClock->setPaused(unk1C0 = 1);
    }
}

// vfunc53: the base's.
void Player::bump(GameObject* other) {
    GameObject::bump(other);
}

// Whether the player is fast (vfunc29 above 100).
s32 Player::isFast() {
    return getMass() > 100;
}

// Whether the player can throw: not stunned (0x1D8), not in the air (flag 0x10) and with a
// behaviour of kind 0x3A in use.
s32 Player::canThrow() {
    MotionState* cur = ScriptedObject::actions[action];
    if (unk1D8 > 0) {
        return 0;
    }
    if ((flags >> 4) & 1) {
        return 0;
    }
    return cur->kind == 0x3A;
}

// Switches `model` to animation `anim`, keeping the phase of the current one.
void Model_SwitchAnim(GolAnimatedEntity* model, s32 anim, s32 blend) {
    CmbModelPartData* parts = model->animSet[0]->parts;
    f32 len = parts[model->animIndex].frames;
    f32 newLen = parts[anim].frames;
    model->playAnim(anim, blend, model->time / len * newLen, 1, 1, 1);
}

// vfunc37, vfunc36: the object manager's func_800EB57C / func_800EB5F0 (gGameObjectManager).
void Player::prevAnim() {
    gGameObjectManager->func_800EB57C();
}

void Player::nextAnim() {
    gGameObjectManager->func_800EB5F0();
}

// Whether any of the four throw actions is held (inline in the original: isPosing).
static inline s32 Player_throwing(Player* p) {
    return p->unk184 | p->unk188 | p->unk18C | p->unk190;
}

// Whether a throw can start: a target and no throw held.
static inline s32 Player_canThrow(Player* p) {
    return Player_noTarget(p) && Player_throwing(p) == 0;
}

// The throw actions: each pair releases / presses one (action 0x190, 0x18C, 0x188, 0x184),
// with its message to the player and its bit in `actions`. A press needs a target and no other
// throw held.
void Player::releasePose4() {
    if (unk190 != 0) {
        unk190 = 0;
        if (gRoundClock->isPaused() == 0) {
            handleEvent(OBB_EV_NoPose4);
        }
        actions &= ~0x40000;
    }
}

void Player::pressPose4() {
    if (Player_canThrow(this)) {
        unk190 = 1;
        if (gRoundClock->isPaused() == 0) {
            handleEvent(OBB_EV_Pose4);
        }
        actions |= 0x40000;
    }
}

void Player::releasePose3() {
    if (unk18C != 0) {
        unk18C = 0;
        if (gRoundClock->isPaused() == 0) {
            handleEvent(OBB_EV_NoPose3);
        }
        actions &= ~0x20000;
    }
}

void Player::pressPose3() {
    if (Player_canThrow(this)) {
        unk18C = 1;
        if (gRoundClock->isPaused() == 0) {
            handleEvent(OBB_EV_Pose3);
        }
        actions |= 0x20000;
    }
}

void Player::releasePose2() {
    if (unk188 != 0) {
        unk188 = 0;
        if (gRoundClock->isPaused() == 0) {
            handleEvent(OBB_EV_NoPose2);
        }
        actions &= ~0x10000;
    }
}

void Player::pressPose2() {
    if (Player_canThrow(this)) {
        unk188 = 1;
        if (gRoundClock->isPaused() == 0) {
            handleEvent(OBB_EV_Pose2);
        }
        actions |= 0x10000;
    }
}

void Player::releasePose1() {
    if (unk184 != 0) {
        unk184 = 0;
        if (gRoundClock->isPaused() == 0) {
            handleEvent(OBB_EV_NoPose1);
        }
        actions &= ~0x8000;
    }
}

void Player::pressPose1() {
    if (Player_canThrow(this)) {
        unk184 = 1;
        if (gRoundClock->isPaused() == 0) {
            handleEvent(OBB_EV_Pose1);
        }
        actions |= 0x8000;
    }
}

// Action 0x180 released: message 0x7D (0x7C when double-tapped, throwRight, only on the
// ground); a counted use in game mode 0x238 of D_80128620.
void Player::throwPowerRight() {
    unk180 = 0;
    if (gRoundClock->isPaused() == 0) {
        handleEvent(OBB_EV_ThrowPowerPaperRight);
    }
    if (gCheatCodes->noBundle != 0) {
        vars[3]++;
    }
    actions |= 0x1000;
}

void Player::throwRight() {
    unk180 = 0;
    if (!((flags >> 4) & 1)) {
        if (gRoundClock->isPaused() == 0) {
            handleEvent(OBB_EV_ThrowPaperRight);
        }
        if (gCheatCodes->noBundle != 0) {
            vars[3]++;
        }
        actions |= 0x4000;
    }
}

void Player::windUpRight() {
    unk180 = 1;
    if (gRoundClock->isPaused() == 0) {
        handleEvent(OBB_EV_ThrowPaperRightWindup);
    }
}

void Player::throwPowerLeft() {
    unk17C = 0;
    if (gRoundClock->isPaused() == 0) {
        handleEvent(OBB_EV_ThrowPowerPaperLeft);
    }
    if (gCheatCodes->noBundle != 0) {
        vars[3]++;
    }
    actions |= 0x800;
}

void Player::throwLeft() {
    unk17C = 0;
    if (!((flags >> 4) & 1)) {
        if (gRoundClock->isPaused() == 0) {
            handleEvent(OBB_EV_ThrowPaperLeft);
        }
        if (gCheatCodes->noBundle != 0) {
            vars[3]++;
        }
        actions |= 0x2000;
    }
}

void Player::windUpLeft() {
    unk17C = 1;
    if (gRoundClock->isPaused() == 0) {
        handleEvent(OBB_EV_ThrowPaperLeftWindup);
    }
}

// Sends message `msg` to the player unless the round is paused.
void Player::sendInput(s32 msg) {
    if (gRoundClock->isPaused() == 0) {
        handleEvent(msg);
    }
}

// Places the target marker ("TAR") on the screen over the aimed object (0x25C).
void Player::placeMarker() {
    if (unk25C != 0) {
        Vec3f p;
        Vec3f s;
        GameObject* mark = gObjectNameTable->find(D_800BA418);
        ((GameObject*)unk25C)->getObjectCenter(&p);
        gCameraRig->project(&p, &s);
        s.x = s.x * 32.0f / (s32)gScreenWidth - 16.0f;
        s.y = 12.0f - s.y * 24.0f / (s32)gScreenHeight;
        mark->moveTo(&s, 1);
        mark->render();
    }
}

// The nearest object within 45 units that isHouseTarget accepts.
ScriptedObject* Player::findNearHouseTarget() {
    return (ScriptedObject*)gCollisionManager->table.findNearestAround(this, isHouseTarget, 45.0f);
}

// Whether `obj` (flag 0x20) is linked to itself through its link's slot 1.
s32 Player::isHouseTarget(GameObject* obj) {
    if (!((obj->flags >> 5) & 1)) {
        return 0;
    }
    if (((ScriptedObject*)obj)->getHouse() == NULL) {
        return 0;
    }
    return ((ScriptedObject*)obj)->getHouse()->getObject(1) == obj;
}

// Whether `obj` (flag 0x20) can take a paper: its kind is not 0xE or 0xA.
s32 Player::canTakePaper(GameObject* obj) {
    s32 kind;
    if (!((obj->flags >> 5) & 1)) {
        return 0;
    }
    kind = obj->desc->objectClass;
    if (kind == 0xE) {
        return 0;
    }
    return kind != 0xA;
}

// Aims at nothing for `a1` ticks: shows the marker ("TAR").
void Player::showMarker(s32 a1) {
    unk258 = a1;
    gObjectNameTable->find(D_800BA418)->appear();
}

// vfunc42: event 8 when the player can throw, the base's, then a stop where it stands.
void Player::unfreeze() {
    Vec3f v;

    if (canThrow() != 0) {
        custom(8);
    }
    ScriptedObject::unfreeze();
    memset(&v, 0, sizeof(v));
    setMotion(&v, 0.0f);
}

// Stops the player and every paper object ("gopapr" list), after sound `a1`.
void Player::unfreezeWithPapers(s32 a1) {
    Vec3f p;
    f32 angle;
    ObjectDesc* list;
    ScriptedObject* first;
    ScriptedObject* o;

    getMotion(&p, &angle);
    gRoundClock->startSlowTime(a1);
    unfreeze();
    setMotion(&p, angle);
    list = gObjectDescDb->find(unk1E0);
    o = (ScriptedObject*)list->nextObject();
    if (o != NULL) {
        first = o;
        do {
            o->unfreeze();
            o = (ScriptedObject*)list->nextObject();
        } while (o != first && o != NULL);
    }
}

// An earthquake: removes the player from the object manager, drops the camera, plays
// "FXQUAKE" and sound 0xC4.
void Player::earthquake() {
    char name[8];

    gGameObjectManager->slamNearby(this);
    gChaseCamera->springVel += -600.0f;
    Name8_Copy(name, D_800BA504);
    findEffect(name)->enable();
    playSound(S_EARTHQ);
}

// Plays the effect `name` if it is not empty.
void Player::playEffect(const char* name) {
    if (*name != 0) {
        ((ParticleEffect*)findEffect(name))->emit(0, NULL, -1);
    }
}

// Ends a stun: camera back to 100.
void Player::endStun() {
    unk1D8 = 0;
    unk1DC = 0;
    gChaseCamera->setBlendRate(100.0f);
    clearPassThrough();
}

// Stuns the player for `t` ticks.
void Player::stun(s32 t) {
    unk1D8 = t;
    setPassThrough();
}

// Picks up a bundle of `n` papers (property 0x37, up to the property 0x38 or 0x37 maximum):
// "FXbundle". Returns 0 when full.
#ifdef NON_MATCHING
s32 Player::pickUpBundle(s32 n) {  // differs: the slot goes to $a2 (the ROM keeps it there across the call)
    s32 max;
    s32 cur;

    u8 slot;

    script->findVariableIndex(0x37);
    if (hasVar(OBB_VAR_MAXPAPERS) != 0) {
        slot = script->findVariableIndex(0x38);
    } else {
        slot = script->findVariableIndex(0x37);
    }
    max = script->varValues[slot];
    cur = getVar(OBB_VAR_PAPERS);
    if (cur >= max) {
        return 0;
    }
    {
        char name[8];
        Name8_Copy(name, D_800BA478);
        ((ParticleEffect*)findEffect(name))->emit(0, NULL, -1);
    }
    cur += n;
    if (max < cur) {
        cur = max;
    }
    setVar(OBB_VAR_PAPERS, cur);
    return 1;
}
#else
INCLUDE_ASM("src/seg2/player", pickUpBundle__6Playerl);
#endif

// Takes power-up `n` (3 and up, property 0x3A): sound 0xBF and "FXpowrup". Returns whether it
// was new.
s32 Player::takePowerup(s32 n) {
    if (n >= 3 && getVar(OBB_VAR_POWERUP) != n) {
        char name[8];
        playSound(S_POWRGT);
        setVar(OBB_VAR_POWERUP, n);
        Name8_Copy(name, D_800BA46C);
        ((ParticleEffect*)findEffect(name))->emit(0, NULL, -1);
        return 1;
    }
    return 0;
}

// The single-action presses and releases (PlayerInput::handleEvent): each sets its held
// state, its `actions` bit and sends its message.
void Player::activatePowerup() {
    unk194 = getVar(OBB_VAR_POWERUP);
    sendInput(0x77);
    actions |= 0x2000000;
}

void Player::windUpPowerup() {
    sendInput(0x76);
}

void Player::pressWheelie() {
    unk174 = 1;
    sendInput(0x75);
}

void Player::releaseLeanBack() {
    unk150 = 0;
    actions &= ~0x8000000;
    sendInput(0x74);
}

void Player::pressLeanBack() {
    unk150 = 1;
    actions |= 0x8000000;
    sendInput(0x73);
}

void Player::releaseLeanForward() {
    unk14C = 0;
    actions &= ~0x4000000;
    sendInput(0x72);
}

void Player::pressLeanForward() {
    unk14C = 1;
    actions |= 0x4000000;
    sendInput(0x71);
}

void Player::fullBunnyHop() {
    unk178 = 0;
    actions |= 0x400;
    sendInput(0x70);
}

void Player::shortBunnyHop() {
    unk178 = 0;
    actions |= 0x200;
    sendInput(0x6F);
}

void Player::windUpBunnyHop() {
    unk178 = 1;
    sendInput(0x6E);
}

void Player::releaseSkidBack() {
    unk170 = 0;
}

void Player::pressSkidBack() {
    unk170 = 1;
}

void Player::releaseSkidForward() {
    unk16C = 0;
}

void Player::pressSkidForward() {
    unk16C = 1;
}

void Player::releaseSkidRight() {
    unk168 = 0;
    actions &= ~0x20;
    sendInput(0x6D);
}

void Player::pressSkidRight() {
    unk168 = 1;
    actions |= 0x20;
    sendInput(0x6C);
}

void Player::releaseSkidLeft() {
    unk164 = 0;
    actions &= ~0x10;
    sendInput(0x6B);
}

void Player::pressSkidLeft() {
    unk164 = 1;
    actions |= 0x10;
    sendInput(0x6A);
}

void Player::releaseTurnRight() {
    unk160 = 0;
    actions &= ~0x8;
    sendInput(0x69);
}

void Player::pressTurnRight() {
    unk160 = 1;
    actions |= 0x8;
    sendInput(0x68);
}

void Player::releaseTurnLeft() {
    unk15C = 0;
    actions &= ~0x4;
    sendInput(0x67);
}

void Player::pressTurnLeft() {
    unk15C = 1;
    actions |= 0x4;
    sendInput(0x66);
}

void Player::releaseBrake() {
    unk158 = 0;
    actions &= ~0x2;
    sendInput(0x65);
}

void Player::pressBrake() {
    unk158 = 1;
    actions |= 0x2;
    sendInput(0x64);
}

void Player::releaseAccelerate() {
    unk154 = 0;
    actions &= ~0x1;
    sendInput(0x63);
}

// Action 0x154 pressed (message 0x8B): on the bike's states 0, 1, 0x40, 0x41 with a target, a
// wheelie (kind 0x49) and two effect-3 bursts.
void Player::pressAccelerate() {
    u32 state;

    unk154 = 1;
    state = this->state;
    actions |= 1;
    if (state < 2 || state == 0x40 || state == 0x41) {
        if (!Player_noTarget(this)) {
            ScriptedObject::perform(0x49, 10);
            handleEvent(OBB_EV_Stand);
            spitEffect(3, (s32)this);
            spitEffect(3, (s32)this);
        }
    }
}

Player::~Player() {
    gPlayer = NULL;
}

// vfunc24: keeps the power-up (property 0x3A) in the game context, then the base's.
void Player::release() {
    GameSubContext* ctx = gGameSubContext;
    ctx->unkE0 = getVar(OBB_VAR_POWERUP);
    ScriptedObject::release();
}

// vfunc60: the stick, then the throw arrows.
void Player::setStick(s32 a1, f32 x, f32 y) {
    unk1D0 = x;
    unk1D4 = y;
    updateArrows();
}

// vfunc57: the base's, then a fresh round state (flag 0x200).
void Player::reset() {
    ScriptedObject::reset();
    speed = 0;
    unk22C = 0.0f;
    unk230 = 0.0f;
    unk23C.x = 0.0f;
    unk23C.y = 0.0f;
    unk23C.z = 0.0f;
    unk248.x = 0.0f;
    unk248.y = 0.0f;
    unk248.z = 0.0f;
    unk258 = 0;
    unk25C = 0;
    unk238 = 0;
    actions = 0;
    flags |= 0x200;
}

// Shows a trick's label and points ("+%d", "%d") on the HUD (gUiManager).
void TrickCounter::func_80107500(const char* lbl, s32 a2, s32 a3) {
    UiManager* hud = gUiManager;
    char buf[0x18];

    shown = a2;
    unk2C = a3;
    label = lbl;
    hud->setTrickName(lbl);
    if (shown != 0) {
        sprintf(buf, D_800BA384, shown);
    } else {
        buf[0] = 0;
    }
    hud->setTrickPoints(buf);
    if (unk2C != 0) {
        sprintf(buf, D_800BA388, unk2C);
    } else {
        buf[0] = 0;
    }
    hud->setTrickScore(buf);
}

// The out-of-line copies of TrickCounter's in-class members (types/player.h), which the original
// emits here through #pragma implementation; driving_motion calls startJump. Written as free
// functions with the members' linker names while the header's bodies can't be emitted here (the
// vtable is a stub).
void TrickCounter_startJump(TrickCounter* t) {
    t->turns[3] = 0;
    t->turns[2] = 0;
    t->turns[1] = 0;
    t->turns[0] = 0;
    t->angle[0] = t->angle[1] = 0.0f;
    t->rate[0] = t->rate[1] = 1.0f;
}

TrickCounter* TrickCounter_construct(TrickCounter* t) {
    t->turns[0] = 0;
    t->turns[1] = 0;
    t->turns[2] = 0;
    t->turns[3] = 0;
    t->angle[0] = 0.0f;
    t->angle[1] = 0.0f;
    t->rate[0] = 0.0f;
    t->rate[1] = 0.0f;
    t->label = NULL;
    t->points = 0;
    return t;
}

// Accessors (inline in the original header, emitted here in reverse order of definition).

void Player::func_80107604(Vec3f* out) {
    *out = unk50C;
}

void Player::func_80107624(Vec3f* out) {
    *out = unk500;
}

s32 Player::isArrowRight() {
    return unk1C8;
}

s32 Player::isArrowLeft() {
    return unk1C4;
}

void Player::func_8010765C(s32 v) {
    unk1CC = v;
}

s32 Player::func_80107664() {
    return unk1CC;
}

void Player::addActions(u32 bits) {
    actions |= bits;
}

void Player::clearActions() {
    actions = 0;
}

u32 Player::getActions() {
    return actions;
}

s32 Player::func_80107694() {
    return unk4FC;
}

s32 Player::getSmashDamage() {
    return unk4F4;
}

s32 Player::getSlamDamage() {
    return unk4F0;
}

s32 Player::getHitDamage() {
    return unk4EC;
}

s32 Player::getBumpDamage() {
    return unk4E8;
}

GroundProbe* Player::getProbe5() {
    return &unk47C;
}

GroundProbe* Player::getProbe4() {
    return &unk410;
}

GroundProbe* Player::getProbe3() {
    return &unk3A4;
}

GroundProbe* Player::getProbe2() {
    return &unk338;
}

GroundProbe* Player::getProbe1() {
    return &unk2CC;
}

GroundProbe* Player::getProbe0() {
    return &unk260;
}

s32 Player::getStunTime() {
    return unk1D8;
}

void Player::func_8010770C(f32 v) {
    unk230 = v;
}

f32 Player::func_80107714() {
    return unk230;
}

void Player::func_80107720(Vec3f* v) {
    unk248 = *v;
}

void Player::func_80107740(Vec3f* out) {
    *out = unk248;
}

void Player::func_80107760(Vec3f* v) {
    unk23C = *v;
}

void Player::func_80107780(Vec3f* out) {
    *out = unk23C;
}

f32 Player::func_801077A0() {
    return unk22C;
}

void Player::func_801077AC(f32 v) {
    unk22C = v;
}

s32 Player::func_801077B4() {
    return unk238;
}

f32 Player::getStickY() {
    return unk1D4;
}

f32 Player::getStickX() {
    return unk1D0;
}

s32 Player::isSkidTurning() {
    return Player_turning(this);
}

void Player::func_801077FC() {
    unk1B8 = 0;
}

void Player::func_80107804() {
    unk1B8 = 1;
}

void Player::func_80107810() {
    unk1B4 = 0;
}

void Player::func_80107818() {
    unk1B4 = 1;
}

void Player::func_80107824(s32 v) {
    unk1BC = v;
}

void Player::func_8010782C(s32 v) {
    unk1B0 = v;
}

void Player::setWheelieHeld(s32 v) {
    unk174 = v;
}

void Player::func_8010783C(s32 v) {
    unk19C = v;
    if (v != 0) {
        func_80107810();
    }
}

void Player::func_80107860(s32 v) {
    unk198 = v;
    if (v != 0) {
        func_80107810();
    }
}

CollideObject* Player::func_80107884() {
    return unk234;
}

void Player::func_80107890(CollideObject* v) {
    unk234 = v;
}

s32 Player::isInputLocked() {
    return unk1C0;
}

s32 Player::func_801078A4() {
    return unk1B8;
}

s32 Player::func_801078B0() {
    return unk1B4;
}

s32 Player::func_801078BC() {
    return state == 0x33;
}

s32 Player::hasNoTarget() {
    return Player_noTarget(this);
}

s32 Player::func_801078E8() {
    return unk19C == 0 && unk198 == 0;
}

s32 Player::func_80107904() {
    return unk1A4;
}

s32 Player::func_80107910() {
    return unk1A0;
}

s32 Player::func_8010791C() {
    return unk19C;
}

s32 Player::func_80107928() {
    return unk198;
}

s32 Player::isPosing() {
    return Player_throwing(this);
}

s32 Player::isPose4Held() {
    return unk190;
}

s32 Player::isPose3Held() {
    return unk18C;
}

s32 Player::isPose2Held() {
    return unk188;
}

s32 Player::isPose1Held() {
    return unk184;
}

s32 Player::isThrowRightHeld() {
    return unk180;
}

s32 Player::isThrowLeftHeld() {
    return unk17C;
}

s32 Player::isBunnyHopHeld() {
    return unk178;
}

s32 Player::isWheelieHeld() {
    return unk174;
}

s32 Player::isSkidBackHeld() {
    return unk170;
}

s32 Player::isSkidForwardHeld() {
    return unk16C;
}

s32 Player::isSkidRightHeld() {
    return unk168;
}

s32 Player::isSkidLeftHeld() {
    return unk164;
}

s32 Player::isTurnRightHeld() {
    return unk160;
}

s32 Player::isTurnLeftHeld() {
    return unk15C;
}

s32 Player::isBrakeHeld() {
    return unk158;
}

s32 Player::isAccelerateHeld() {
    return unk154;
}

s32 Player::exists() {
    return gPlayer != NULL;
}

Player* Player::get() {
    return gPlayer;
}
