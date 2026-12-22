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
#include "ids/objects.h"
#include "ids/tokens/obb.h"
#include "ids/tokens/pgb.h"

// Words of other owners' objects that their headers do not have yet (reported).

// An unused "NULL" of a header's inline function.
static inline const char* nullName() {
    return "NULL";
}

// The tricks, best first: name, label, the quarter turns they take in each direction, points, seconds.
Trick gTricks[137] = {
    { "WAY", "CHEATER", { 0, 0, 0, 79 }, 13, 1 },
    { "NO WAY", "CHEATER", { 0, 0, 79, 0 }, 13, 1 },
    { "CHEAT", "IMPOSSIBLE", { 79, 0, 0, 0 }, 12, 1 },
    { "CHEAT", "IMPOSSIBLE", { 0, 79, 0, 0 }, 12, 1 },
    { "CMON", "INHUMAN", { 0, 0, 0, 40 }, 324, 2 },
    { "CMON", "INHUMAN", { 0, 0, 40, 0 }, 312, 2 },
    { "CHEAP", "UNLIKELY", { 39, 0, 0, 0 }, 274, 4 },
    { "CHEAP", "UNLIKELY", { 0, 39, 0, 0 }, 268, 4 },
    { "RULER", "KING%CSPIN", { 0, 0, 0, 28 }, 8000, 15 },
    { "RULER", "KING%CSPIN", { 0, 0, 28, 0 }, 8000, 15 },
    { "OH YEA", "PSYCHO%CSPIN", { 0, 0, 0, 24 }, 7000, 14 },
    { "OH YEAH", "PSYCHO%CSPIN", { 0, 0, 24, 0 }, 7000, 14 },
    { "OH MY", "UNREAL%CSPIN", { 0, 0, 0, 20 }, 6000, 13 },
    { "OH MY", "UNREAL%CSPIN", { 0, 0, 20, 0 }, 6000, 13 },
    { "EMPEROR", "KING%CWHIRL", { 0, 27, 14, 0 }, 5000, 12 },
    { "EMPEROR", "KING%CWHIRL", { 27, 0, 0, 14 }, 5000, 12 },
    { "EMPEROR", "KING%CWHIRL", { 0, 27, 0, 14 }, 5000, 12 },
    { "EMPEROR", "KING%CWHIRL", { 27, 0, 14, 0 }, 5000, 12 },
    { "TZAR", "KING%C90", { 0, 27, 2, 0 }, 4500, 11 },
    { "TZAR", "KING%C90", { 27, 0, 0, 2 }, 4500, 11 },
    { "TZAR", "KING%C90", { 0, 27, 0, 2 }, 4500, 11 },
    { "TZAR", "KING%C90", { 27, 0, 2, 0 }, 4500, 11 },
    { "DA KING", "KING%CFRONT", { 27, 0, 0, 0 }, 4000, 10 },
    { "THE KING", "KING%CBACK", { 0, 27, 0, 0 }, 4000, 10 },
    { "YOWZA", "QUAD%CSPIN", { 0, 0, 0, 16 }, 4000, 10 },
    { "WOWZA", "QUAD%CSPIN", { 0, 0, 16, 0 }, 4000, 10 },
    { "KOOKY", "PSYCHO%CWHIRL", { 0, 23, 12, 0 }, 3000, 10 },
    { "KOOKY", "PSYCHO%CWHIRL", { 23, 0, 0, 12 }, 3000, 10 },
    { "KOOKY", "PSYCHO%CWHIRL", { 0, 23, 0, 12 }, 3000, 10 },
    { "KOOKY", "PSYCHO%CWHIRL", { 23, 0, 12, 0 }, 3000, 10 },
    { "CRAZY", "PSYCHO%C90", { 0, 23, 2, 0 }, 2500, 9 },
    { "CRAZY", "PSYCHO%C90", { 23, 0, 0, 2 }, 2500, 9 },
    { "CRAZY", "PSYCHO%C90", { 0, 23, 0, 2 }, 2500, 9 },
    { "CRAZY", "PSYCHO%C90", { 23, 0, 2, 0 }, 2500, 9 },
    { "MASSIVE", "PSYCHO%CFRONT", { 23, 0, 0, 0 }, 2000, 8 },
    { "YIKES", "PSYCHO%CBACK", { 0, 23, 0, 0 }, 2000, 8 },
    { "YEEHA", "UNREAL%CWHIRL", { 0, 19, 10, 0 }, 1500, 8 },
    { "YEEHA", "UNREAL%CWHIRL", { 19, 0, 0, 10 }, 1500, 8 },
    { "YEEHA", "UNREAL%CWHIRL", { 0, 19, 0, 10 }, 1500, 8 },
    { "YEEHA", "UNREAL%CWHIRL", { 19, 0, 10, 0 }, 1500, 8 },
    { "WICKED", "TRIPLE%CLEFT", { 0, 0, 0, 12 }, 1500, 6 },
    { "FREAKED", "TRIPLE%CRIGHT", { 0, 0, 12, 0 }, 1500, 6 },
    { "AWESOME", "UNREAL%C90", { 0, 19, 2, 0 }, 1100, 7 },
    { "AWESOME", "UNREAL%C90", { 19, 0, 0, 2 }, 1100, 7 },
    { "AWESOME", "UNREAL%C90", { 0, 19, 0, 2 }, 1100, 7 },
    { "AWESOME", "UNREAL%C90", { 19, 0, 2, 0 }, 1100, 7 },
    { "TUBULAR", "UNREAL%CFRONT", { 19, 0, 0, 0 }, 1000, 6 },
    { "SEXY", "UNREAL%CBACK", { 0, 19, 0, 0 }, 1000, 6 },
    { "ZOINKS", "QUAD%CWHIRL", { 0, 15, 8, 0 }, 1000, 6 },
    { "ZOINKS", "QUAD%CWHIRL", { 15, 0, 0, 8 }, 1000, 6 },
    { "ZOINKS", "QUAD%CWHIRL", { 0, 15, 0, 8 }, 1000, 6 },
    { "ZOINKS", "QUAD%CWHIRL", { 15, 0, 8, 0 }, 1000, 6 },
    { "JIMINY", "QUAD%C90", { 0, 15, 2, 0 }, 600, 5 },
    { "JIMINY", "QUAD%C90", { 15, 0, 0, 2 }, 600, 5 },
    { "JIMINY", "QUAD%C90", { 0, 15, 0, 2 }, 600, 5 },
    { "JIMINY", "QUAD%C90", { 15, 0, 2, 0 }, 600, 5 },
    { "AMAZING", "TRIPLE%CWHIRL", { 0, 11, 6, 0 }, 500, 5 },
    { "AMAZING", "TRIPLE%CWHIRL", { 11, 0, 0, 6 }, 500, 5 },
    { "AMAZING", "TRIPLE%CWHIRL", { 0, 11, 0, 6 }, 500, 5 },
    { "AMAZING", "TRIPLE%CWHIRL", { 11, 0, 6, 0 }, 500, 5 },
    { "WOOHAH", "QUAD%CFRONT", { 15, 0, 0, 0 }, 500, 4 },
    { "HOOHAH", "QUAD%CBACK", { 0, 15, 0, 0 }, 500, 4 },
    { "MONSTER", "LEFT%CLEFT", { 0, 0, 0, 8 }, 500, 4 },
    { "MAX", "RIGHT%CRIGHT", { 0, 0, 8, 0 }, 500, 4 },
    { "TERRIFIC", "TRIPLE%C90", { 0, 11, 2, 0 }, 400, 4 },
    { "TERRIFIC", "TRIPLE%C90", { 11, 0, 0, 2 }, 400, 4 },
    { "TERRIFIC", "TRIPLE%C90", { 0, 11, 0, 2 }, 400, 4 },
    { "TERRIFIC", "TRIPLE%C90", { 11, 0, 2, 0 }, 400, 4 },
    { "WOOHAHA", "DBL%CWHIRL", { 0, 7, 4, 0 }, 400, 3 },
    { "WOOHAHA", "DBL%CWHIRL", { 0, 7, 0, 4 }, 400, 3 },
    { "WOOHAHA", "DBL%CWHIRL", { 7, 0, 4, 0 }, 400, 3 },
    { "WOOHAHA", "DBL%CWHIRL", { 7, 0, 0, 4 }, 400, 3 },
    { "QUEEN", "MONICA", { 7, 7, 2, 2 }, 500, 3 },
    { "COR", "SCOTT", { 7, 3, 2, 2 }, 500, 3 },
    { "DA BOSS", "KERRY", { 7, 7, 1, 1 }, 500, 3 },
    { "WRIGHT", "BOB", { 7, 7, 2, 0 }, 500, 3 },
    { "MEOW", "KITREN", { 7, 7, 0, 2 }, 500, 3 },
    { "FREAKY", "MORTY", { 7, 7, 0, 0 }, 500, 3 },
    { "WEIRD", "ANDREW", { 7, 0, 2, 2 }, 500, 3 },
    { "MOTHER", "MARY ANN", { 7, 0, 1, 1 }, 500, 3 },
    { "GOLLY", "CARTER", { 0, 7, 2, 2 }, 500, 3 },
    { "JEEPERS", "JEREMY", { 0, 7, 1, 1 }, 500, 3 },
    { "GOSH", "JACKSON", { 0, 0, 7, 7 }, 500, 3 },
    { "OH BABY", "RILEY", { 0, 0, 7, 3 }, 500, 3 },
    { "ZOUNDS", "NOFSINGER", { 0, 0, 3, 7 }, 500, 3 },
    { "ZOUND", "CHADD", { 3, 3, 4, 4 }, 500, 3 },
    { "HOOT", "RAY", { 3, 3, 3, 3 }, 500, 3 },
    { "GOES TO 11", "NIGEL", { 3, 3, 2, 2 }, 500, 3 },
    { "BEGORAH", "COLLEEN", { 3, 3, 4, 0 }, 500, 3 },
    { "JIGGLY", "BILL", { 3, 3, 2, 0 }, 500, 3 },
    { "YES", "BRIDGET", { 3, 3, 0, 4 }, 500, 3 },
    { "BABY DAD", "CARYN", { 3, 3, 0, 2 }, 500, 3 },
    { "HACKY", "ADISAK", { 3, 0, 4, 4 }, 500, 3 },
    { "BAD BOY", "JON", { 3, 0, 3, 3 }, 500, 3 },
    { "WHOOP ME", "CORY", { 3, 0, 2, 2 }, 500, 3 },
    { "SUPREME", "DWIGHT", { 3, 0, 2, 1 }, 500, 3 },
    { "DEWEY", "AYANNA", { 3, 0, 1, 2 }, 500, 3 },
    { "PLEASE", "ERIC", { 0, 3, 7, 3 }, 500, 3 },
    { "FAT TIRE", "CHRIS", { 0, 3, 4, 4 }, 500, 3 },
    { "PERKY", "CEF", { 0, 3, 3, 3 }, 500, 3 },
    { "BEASTED", "DAVE", { 0, 3, 2, 2 }, 500, 3 },
    { "WIGGLY", "JON", { 0, 3, 2, 1 }, 500, 3 },
    { "ZOUNDZ", "MIKE", { 0, 3, 1, 2 }, 500, 3 },
    { "NOT ME", "BRIAN", { 2, 2, 2, 2 }, 500, 3 },
    { "CLEE", "MATT", { 3, 3, 0, 0 }, 500, 3 },
    { "RULES", "TOM", { 0, 0, 4, 4 }, 500, 3 },
    { "HAMMER", "JERRY", { 0, 0, 4, 3 }, 500, 3 },
    { "FREAKO", "KEVMO", { 0, 0, 3, 4 }, 500, 3 },
    { "TOUCH THIS", "DAMION", { 0, 0, 3, 3 }, 500, 3 },
    { "BABY", "TRIPLE%CFRONT", { 11, 0, 0, 0 }, 300, 3 },
    { "MOMMA", "TRIPLE%CBACK", { 0, 11, 0, 0 }, 300, 3 },
    { "RIGHT ON", "DOUBLE%C90", { 7, 0, 0, 2 }, 300, 2 },
    { "RIGHT ON", "DOUBLE%C90", { 7, 0, 2, 0 }, 300, 2 },
    { "RAD", "DOUBLE%C90", { 0, 7, 0, 2 }, 300, 2 },
    { "WOW", "DOUBLE%C90", { 0, 7, 2, 0 }, 300, 2 },
    { "POSH", "540", { 0, 0, 6, 0 }, 250, 2 },
    { "POSH", "540", { 0, 0, 0, 6 }, 250, 2 },
    { "WOOHOO", "WHIRL%CPLUS", { 3, 0, 0, 4 }, 250, 2 },
    { "WOOHOO", "WHIRL%CPLUS", { 0, 3, 4, 0 }, 250, 2 },
    { "WOOHOO", "WHIRL%CPLUS", { 3, 0, 4, 0 }, 250, 2 },
    { "WOOHOO", "WHIRL%CPLUS", { 0, 3, 0, 4 }, 250, 2 },
    { "TASTY", "DOUBLE%CFRONT", { 7, 0, 0, 0 }, 200, 2 },
    { "YUMMY", "DOUBLE%CBACK", { 0, 7, 0, 0 }, 200, 2 },
    { "WHOA", "WHIRL%CLEFT", { 3, 0, 0, 2 }, 200, 2 },
    { "WHOO", "WHIRL%CRIGHT", { 3, 0, 2, 0 }, 200, 2 },
    { "TREAT", "BACK%CLEFT", { 0, 3, 0, 2 }, 200, 2 },
    { "SWEET", "BACK%CRIGHT", { 0, 3, 2, 0 }, 200, 2 },
    { "DIZZY", "LEFT%CSPIN", { 0, 0, 0, 4 }, 200, 2 },
    { "SPINNIN", "RIGHT%CSPIN", { 0, 0, 4, 0 }, 200, 2 },
    { "NICE", "FRONT%CFLIP", { 3, 0, 0, 0 }, 100, 1 },
    { "COOL", "BACK%CFLIP", { 0, 3, 0, 0 }, 100, 1 },
    { "YEAH", "LEFT%C3/4", { 0, 0, 0, 3 }, 100, 1 },
    { "YEA", "RIGHT%C3/4", { 0, 0, 3, 0 }, 100, 1 },
    { "YAY", "LEFT%C180", { 0, 0, 0, 2 }, 50, 0 },
    { "WOO", "RIGHT%C180", { 0, 0, 2, 0 }, 50, 0 },
    { "GOOD", "LEFTIE", { 0, 0, 0, 1 }, 25, 0 },
    { "NEAT", "RITIE\t", { 0, 0, 1, 0 }, 25, 0 },
};

s32 gTrickCount = 137;
s32 gRidingSoundDelay = 0;
Player* gPlayer = NULL;
// Ground points around the player that event 18 levels it on (right, left, front, back).
Vec3f gPlayerRightPoint = { 0.0f, 0.0f, 0.0f };
Vec3f gPlayerLeftPoint = { 0.0f, 0.0f, 0.0f };
Vec3f gPlayerFrontPoint = { 0.0f, 0.0f, 0.0f };
Vec3f gPlayerBackPoint = { 0.0f, 0.0f, 0.0f };

// The name of the pose held, for the score display.
static char sPoseName[48];

static inline s32 Vec_isZero(Vec3f* v) {
    s32 zero = FALSE;

    if (v->x == 0.0f && v->y == 0.0f && v->z == 0.0f) {
        zero = TRUE;
    }
    return zero;
}

static inline void Vec_add(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Vec_sub(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Vec_cross(Vec3f* a, Vec3f* b, Vec3f* out) {
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

// out = a + b * s.
static inline void Vec_addScaled(Vec3f* out, Vec3f* a, Vec3f* b, f32 s) {
    Vec3f scaled;
    scaled.x = b->x * s;
    scaled.y = b->y * s;
    scaled.z = b->z * s;
    Vec_add(out, a, &scaled);
}

static inline void Vec_scaleBy(Vec3f* v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

// Drops `p` onto the ground under it (probe 0x3A4) when there is one.
static inline void Player_dropCorner(Player* pl, Vec3f* p) {
    pl->frontProbe.onGround = 0;
    pl->frontProbe.pos = *p;
    if (gWorldCollision->followGround(&pl->frontProbe)) {
        *p = pl->frontProbe.ground;
    }
}

static inline void Vec_addTo(Vec3f* p, Vec3f* d) {
    p->x = d->x + p->x;
    p->y = d->y + p->y;
    p->z = d->z + p->z;
}

static inline GameSubContext* subContext() {
    return gGameSubContext;
}

Player* Player::get() {
    return gPlayer;
}

s32 Player::exists() {
    return gPlayer != NULL;
}

s32 Player::isAccelerateHeld() {
    return accelerateHeld;
}

s32 Player::isBrakeHeld() {
    return brakeHeld;
}

s32 Player::isTurnLeftHeld() {
    return turnLeftHeld;
}

s32 Player::isTurnRightHeld() {
    return turnRightHeld;
}

s32 Player::isSkidLeftHeld() {
    return skidLeftHeld;
}

s32 Player::isSkidRightHeld() {
    return skidRightHeld;
}

s32 Player::isSkidForwardHeld() {
    return skidForwardHeld;
}

s32 Player::isSkidBackHeld() {
    return skidBackHeld;
}

s32 Player::isWheelieHeld() {
    return wheelieHeld;
}

s32 Player::isBunnyHopHeld() {
    return bunnyHopHeld;
}

s32 Player::isThrowLeftHeld() {
    return throwLeftHeld;
}

s32 Player::isThrowRightHeld() {
    return throwRightHeld;
}

s32 Player::isPose1Held() {
    return pose1Held;
}

s32 Player::isPose2Held() {
    return pose2Held;
}

s32 Player::isPose3Held() {
    return pose3Held;
}

s32 Player::isPose4Held() {
    return pose4Held;
}

s32 Player::isPosing() {
    return pose1Held | pose2Held | pose3Held | pose4Held;
}

s32 Player::hasFrontContact() {
    return frontContact;
}

s32 Player::hasBackContact() {
    return backContact;
}

s32 Player::isFrontGrounded() {
    return frontGrounded;
}

s32 Player::isBackGrounded() {
    return backGrounded;
}

s32 Player::hasNoContact() {
    return backContact == 0 && frontContact == 0;
}

s32 Player::isAirborne() {
    return backGrounded == 0 && frontGrounded == 0;
}

s32 Player::isStanding() {
    return state == 0x33;
}

s32 Player::isPoseArmed() {
    return poseArmed;
}

s32 Player::isShadowVisible() {
    return shadowVisible;
}

s32 Player::isLooking() {
    return looking;
}

void Player::setGroundObject(CollideObject* v) {
    groundObject = v;
}

CollideObject* Player::getGroundObject() {
    return groundObject;
}

void Player::setFrontContact(s32 v) {
    frontContact = v;
    if (v != 0) {
        disarmPose();
    }
}

void Player::setBackContact(s32 v) {
    backContact = v;
    if (v != 0) {
        disarmPose();
    }
}

void Player::setWheelieHeld(s32 v) {
    wheelieHeld = v;
}

void Player::func_8010782C(s32 v) {
    unk1B0 = v;
}

void Player::setTurbo(s32 v) {
    turbo = v;
}

void Player::armPose() {
    poseArmed = 1;
}

void Player::disarmPose() {
    poseArmed = 0;
}

void Player::showShadow() {
    shadowVisible = 1;
}

void Player::hideShadow() {
    shadowVisible = 0;
}

s32 Player::isSkidTurning() {
    return skidLeftHeld != 0 || skidRightHeld != 0;
}

f32 Player::getStickX() {
    return stickX;
}

f32 Player::getStickY() {
    return stickY;
}

s32 Player::getPoseTime() {
    return poseTime;
}

void Player::setLean(f32 v) {
    lean = v;
}

f32 Player::getLean() {
    return lean;
}

void Player::func_80107780(Vec3f* out) {
    *out = unk23C;
}

void Player::func_80107760(Vec3f* v) {
    unk23C = *v;
}

void Player::func_80107740(Vec3f* out) {
    *out = unk248;
}

void Player::func_80107720(Vec3f* v) {
    unk248 = *v;
}

f32 Player::getPitchRate() {
    return pitchRate;
}

void Player::setPitchRate(f32 v) {
    pitchRate = v;
}

s32 Player::getStunTime() {
    return stunTime;
}

GroundProbe* Player::getProbe0() {
    return &frontObjectProbe;
}

GroundProbe* Player::getProbe1() {
    return &backObjectProbe;
}

GroundProbe* Player::getProbe2() {
    return &unk338;
}

GroundProbe* Player::getProbe3() {
    return &frontProbe;
}

GroundProbe* Player::getProbe4() {
    return &backProbe;
}

GroundProbe* Player::getProbe5() {
    return &headProbe;
}

s32 Player::getBumpDamage() {
    return bumpDamage;
}

s32 Player::getHitDamage() {
    return hitDamage;
}

s32 Player::getSlamDamage() {
    return slamDamage;
}

s32 Player::getSmashDamage() {
    return smashDamage;
}

s32 Player::func_80107694() {
    return unk4FC;
}

u32 Player::getActions() {
    return actions;
}

void Player::clearActions() {
    actions = 0;
}

void Player::addActions(u32 bits) {
    actions |= bits;
}

s32 Player::hasBounced() {
    return bounced;
}

void Player::setBounced(s32 v) {
    bounced = v;
}

s32 Player::isArrowLeft() {
    return arrowLeft;
}

s32 Player::isArrowRight() {
    return arrowRight;
}

void Player::getPathDir(Vec3f* out) {
    *out = pathDir;
}

void Player::getNearPathPoint(Vec3f* out) {
    *out = nearPathPoint;
}

TrickCounter::TrickCounter() {
    turns[0] = 0;
    turns[1] = 0;
    turns[2] = 0;
    turns[3] = 0;
    angle[0] = 0.0f;
    angle[1] = 0.0f;
    rate[0] = 0.0f;
    rate[1] = 0.0f;
    label = NULL;
    points = 0;
}

// Starts a jump: no turns, angles 0, rates 1.
void TrickCounter::startJump() {
    turns[3] = 0;
    turns[2] = 0;
    turns[1] = 0;
    turns[0] = 0;
    angle[0] = angle[1] = 0.0f;
    rate[0] = rate[1] = 1.0f;
}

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
s32 TrickCounter::award() {
    s32 pts = 0;

    if (turns[2] > 0 && angle[1] > 1.0471976f) {
        turns[2]++;
    } else if (turns[3] > 0 && angle[1] < 0.5235988f) {
        turns[3]++;
    }
    if ((turns[0] | turns[1] | turns[2] | turns[3]) != 0) {
        for (s32 i = 0; i < gTrickCount; i++) {
            s32 forward = gTricks[i].count[0];
            if (turns[0] >= forward && turns[1] >= gTricks[i].count[1] && turns[2] >= gTricks[i].count[2] &&
                turns[3] >= gTricks[i].count[3]) {
                pts = gTricks[i].points;
                gRoundClock->addSecondsWhileRunning(gTricks[i].seconds);
                showAward(gTricks[i].label, pts, gTricks[i].seconds);
                name = gTricks[i].name;
                break;
            }
        }
    }
    points += pts;
    return pts;
}

// Shows a trick's label and points ("+%d", "%d") on the HUD (gUiManager).
void TrickCounter::showAward(const char* lbl, s32 a2, s32 a3) {
    UiManager* hud = gUiManager;
    char buf[24];

    shown = a2;
    shownSeconds = a3;
    label = lbl;
    hud->setTrickName(lbl);
    if (shown != 0) {
        sprintf(buf, "+%d", shown);
    } else {
        buf[0] = 0;
    }
    hud->setTrickPoints(buf);
    if (shownSeconds != 0) {
        sprintf(buf, "%d", shownSeconds);
    } else {
        buf[0] = 0;
    }
    hud->setTrickTime(buf);
}

// The base's, then a fresh round state (GAMEOBJ_PLAYER).
void Player::reset() {
    ScriptedObject::reset();
    speed = 0;
    lean = 0.0f;
    pitchRate = 0.0f;
    unk23C.x = 0.0f;
    unk23C.y = 0.0f;
    unk23C.z = 0.0f;
    unk248.x = 0.0f;
    unk248.y = 0.0f;
    unk248.z = 0.0f;
    aimTime = 0;
    aimTarget = NULL;
    poseTime = 0;
    actions = 0;
    flags |= GAMEOBJ_PLAYER;
}

// The stick, then the throw arrows.
void Player::setStick(s32 a1, f32 x, f32 y) {
    stickX = x;
    stickY = y;
    updateArrows();
}

// Keeps the power-up (property 0x3A) in the game context, then the base's.
void Player::release() {
    GameSubContext* ctx = gGameSubContext;
    ctx->savedPowerUp = getVar(OBB_VAR_POWERUP);
    ScriptedObject::release();
}

Player::~Player() {
    gPlayer = NULL;
}

// Action 0x154 pressed (message 0x8B): on the bike's states 0, 1, 0x40, 0x41 on the ground, a
// turbo push (kind 0x49) and two effect-3 bursts.
void Player::pressAccelerate() {
    u32 state;

    accelerateHeld = 1;
    state = this->state;
    actions |= PLAYERACT_ACCELERATE;
    if (state < 2 || state == 0x40 || state == 0x41) {
        if (!isAirborne()) {
            ScriptedObject::perform(0x49, 10);
            handleEvent(OBB_EV_Stand);
            spitEffect(3, this);
            spitEffect(3, this);
        }
    }
}

void Player::releaseAccelerate() {
    accelerateHeld = 0;
    actions &= ~PLAYERACT_ACCELERATE;
    sendInput(OBB_EV_NoAccelerate);
}

void Player::pressBrake() {
    brakeHeld = 1;
    actions |= PLAYERACT_BRAKE;
    sendInput(OBB_EV_Brake);
}

void Player::releaseBrake() {
    brakeHeld = 0;
    actions &= ~PLAYERACT_BRAKE;
    sendInput(OBB_EV_NoBrake);
}

void Player::pressTurnLeft() {
    turnLeftHeld = 1;
    actions |= PLAYERACT_TURN_LEFT;
    sendInput(OBB_EV_TurnLeft);
}

void Player::releaseTurnLeft() {
    turnLeftHeld = 0;
    actions &= ~PLAYERACT_TURN_LEFT;
    sendInput(OBB_EV_NoTurnLeft);
}

void Player::pressTurnRight() {
    turnRightHeld = 1;
    actions |= PLAYERACT_TURN_RIGHT;
    sendInput(OBB_EV_TurnRight);
}

void Player::releaseTurnRight() {
    turnRightHeld = 0;
    actions &= ~PLAYERACT_TURN_RIGHT;
    sendInput(OBB_EV_NoTurnRight);
}

void Player::pressSkidLeft() {
    skidLeftHeld = 1;
    actions |= PLAYERACT_SKID_LEFT;
    sendInput(OBB_EV_SkidTurnLeft);
}

void Player::releaseSkidLeft() {
    skidLeftHeld = 0;
    actions &= ~PLAYERACT_SKID_LEFT;
    sendInput(OBB_EV_NoSkidTurnLeft);
}

void Player::pressSkidRight() {
    skidRightHeld = 1;
    actions |= PLAYERACT_SKID_RIGHT;
    sendInput(OBB_EV_SkidTurnRight);
}

void Player::releaseSkidRight() {
    skidRightHeld = 0;
    actions &= ~PLAYERACT_SKID_RIGHT;
    sendInput(OBB_EV_NoSkidTurnRight);
}

void Player::pressSkidForward() {
    skidForwardHeld = 1;
}

void Player::releaseSkidForward() {
    skidForwardHeld = 0;
}

void Player::pressSkidBack() {
    skidBackHeld = 1;
}

void Player::releaseSkidBack() {
    skidBackHeld = 0;
}

void Player::windUpBunnyHop() {
    bunnyHopHeld = 1;
    sendInput(OBB_EV_BunnyHopWindup);
}

void Player::shortBunnyHop() {
    bunnyHopHeld = 0;
    actions |= PLAYERACT_SHORT_HOP;
    sendInput(OBB_EV_ShortBunnyHop);
}

void Player::fullBunnyHop() {
    bunnyHopHeld = 0;
    actions |= PLAYERACT_FULL_HOP;
    sendInput(OBB_EV_FullBunnyHop);
}

void Player::pressLeanForward() {
    leanForwardHeld = 1;
    actions |= PLAYERACT_LEAN_FORWARD;
    sendInput(OBB_EV_LeanForward);
}

void Player::releaseLeanForward() {
    leanForwardHeld = 0;
    actions &= ~PLAYERACT_LEAN_FORWARD;
    sendInput(OBB_EV_NoLeanForward);
}

void Player::pressLeanBack() {
    leanBackHeld = 1;
    actions |= PLAYERACT_LEAN_BACK;
    sendInput(OBB_EV_LeanBackward);
}

void Player::releaseLeanBack() {
    leanBackHeld = 0;
    actions &= ~PLAYERACT_LEAN_BACK;
    sendInput(OBB_EV_NoLeanBackward);
}

void Player::pressWheelie() {
    wheelieHeld = 1;
    sendInput(OBB_EV_Wheelie);
}

void Player::windUpPowerup() {
    sendInput(OBB_EV_PowerupWindup);
}

// The single-action presses and releases (PlayerInput::handleEvent): each sets its held
// state, its `actions` bit and sends its message.
void Player::activatePowerup() {
    usedPowerup = getVar(OBB_VAR_POWERUP);
    sendInput(OBB_EV_ActivatePowerup);
    actions |= PLAYERACT_USE_POWERUP;
}

// Whether a pose can start: airborne and no pose held.
static inline s32 Player_canPose(Player* p) {
    return p->isAirborne() && p->isPosing() == 0;
}

// Starts the round: the paper objects ("gopapr", faster when 0x280 of gCheatCodes is set),
// the paper counts and the round's settings from the player's properties 0x43..0x4A.
void Player::startObject() {
    Vec3f p = pos;
    f32 speed;
    ObjectDesc* list;
    ScriptedObject* first;
    ScriptedObject* o;
    s32 again;

    if (gGameSettings->difficulty == 0) {
        switch (gGameSubContext->levelIndex) {
            case 1:
            case 3:
            case 5:
            case 7:
            case 9: {
                f32 out;
                pathNode = 0;
                items->project(&pathNode, p, &pathDir, &nearPathPoint, &out);
                gChaseCamera->pathValue = out;
                gChaseCamera->pathDir = pathDir;
                break;
            }
        }
    }
    ScriptedObject::startObject();
    speed = 1.5f;
    if (gGameSettings->difficulty == 0) {
        speed = 2.0f;
    }
    Name8_Copy(paperName, "gopapr");
    list = gObjectDescDb->find(paperName);
    first = (ScriptedObject*)list->nextObject();
    if (gCheatCodes->sunday != 0) {
        first->scaleParts(4.0f);
    } else {
        first->scaleParts(speed);
    }
    o = first;
    while (1) {
        if (o == NULL) {
            break;
        }
        if (gCheatCodes->sunday != 0) {
            o->setScale(o->getScale() * 4.0f);
        }
        o->flags |= GAMEOBJ_PAPER;
        o = (ScriptedObject*)list->nextObject();
        if (o == first) {
            break;
        }
    }
    hitDamage = 10;
    slamDamage = 25;
    bumpDamage = 0;
    smashDamage = 40;
    if (hasVar(OBB_VAR_BUMPDAMAGE)) {
        bumpDamage = getVar(OBB_VAR_BUMPDAMAGE);
    }
    if (hasVar(OBB_VAR_HITDAMAGE)) {
        hitDamage = getVar(OBB_VAR_HITDAMAGE);
    }
    if (hasVar(OBB_VAR_SLAMDAMAGE)) {
        slamDamage = getVar(OBB_VAR_SLAMDAMAGE);
    }
    if (hasVar(OBB_VAR_SMASHDAMAGE)) {
        smashDamage = getVar(OBB_VAR_SMASHDAMAGE);
    }
    subContext()->lives = 1;
    if (hasVar(OBB_VAR_LIVES)) {
        subContext()->startLives = getVar(OBB_VAR_LIVES);
        subContext()->lives = getVar(OBB_VAR_LIVES);
    }
    subContext()->deathEndsLevel = 1;
    if (hasVar(OBB_VAR_DEATHENDSLEVEL)) {
        subContext()->deathEndsLevel = getVar(OBB_VAR_DEATHENDSLEVEL);
    }
    again = 1;
    if (hasVar(OBB_VAR_RESETHEALTH)) {
        again = getVar(OBB_VAR_RESETHEALTH);
    }
    if (again != 0) {
        subContext()->resetHealth();
    }
    again = 0;
    if (hasVar(OBB_VAR_RESETLIVES)) {
        again = getVar(OBB_VAR_RESETLIVES);
    }
    if (again != 0) {
        subContext()->resetLives();
    }
    enterBehavior(1);
    if (gGameSettings->girl == 0) {
        setBrightness(512);
    }
    if (gCheatCodes->little != 0) {
        setScale(getScale() * 0.5f);
    }
}

// advance: the update. Cheats start a jump/turbo; the riding animation follows the speed and
// the music's tempo the turbo; the paper count shows as the bike's transparency (key 0x37);
// throws enter and leave the throwing behaviour; time spent in the style animations (0x94..0x9D)
// adds score and seconds and is rated ("POSER".."CHEAT") when it ends; the turbo (0x8D) puffs
// turbo smoke; stun and aim timers run down; on easy levels 1-9 (odd) the camera follows the
// route; the throw buttons' edges are latched.
static inline void setBlend(GolMaterial* material, u8* blend) {
    material->dstBlend = *blend;
}

void Player::advance(s32 dt) {
    s32 go = FALSE;
    s32 kind;
    u8 papers;

    if (!func_800FA900()) {
        if (!isAirborne()) {
            if ((s8)getVar(OBB_VAR_POWERUP) == 0) {
                go = TRUE;
            }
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
    if (isMonster()) {
        music->setTempoFlag(TEMPO_4);
    } else {
        music->clearTempoFlag(TEMPO_4);
    }
    papers = getVar(OBB_VAR_PAPERS);
    if (papers > 10) {
        papers = 10;
    }
    papers *= 25;
    setBlend(obj->obj->materials->getMaterial(0), &papers);
    if (!isAirborne()) {
        if (state == 0x6A) {
            enterBehavior(0);
        }
    } else if ((actions & PLAYERACT_BRAKE) || isAirborne()) {
        if (state == 1) {
            enterBehavior(0);
        }
    } else if (state == 0) {
        enterBehavior(1);
    }
    if (action != 0) {
        gChaseCamera->autoTurn = 0;
    } else {
        gChaseCamera->autoTurn = 1;
    }
    kind = ((AnimWorldObject*)obj)->data->getAt(anim);
    if (kind == 0x94 || kind == 0x97 || kind == 0x9A || kind == 0x9D) {
        poseTime += dt;
    } else if (kind == 0x95 || kind == 0x98 || kind == 0x9B || kind == 0x9E) {
    } else if (kind == 0xA3 || kind == 0xA9 || kind == 0xA7 || kind == 0xA5) {
        poseTime = 0;
    } else {
        if (poseTime != 0) {
            u32 points = poseTime / 6;

            gLevelTable->score += points;
            gLevelTable->stuntScore += points;
            gRoundClock->addSecondsWhileRunning(poseTime / 500);
            switch (poseTime / 500) {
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
            poseTime = 0;
        }
    }
    if (kind == 0x8D) {
        char name[8];

        Name8_Copy(name, "FXturbo");
        ((ParticleEffect*)findEffect(name))->emit(NULL, NULL, -1);
    }
    if (stunTime > 0) {
        stunTime -= dt;
        if (stunTime <= 0) {
            endStun();
        } else {
            stunBlink = stunBlink == 0;
        }
    }
    if (aimTime > 0) {
        aimTime -= dt;
        if (aimTime <= 0) {
            gObjectNameTable->find("TAR")->disappear();
            aimTarget = NULL;
        } else {
            aimTarget = findAimTarget();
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

                items->project(&pathNode, p, &pathDir, &nearPathPoint, &along);
                gChaseCamera->pathValue = along;
                gChaseCamera->pathDir = pathDir;
                break;
            }
        }
    }
    if (frontChanging != 0) {
        frontChanging = 0;
        frontGrounded = frontContact;
    } else if (frontContact != frontGrounded) {
        frontChanging = 1;
    }
    if (backChanging != 0) {
        backChanging = 0;
        backGrounded = backContact;
    } else if (backContact != backGrounded) {
        backChanging = 1;
    }
    updateRiding();
}

// Takes power-up `n` (3 and up, property 0x3A): sound 0xBF and "FXpowrup". Returns whether it
// was new.
s32 Player::takePowerup(s32 n) {
    if (n >= 3 && getVar(OBB_VAR_POWERUP) != n) {
        char name[8];
        playSound(S_POWRGT);
        setVar(OBB_VAR_POWERUP, n);
        Name8_Copy(name, "FXpowrup");
        ((ParticleEffect*)findEffect(name))->emit(NULL, NULL, -1);
        return 1;
    }
    return 0;
}

// Picks up a bundle of `n` papers (property 0x37, up to the property 0x38 or 0x37 maximum):
// "FXbundle". Returns 0 when full.
s32 Player::pickUpBundle(s32 n) {
    s32 max;
    s32 cur;

    s32 slot;

    script->findVariableIndex(OBB_VAR_PAPERS);
    if (hasVar(OBB_VAR_MAXPAPERS) != 0) {
        slot = script->findVariableIndex(OBB_VAR_MAXPAPERS);
    } else {
        slot = script->findVariableIndex(OBB_VAR_PAPERS);
    }
    max = script->varValues[(u8)slot];
    cur = getVar(OBB_VAR_PAPERS);
    if (cur >= max) {
        return 0;
    }
    {
        char name[8];
        Name8_Copy(name, "FXbundle");
        ((ParticleEffect*)findEffect(name))->emit(NULL, NULL, -1);
    }
    cur += n;
    if (max < cur) {
        cur = max;
    }
    setVar(OBB_VAR_PAPERS, cur);
    return 1;
}

// Shows the arrows of the two throw buttons (0x1A left, 0x1C right) when a target can take a
// paper and the round's HUD allows it.
void Player::updateArrows() {
    s32 left = PlayerInput_IsHeld(CONTROL_THROW_LEFT);
    s32 right = PlayerInput_IsHeld(CONTROL_THROW_RIGHT);
    s32 l = 0;
    s32 r = 0;
    s32 ok = 0;

    if (gRouteMap->arrowsShown != 0 && gRoundClock->running != 0) {
        ok = (u32)vars[3] > 0;
    }
    if (left) {
        l = 0;
        if (ok) {
            l = handlesEvent(OBB_EV_ThrowPaperLeft, state) != 0;
        }
    }
    if (right) {
        r = 0;
        if (ok) {
            r = handlesEvent(OBB_EV_ThrowPaperRight, state) != 0;
        }
    }
    if (arrowLeft != 0) {
        if (!l) {
            hideArrow();
        }
    } else if (arrowRight != 0) {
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
    accelerateHeld = PlayerInput_IsHeld(CONTROL_ACCELERATE);
    brakeHeld = PlayerInput_IsHeld(CONTROL_BRAKE);
    turnLeftHeld = PlayerInput_IsHeld(CONTROL_LEFT);
    turnRightHeld = PlayerInput_IsHeld(CONTROL_RIGHT);
    skidLeftHeld = accelerateHeld && brakeHeld && turnLeftHeld;
    skidRightHeld = accelerateHeld && brakeHeld && turnRightHeld;
    skidForwardHeld = accelerateHeld && brakeHeld && PlayerInput_IsHeld(CONTROL_FORWARD);
    skidBackHeld = accelerateHeld && brakeHeld && PlayerInput_IsHeld(CONTROL_BACK);
    wheelieHeld = 0;
    bunnyHopHeld = PlayerInput_IsHeld(CONTROL_HOP);
    throwLeftHeld = PlayerInput_IsHeld(CONTROL_THROW_LEFT);
    throwRightHeld = PlayerInput_IsHeld(CONTROL_THROW_RIGHT);
    pose1Held = 0;
    pose2Held = 0;
    pose3Held = 0;
    pose4Held = 0;
}

Player::Player()
    : accelerateHeld(0), brakeHeld(0), turnLeftHeld(0), turnRightHeld(0), skidLeftHeld(0), skidRightHeld(0), skidForwardHeld(0), skidBackHeld(0),
      wheelieHeld(0), bunnyHopHeld(0), throwLeftHeld(0), throwRightHeld(0), pose1Held(0), pose2Held(0), pose3Held(0), pose4Held(0),
      frontContact(0), backContact(0), frontGrounded(0), backGrounded(0), frontChanging(0), backChanging(0), unk1B0(0), poseArmed(0),
      shadowVisible(1), turbo(0), looking(0), bounced(0), stunTime(0), stunBlink(0), groundObject(NULL), ridingSound(0xA0) {
    gPlayer = this;
}

// shoot: throws a paper object `name` (the one kept for the player's paper kind 0x1E0 is reused,
// others are made from the object database): `v` and `offset` are in the player's level frame;
// the throw turns by the throw angle (mirrored for a throw to the left), is doubled forward for
// a long throw (offset over 50 units) and lifted toward the ground ahead within 7.5 units. The
// aimed object (0x25C, while 0x258 > 0) becomes its target.
static inline f32 Vec_length(Vec3f* v) {
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

void Player::shoot(Vec3f* offset, Vec3f* v, const char* name) {
    char paper[8];
    Vec3f launch;
    Vec3f aim;
    Vec3f pos;
    Vec3f vel;
    ScriptedObject* obj;
    s32 far;
    f32 angle;
    f32 rise;

    if (isFrozen()) {
        return;
    }
    far = FALSE;
    if (sqrtf(offset->x * offset->x + offset->y * offset->y + offset->z * offset->z) > 50.0f) {
        do { far = TRUE; } while (0);
    }
    Name8_Copy(paper, name);
    if (Name8_ICompare(paper, paperName) != 0) {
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
    if (aimTime > 0 && aimTarget != NULL) {
        obj->setVar(OBB_VAR_POWERUP, 4);
        obj->setTargetObject((ScriptedObject*)aimTarget);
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
    Vec3f ahead;
    Vec3f ground;
    Vec3f step;
    GolTriangle tri;
    f32 speed;

    getOrientation(&dir, &up);
    pos = this->pos;
    getMotion(&vel, &speed);
    side.x = dir.y * up.z - dir.z * up.y;
    side.y = dir.z * up.x - dir.x * up.z;
    side.z = dir.x * up.y - dir.y * up.x;
    angle = (gGameSettings->getThrowAngle() & 0xFF) - 50;
    angle = angle * 0.9f * 0.017453292519944444;
    if (offset->y > 0.0f) {
        angle = -angle;
    }
    vec3_rotate_axis_angle(&aim, &aim, &up, angle);
    vel.z = 0.0f;
    if (far) {
        Vec_scaleBy(&vel, 2.0f);
    }
    Vec_add(&vel, &vel, &aim);
    Vec_add(&pos, &pos, &launch);
    ground = pos;
    Ground_DropPoint(&ground, &tri);
    f32 seconds = 0.75f;
    Vec_addScaled(&ahead, &ground, &vel, seconds);
    Ground_DropPoint(&ahead, &tri);
    rise = ahead.z - ground.z;
    f32 size = rise;
    if (rise < 0.0f) {
        size = -rise;
    }
    if (size < 7.5f) {
        vel.z += rise * seconds;
    }
    obj->parent = this;
    obj->turnTo(&dir, &up);
    obj->moveTo(&pos, 1);
    obj->setMotion(&vel, speed);
    obj->unfreeze();
    if (Name8_ICompare(paper, paperName) == 0) {
        ((Newspaper*)obj)->start = pos;
    }
}

// The round events: 0 stop the clock and stun, 1 earthquake, 2 papers, 3 marker,
// 4/5 set/clear 0x1BC, 6 end the stun, 7 level the heading (or event 0x88 when aiming), 8 pick the
// riding behaviour from the held actions, 9-11 damage (bump, hit, slam), 12 spit the ground's
// effect, 13 crash behaviour, 14 one driving step, 15 face the nearest house (level kinds 2/4),
// 16 back to riding, 17 crash, 18 settle on the ground under four points, 19 damage 20.
void Player::custom(u8 event) {
    Vec3f pos;
    Vec3f dir;
    Vec3f up;
    Vec3f side;
    Vec3f house;

    switch (event) {
        case 0:
            gGameSession->stopRoundClock();
            stun(5000);
            return;
        case 1:
            earthquake();
            return;
        case 2:
            stopTime(10000);
            return;
        case 3:
            startHoming(10000);
            return;
        case 4:
            turbo = 1;
            return;
        case 5:
            turbo = 0;
            return;
        case 6:
            shadowVisible = 0;
            endStun();
            return;
        case 7:
            if (!isAirborne()) {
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
            if (isMonster()) {
                return;
            }
            if (hasNoContact()) {
                if (state != 0x6A) {
                    enterBehavior(0x6A);
                }
            } else if (bunnyHopHeld != 0) {
                if (state != 6) {
                    enterBehavior(6);
                }
            } else if (skidLeftHeld != 0) {
                if (state != 9) {
                    enterBehavior(9);
                    setAnimDelay(10);
                }
            } else if (skidRightHeld != 0) {
                if (state != 11) {
                    enterBehavior(11);
                    setAnimDelay(10);
                }
            } else if (actions & PLAYERACT_BRAKE) {
                if (state != 0) {
                    enterBehavior(0);
                }
            } else if (state != 1) {
                enterBehavior(1);
            }
            break;
        case 9:
            if (!isMonster()) {
                poseTime = 0;
                gUiManager->timer = 0;
                gGameSubContext->takeDamage(bumpDamage);
            }
            break;
        case 10:
            if (!isMonster()) {
                poseTime = 0;
                gUiManager->timer = 0;
                gGameSubContext->takeDamage(hitDamage);
            }
            break;
        case 11:
            if (!isMonster()) {
                poseTime = 0;
                gUiManager->timer = 0;
                gGameSubContext->takeDamage(slamDamage);
            }
            break;
        case 12:
            if (frontProbe.surface != NULL) {
                if (frontProbe.surface->id == PGB_Water) {
                    spitEffect(4, this);
                    spitEffect(4, this);
                    spitEffect(4, this);
                } else {
                    spitEffect(11, this);
                }
                return;
            }
            break;
        case 13:
            if (!isAirborne()) {
                if (!isMonster()) {
                    enterBehavior(6);
                }
            }
            break;
        case 14: {
            MotionState* m = ScriptedObject::actions[action];

            if (m->kind == OBB_MS_Driving) {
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
                getOrientation(&up, &side);
                if (gRouteMap->getNearestHouse(&house) != -1) {
                    Vec_sub(&up, &house, &pos);
                    vec3_normalize(&up, &up);
                }
                turnTo(&up, &side);
                return;
            }
            break;
        }
        case 16:
            poseTime = 0;
            if (!isMonster()) {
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
            Vec_cross(&dir, &up, &side);
            Vec_addScaled(&gPlayerRightPoint, &pos, &side, 2.0f);
            Vec_addScaled(&gPlayerLeftPoint, &pos, &side, -2.0f);
            Vec_addScaled(&gPlayerFrontPoint, &pos, &dir, 2.0f);
            Vec_addScaled(&gPlayerBackPoint, &pos, &dir, -2.0f);
            Player_dropCorner(this, &gPlayerRightPoint);
            Player_dropCorner(this, &gPlayerLeftPoint);
            Player_dropCorner(this, &gPlayerFrontPoint);
            Player_dropCorner(this, &gPlayerBackPoint);
            Vec_sub(&dir, &gPlayerFrontPoint, &gPlayerBackPoint);
            Vec_sub(&side, &gPlayerRightPoint, &gPlayerLeftPoint);
            Vec_cross(&side, &dir, &up);
            if (!Vec_isZero(&dir) && !Vec_isZero(&up)) {
                vec3_normalize(&dir, &dir);
                vec3_normalize(&up, &up);
                turnTo(&dir, &up);
            }
            Vec_add(&pos, &gPlayerRightPoint, &gPlayerLeftPoint);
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

// Stuns the player for `t` ticks.
void Player::stun(s32 t) {
    stunTime = t;
    setPassThrough();
}

// Ends a stun: camera back to 100.
void Player::endStun() {
    stunTime = 0;
    stunBlink = 0;
    gChaseCamera->setBlendRate(100.0f);
    clearPassThrough();
}

// Plays the effect `name` if it is not empty.
void Player::playEffect(const char* name) {
    if (*name != 0) {
        ((ParticleEffect*)findEffect(name))->emit(NULL, NULL, -1);
    }
}

// An earthquake: slams the objects around the player, drops the camera, plays
// "FXQUAKE" and sound 0xC4.
void Player::earthquake() {
    char name[8];

    gGameObjectManager->slamNearby(this);
    gChaseCamera->springVel += -600.0f;
    Name8_Copy(name, "FXQUAKE");
    findEffect(name)->enable();
    playSound(S_EARTHQ);
}

// Slows the rest of the world for `ms`: the player and the papers ("gopapr" list) are unfrozen out of it.
void Player::stopTime(s32 ms) {
    Vec3f p;
    f32 angle;
    ObjectDesc* list;
    ScriptedObject* first;
    ScriptedObject* o;

    getMotion(&p, &angle);
    gRoundClock->startSlowTime(ms);
    unfreeze();
    setMotion(&p, angle);
    list = gObjectDescDb->find(paperName);
    o = (ScriptedObject*)list->nextObject();
    if (o != NULL) {
        first = o;
        do {
            o->unfreeze();
            o = (ScriptedObject*)list->nextObject();
        } while (o != first && o != NULL);
    }
}

// Event 8 when the player is in control, the base's, then a stop where it stands.
void Player::unfreeze() {
    Vec3f v;

    if (isInControl() != 0) {
        custom(8);
    }
    ScriptedObject::unfreeze();
    memset(&v, 0, sizeof(v));
    setMotion(&v, 0.0f);
}

// Aims the papers at findAimTarget's object for `ms`: shows the marker ("TAR").
void Player::startHoming(s32 ms) {
    aimTime = ms;
    gObjectNameTable->find("TAR")->appear();
}

// Whether `obj` (flag 0x20) can take a paper: its class is neither newspaper nor bright (door, step).
s32 Player::canTakePaper(GameObject* obj) {
    s32 kind;
    if (!obj->isInstanced()) {
        return 0;
    }
    kind = obj->desc->objectClass;
    if (kind == OBJCLASS_NEWSPAPER) {
        return 0;
    }
    return kind != OBJCLASS_BRIGHT;
}

// Whether `obj` (flag 0x20) is the second object (slot 1) of its own house.
s32 Player::isHouseTarget(GameObject* obj) {
    if (!obj->isInstanced()) {
        return 0;
    }
    if (((ScriptedObject*)obj)->getHouse() == NULL) {
        return 0;
    }
    return ((ScriptedObject*)obj)->getHouse()->getObject(1) == obj;
}

// The nearest object within 45 units that isHouseTarget accepts.
ScriptedObject* Player::findNearHouseTarget() {
    return (ScriptedObject*)gCollisionManager->table.findNearestAround(this, isHouseTarget, 45.0f);
}

// The object the player aims at: the one in front of it (scripted_object's nearestInGroup from five
// units ahead) unless it is busy or farther than 30 units, else the nearest that
// canTakePaper accepts.
GameObject* Player::findAimTarget() {
    Vec3f saved = pos;
    Vec3f ahead;
    Vec3f dir;
    Vec3f up;
    ScriptedObject* t;

    getOrientation(&dir, &up);
    Vec_scaleBy(&dir, 5.0f);
    Vec_add(&ahead, &saved, &dir);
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

// Places the target marker ("TAR") on the screen over the aimed object (0x25C).
void Player::placeMarker() {
    if (aimTarget != NULL) {
        Vec3f p;
        Vec3f s;
        GameObject* mark = gObjectNameTable->find("TAR");
        aimTarget->getObjectCenter(&p);
        gCameraRig->project(&p, &s);
        s.x = s.x * 32.0f / (s32)gScreenWidth - 16.0f;
        s.y = 12.0f - s.y * 24.0f / (s32)gScreenHeight;
        mark->moveTo(&s, 1);
        mark->render();
    }
}

// Sends message `msg` to the player unless the round is paused.
void Player::sendInput(s32 msg) {
    if (gRoundClock->isPaused() == 0) {
        handleEvent(msg);
    }
}

void Player::windUpLeft() {
    throwLeftHeld = 1;
    if (gRoundClock->isPaused() == 0) {
        handleEvent(OBB_EV_ThrowPaperLeftWindup);
    }
}

void Player::throwLeft() {
    throwLeftHeld = 0;
    if (!isFrozen()) {
        if (gRoundClock->isPaused() == 0) {
            handleEvent(OBB_EV_ThrowPaperLeft);
        }
        if (gCheatCodes->noBundle != 0) {
            vars[3]++;
        }
        actions |= PLAYERACT_THROW_LEFT;
    }
}

void Player::throwPowerLeft() {
    throwLeftHeld = 0;
    if (gRoundClock->isPaused() == 0) {
        handleEvent(OBB_EV_ThrowPowerPaperLeft);
    }
    if (gCheatCodes->noBundle != 0) {
        vars[3]++;
    }
    actions |= PLAYERACT_POWER_THROW_LEFT;
}

void Player::windUpRight() {
    throwRightHeld = 1;
    if (gRoundClock->isPaused() == 0) {
        handleEvent(OBB_EV_ThrowPaperRightWindup);
    }
}

void Player::throwRight() {
    throwRightHeld = 0;
    if (!isFrozen()) {
        if (gRoundClock->isPaused() == 0) {
            handleEvent(OBB_EV_ThrowPaperRight);
        }
        if (gCheatCodes->noBundle != 0) {
            vars[3]++;
        }
        actions |= PLAYERACT_THROW_RIGHT;
    }
}

// Action 0x180 released: message 0x7D (0x7C when double-tapped, throwRight, only on the
// ground); a counted use in game mode 0x238 of gCheatCodes.
void Player::throwPowerRight() {
    throwRightHeld = 0;
    if (gRoundClock->isPaused() == 0) {
        handleEvent(OBB_EV_ThrowPowerPaperRight);
    }
    if (gCheatCodes->noBundle != 0) {
        vars[3]++;
    }
    actions |= PLAYERACT_POWER_THROW_RIGHT;
}

void Player::pressPose1() {
    if (Player_canPose(this)) {
        pose1Held = 1;
        if (gRoundClock->isPaused() == 0) {
            handleEvent(OBB_EV_Pose1);
        }
        actions |= PLAYERACT_POSE1;
    }
}

void Player::releasePose1() {
    if (pose1Held != 0) {
        pose1Held = 0;
        if (gRoundClock->isPaused() == 0) {
            handleEvent(OBB_EV_NoPose1);
        }
        actions &= ~PLAYERACT_POSE1;
    }
}

void Player::pressPose2() {
    if (Player_canPose(this)) {
        pose2Held = 1;
        if (gRoundClock->isPaused() == 0) {
            handleEvent(OBB_EV_Pose2);
        }
        actions |= PLAYERACT_POSE2;
    }
}

void Player::releasePose2() {
    if (pose2Held != 0) {
        pose2Held = 0;
        if (gRoundClock->isPaused() == 0) {
            handleEvent(OBB_EV_NoPose2);
        }
        actions &= ~PLAYERACT_POSE2;
    }
}

void Player::pressPose3() {
    if (Player_canPose(this)) {
        pose3Held = 1;
        if (gRoundClock->isPaused() == 0) {
            handleEvent(OBB_EV_Pose3);
        }
        actions |= PLAYERACT_POSE3;
    }
}

void Player::releasePose3() {
    if (pose3Held != 0) {
        pose3Held = 0;
        if (gRoundClock->isPaused() == 0) {
            handleEvent(OBB_EV_NoPose3);
        }
        actions &= ~PLAYERACT_POSE3;
    }
}

void Player::pressPose4() {
    if (Player_canPose(this)) {
        pose4Held = 1;
        if (gRoundClock->isPaused() == 0) {
            handleEvent(OBB_EV_Pose4);
        }
        actions |= PLAYERACT_POSE4;
    }
}

// The poses: each pair releases / presses one (action 0x190, 0x18C, 0x188, 0x184),
// with its message to the player and its bit in `actions`. A press needs a target and no other
// throw held.
void Player::releasePose4() {
    if (pose4Held != 0) {
        pose4Held = 0;
        if (gRoundClock->isPaused() == 0) {
            handleEvent(OBB_EV_NoPose4);
        }
        actions &= ~PLAYERACT_POSE4;
    }
}

void Player::nextAnim() {
    gGameObjectManager->nextAnimAll();
}

// The object manager's prevAnimAll / nextAnimAll (gGameObjectManager).
void Player::prevAnim() {
    gGameObjectManager->prevAnimAll();
}

// Switches `model` to animation `anim`, keeping the phase of the current one.
void Model_SwitchAnim(GolAnimatedEntity* model, s32 anim, s32 blend) {
    CmbModelPartData* parts = model->animSet[0]->parts;
    f32 len = parts[model->animIndex].frames;
    f32 newLen = parts[anim].frames;
    model->playAnim(anim, blend, model->time / len * newLen, 1, 1, 1);
}

// Places the shadow ("SHAD") under the player, between the wheels (0x3A4, 0x410), turned to
// the ground, and fades it with the height.
void Player::placeShadow(s32 a1) {
    Vec3f at;
    Vec3f me;
    Vec3f dir;
    Vec3f up;
    Vec3f side;
    Vec3f n;
    Vec3f p;
    f32 d;
    f32 fade;
    GameObject* shadow;

    getOrientation(&dir, &up);
    if (gRoundClock->isPaused()) {
        return;
    }
    if (isInControl()) {
        shadow = gObjectNameTable->find("SHAD");
        if (!(shadow->flags & GAMEOBJ_ACTIVE)) {
            shadow->appear();
        }
        getObjectCenter(&me);
        GroundProbe* left = &frontProbe;
        GroundProbe* right = &backProbe;
        at.x = (left->ground.x + right->ground.x) * 0.5f;
        at.y = (left->ground.y + right->ground.y) * 0.5f;
        at.z = (left->ground.z + right->ground.z) * 0.5f + 0.1f;
        up = frontProbe.normal;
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

// Kind 0x48 starts a jump (clears both wheels' contacts, message 0x86, flag 0x10000000, the trick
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

        backContact = 0;
        frontContact = 0;
        handleEvent(OBB_EV_Launched);
        actions |= PLAYERACT_RAMP_JUMP;
        tricks.startJump();
        getMotion(&p, &angle);
        s = value * 0.4f;
        fwd = s * -stickY;
        lat = s * stickX;
        getOrientation(&dir, &up);
        side.x = dir.y * up.z - dir.z * up.y;
        side.y = dir.z * up.x - dir.x * up.z;
        side.z = dir.x * up.y - dir.y * up.x;
        vec3_normalize(&side, &side);
        Vec_scaleBy(&dir, fwd);
        Vec_scaleBy(&side, lat);
        Vec_addTo(&p, &dir);
        Vec_addTo(&p, &side);
        setMotion(&p, angle);
    }
    ScriptedObject::perform(kind, value);
}

// render: draws the player and its markers: on delivery levels (kind 0) the bobbing arrows
// ("RRAR") over the nearest house's objects within 50 units (shrinking from 40), on scored levels
// an arrow toward the nearest house; the style trick's name and points while one runs
// ("SUPERMAN", "TABLETOP", "HANDSTAND", "TAILWHIP" by the throw held); the aim marker over the
// target; the shadow without the z-buffer; the player half-transparent while stunned.
static inline f32 Vec_distSq(Vec3f* a, Vec3f* b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;
    return dx * dx + dy * dy + dz * dz;
}

static inline f32 Vec_dist(Vec3f* a, Vec3f* b) {
    return sqrtf(Vec_distSq(a, b));
}

static inline void Vec_scaleTo(Vec3f* out, Vec3f* v, f32 s) {
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static inline void projectTo(Vec3f* p, Vec3f* out) {
    gCameraRig->project(p, out);
}

s32 Player::render() {
    GolRenderDevice* dev;
    GameContext* ctx;
    s32 r;
    s32 show;

    if (!(flags & GAMEOBJ_ACTIVE)) {
        return 0;
    }
    show = FALSE;
    if (gRoundClock->running != 0) {
        show = (u32)gRouteMap->arrowsShown > 0;
    }
    if (show) {
        Vec3f p;
        Vec3f d;
        Vec3f a;
        Vec3f b;
        Vec3f c;
        Vec3f e;
        Vec3f f;
        Vec3f g;
        Vec3f side;
        Vec3f step;
        if (gGameSubContext->getState() == 5 && gLevelTable->levels[gGameSubContext->levelIndex]->kind == 0) {
            s32 index = gRouteMap->getNearestHouse(&p);

            if (index != -1) {
                f32 dist;

                d = pos;
                dist = Vec_dist(&d, &p);
                if (dist < 50.0f) {
                    f32 size = 1.0f;
                    House* house;
                    f32 bob;
                    u32 i;

                    if (dist > 40.0f) {
                        size = 50.0f - dist;
                        size *= 0.1f;
                    }
                    house = gRoute->getHouse(index);
                    bob = __cosf((f32)gRoundClock->clock * 0.012f);
                    gChaseCamera->getOrientation(&a, &b);
                    c = (Vec3f){ 0.0f, 0.0f, -1.0f };
                    e = a;
                    e.x = -e.x;
                    e.y = -e.y;
                    e.z = -e.z;
                    for (i = 0; i < house->objCount; i++) {
                        GameObject* o = house->objs[i];
                        GameObject* arrow;
                        f32 scale;

                        o->copyPosition(&p);
                        o->getOrientation(&f, &g);
                        Vec_cross(&f, &g, &side);
                        switch (o->desc->mass) {
                            case 1:
                                Vec_scaleTo(&step, &f, 2.0f);
                                Vec_add(&p, &p, &step);
                                break;
                            case 2:
                                Vec_scaleTo(&step, &side, 2.0f);
                                Vec_add(&p, &p, &step);
                                break;
                            case 3:
                                Vec_scaleTo(&step, &f, -2.0f);
                                Vec_add(&p, &p, &step);
                                break;
                            case 4:
                                Vec_scaleTo(&step, &side, -2.0f);
                                Vec_add(&p, &p, &step);
                                break;
                        }
                        p.z += bob + 7.0f;
                        arrow = gObjectNameTable->find("RRAR");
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
        if (gLevelTable->showsTargetArrow()) {
            if (gRouteMap->getNearestHouse(&p) != -1) {
                GameObject* arrow = gObjectNameTable->find("RRAR");
                f32 scale;

                a = (Vec3f){ 0.0f, 0.0f, 1.0f };
                b = pos;
                Vec_sub(&d, &p, &b);
                vec3_normalize(&d, &d);
                Vec_scaleTo(&c, &d, 4.0f);
                Vec_add(&b, &b, &c);
                b.z += 2.0f;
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
    }
    if (poseTime != 0) {
        char text[24];

        sprintf(text, "%d", poseTime);
        if (pose1Held != 0) {
            strcpy(sPoseName, "SUPERMAN");
        } else if (pose2Held != 0) {
            strcpy(sPoseName, "TABLETOP");
        } else if (pose3Held != 0) {
            strcpy(sPoseName, "HANDSTAND");
        } else if (pose4Held != 0) {
            strcpy(sPoseName, "TAILWHIP");
        }
        tricks.showAward(sPoseName, poseTime / 6, poseTime / 500);
    } else {
        gUiManager->scoreNoteShown = 0;
    }
    if (aimTime > 0 && aimTarget != NULL) {
        Vec3f p;
        Vec3f d;
        GameObject* mark = gObjectNameTable->find("TAR");

        aimTarget->getObjectCenter(&p);
        projectTo(&p, &d);
        d.x = d.x * 32.0f / (s32)gScreenWidth - 16.0f;
        d.y = 12.0f - d.y * 24.0f / (s32)gScreenHeight;
        mark->moveTo(&d, 1);
        mark->render();
    }
    ctx = gGameContextPtr;
    ctx->app->renderDevice->disableZBuffer(0);
    placeShadow(shadowVisible);
    ctx->app->renderDevice->enableZBuffer();
    if (gRoundClock->ending != 0) {
        stunTime = 0;
    }
    if (stunTime > 0) {
        gChaseCamera->setBlendRate((5000 - stunTime) * 0.0194f + 3.0f);
        ctx->app->renderDevice->setAlphaOverride(64, 1);
        r = obj->draw();
        ctx->app->renderDevice->clearAlphaOverride();
    } else {
        r = obj->draw();
    }
    if (effects != NULL) {
        effects->draw();
    }
    if (isFrozen()) {
        showDebugBoxes();
    }
    return r;
}

// crash: a crash into `other`: unless the player is in turbo, a comic-book word ("OW",
// "CRASH", "KAPOW", "SMACK", from the random table) in the "FXfont2" effect, sized by the
// camera's setting; then the base's.
static inline s32 isHeavy(Player* p) {
    return p->getMass() > 100;
}

void Player::crash(GameObject* other) {
    char name[8];
    ParticleEffect* fx;
    s32 show;

    if (isInTurbo() == 0) {
        unfreeze();
        show = 0;
        if (!isHeavy(this)) {
            show = !isPassThrough();
        }
        if (show) {
            pitchRate = 0.0f;
            Name8_Copy(name, "FXfont2");
            tricks.startJump();
            fx = (ParticleEffect*)findEffect(name);
            if (fx != NULL) {
                switch (gChaseCamera->zoomPreset) {
                    case 0:
                        fx->width = 1.5f;
                        fx->height = 2.0f;
                        break;
                    case 1:
                        fx->width = 2.0f;
                        fx->height = 2.5f;
                        break;
                    case 2:
                        fx->width = 2.5f;
                        fx->height = 3.0f;
                        break;
                    case 3:
                        fx->width = 3.0f;
                        fx->height = 3.5f;
                        break;
                    case 4:
                        fx->width = 3.5f;
                        fx->height = 4.0f;
                        break;
                }
                gRandIndex = (gRandIndex + 1) & (RAND_TABLE_SIZE - 1);
                switch ((u32)(gRandTable[gRandIndex] & 3)) {
                    case 0:
                        fx->emitText("OW", this);
                        break;
                    case 1:
                        fx->emitText("CRASH", this);
                        break;
                    case 2:
                        fx->emitText("KAPOW", this);
                        break;
                    case 3:
                        fx->emitText("SMACK", this);
                        break;
                }
            }
        }
        GameObject::crash(other);
    }
}

// Whether the player is in control: not stunned, not frozen, and driving (MS_Driving).
s32 Player::isInControl() {
    MotionState* cur = ScriptedObject::actions[action];
    if (stunTime > 0) {
        return 0;
    }
    if (isFrozen()) {
        return 0;
    }
    return cur->kind == OBB_MS_Driving;
}

// Whether the player is the monster (mass above 100, from the potion).
s32 Player::isMonster() {
    return getMass() > 100;
}

// The base's.
void Player::bump(GameObject* other) {
    GameObject::bump(other);
}

// The "Look" action held: pauses the music and the round while the camera looks round.
void Player::startLook() {
    if (gRoundClock->running != 0) {
        gSoundFrontEnd->pause();
        gRoundClock->setPaused(looking = 1);
    }
}

// The "Look" action released: resumes the music and the round.
void Player::stopLook() {
    RoundClock* r;

    gSoundFrontEnd->resume();
    r = gRoundClock;
    looking = 0;
    if (r->isPaused() != 0) {
        r->setPaused(0);
    }
}

// Shows the throw arrow to the left.
void Player::showArrowLeft() {
    char name[8];

    arrowLeft = 1;
    arrowRight = 0;
    Name8_Copy(name, "GIarrow");
    findEffect(name)->enable();
}

// Shows the throw arrow to the right.
void Player::showArrowRight() {
    char name[8];

    arrowLeft = 0;
    arrowRight = 1;
    Name8_Copy(name, "GIarrow");
    findEffect(name)->enable();
}

// Hides the throw arrow ("GIarrow").
void Player::hideArrow() {
    char name[8];

    arrowLeft = 0;
    arrowRight = 0;
    Name8_Copy(name, "GIarrow");
    findEffect(name)->disable();
}

void Player::setRoundResult(s32 a1) {
    if (varCount >= 30) {
        vars[29] = a1;
    }
}

// Writes `str` in the "FXfont" effect.
void Player::showText(const char* str) {
    char name[8];
    ParticleEffect* fx;

    Name8_Copy(name, "FXfont");
    fx = (ParticleEffect*)findEffect(name);
    if (fx != NULL) {
        fx->emitText(str, this);
    }
}

// Shows effect `id` at `target` (NULL: the player).
void Player::spitEffect(s8 id, GameObject* target) {
    ((ParticleEffect*)findScriptEffect(id))->emit(target, NULL, -1);
}

// Whether the player is in turbo (animations AS_TURBO, AS_TRBOPDL, AS_TRBOCOST).
s32 Player::isInTurbo() {
    s32 kind = ((AnimWorldObject*)obj)->data->getAt(anim);
    if (kind == 0x8D || kind == 0x9F || kind == 0xA0) {
        return 1;
    }
    return 0;
}

// Ends the pause the player started (pause): clears the actions, resumes the music and
// the round, clears the controls and resets the held states; message 0x37.
void Player::unpause() {
    actions = 0;
    if (looking != 0) {
        RoundClock* r;
        gSoundFrontEnd->resume();
        r = gRoundClock;
        looking = 0;
        if (r->isPaused() != 0) {
            r->setPaused(0);
        }
    }
    gInputRouter->handlers[1]->clearState();
    readInputs();
    handleEvent(OBB_EV_Unpause);
}

// Whether either wheel touches something with a nonzero 0x20.
s32 Player::isOnResetGround() {
    if (frontProbe.surface != NULL && frontProbe.surface->resetsPlayer != 0) {
        return 1;
    }
    if (backProbe.surface != NULL && backProbe.surface->resetsPlayer != 0) {
        return 1;
    }
    return 0;
}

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
    if (id != ridingSound) {
        stopLoops();
    }
    if (id != S_QUIET_LOOPS) {
        if (id != ridingSound) {
            ridingSound = id;
            playSound(id);
            gRidingSoundDelay = 5;
            if (ridingSound == S_GROUNDWATER) {
                playSound(S_SPLASH);
            }
        }
        top = vars[script->findVariableIndex(OBB_VAR_SPEED)];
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
    if (gRidingSoundDelay == 0 && isSoundPlaying(ridingSound) == 0) {
        ridingSound = S_QUIET_LOOPS;
    }
}

// The riding sound of the ground under the back wheel (0xA0: none, 0xE6: turning).
static inline s32 surfaceKind(GroundProbe* probe) {
    return probe->surface->id;
}

s32 Player::getGroundSound() {
    if (backProbe.surface == NULL || isAirborne()) {
        return S_QUIET_LOOPS;
    }
    if (isSkidTurning()) {
        return S_SKID;
    }
    switch (surfaceKind(&backProbe)) {
        case PGB_Pavement:
        case PGB_Sidewalk:
            return S_GROUNDSIDE;
        case PGB_Grass:
            return S_GROUNDGRASS;
        case PGB_Edge:
            return S_GROUNDSTONE;
        case PGB_Sand:
        case PGB_Ramp:
            return S_GROUNDSAND;
        case PGB_Dirt:
        case PGB_DirtRoad:
            return S_GROUNDDIRT;
        case PGB_Water:
            return S_GROUNDWATER;
        case PGB_Wood:
            return S_GROUNDWOOD;
        case PGB_ResetGround:
        case PGB_Lava:
            return S_QUIET_LOOPS;
    }
    return S_QUIET_LOOPS;
}

// Rights the player when it lies upside down (its up below the horizon): up becomes +z and the
// facing is kept level; it crashes into itself (crash) and gets message 0x2E. Returns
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
        shadowVisible = 0;
        return 1;
    }
    return 0;
}

// playSound: the base's, then (outside a recording) the music for events 0xCB and 0xCC.
static inline SfxPlayer* sfxPlayer() {
    return gSfxPlayer;
}

static inline MusicPlayer* musicPlayer() {
    return gMusicPlayer;
}

void Player::playSound(s32 id) {
    GameObject::playSound(id);
    if (subContext()->playingDemo == 0) {
        switch (id) {
            case S_ENDGOOD:
                sfxPlayer()->fadeVoices = 1;
                if (subContext()->levelInfo->kind == 7) {
                    musicPlayer()->play(SONG_WINBOSS9, 0);
                } else {
                    musicPlayer()->play(SONG_WINLEV, 0);
                }
                musicPlayer()->setTempoFlag(TEMPO_10);
                break;
            case S_ENDBAD:
                sfxPlayer()->fadeVoices = 1;
                musicPlayer()->play(SONG_LOSELEV, 0);
                musicPlayer()->setTempoFlag(TEMPO_10);
                break;
        }
    }
}

// The base's, with the model name "SCPGIRL" (the girl) in game mode 1.
void Player::openSounds() {
    desc->soundBank[0] = 0;
    if (gGameSettings->girl == 1) {
        Name8_Copy(desc->soundBank, "SCPGIRL");
    }
    GameObject::openSounds();
}

