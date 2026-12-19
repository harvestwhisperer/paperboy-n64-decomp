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
// Ground points around the player that event 18 levels it on (left, right, front, back).
Vec3f D_80128FDC = { 0.0f, 0.0f, 0.0f };
Vec3f D_80128FE8 = { 0.0f, 0.0f, 0.0f };
Vec3f D_80128FF4 = { 0.0f, 0.0f, 0.0f };
Vec3f D_80129000 = { 0.0f, 0.0f, 0.0f };

// The name of the pose held, for the score display.
static char D_80129620[0x30];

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
    pl->unk3A4.onGround = 0;
    pl->unk3A4.pos = *p;
    if (gWorldCollision->followGround(&pl->unk3A4)) {
        *p = pl->unk3A4.ground;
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
    return unk154;
}

s32 Player::isBrakeHeld() {
    return unk158;
}

s32 Player::isTurnLeftHeld() {
    return unk15C;
}

s32 Player::isTurnRightHeld() {
    return unk160;
}

s32 Player::isSkidLeftHeld() {
    return unk164;
}

s32 Player::isSkidRightHeld() {
    return unk168;
}

s32 Player::isSkidForwardHeld() {
    return unk16C;
}

s32 Player::isSkidBackHeld() {
    return unk170;
}

s32 Player::isWheelieHeld() {
    return unk174;
}

s32 Player::isBunnyHopHeld() {
    return unk178;
}

s32 Player::isThrowLeftHeld() {
    return unk17C;
}

s32 Player::isThrowRightHeld() {
    return unk180;
}

s32 Player::isPose1Held() {
    return unk184;
}

s32 Player::isPose2Held() {
    return unk188;
}

s32 Player::isPose3Held() {
    return unk18C;
}

s32 Player::isPose4Held() {
    return unk190;
}

s32 Player::isPosing() {
    return unk184 | unk188 | unk18C | unk190;
}

s32 Player::func_80107928() {
    return unk198;
}

s32 Player::func_8010791C() {
    return unk19C;
}

s32 Player::func_80107910() {
    return unk1A0;
}

s32 Player::func_80107904() {
    return unk1A4;
}

s32 Player::func_801078E8() {
    return unk19C == 0 && unk198 == 0;
}

s32 Player::hasNoTarget() {
    return unk1A4 == 0 && unk1A0 == 0;
}

s32 Player::func_801078BC() {
    return state == 0x33;
}

s32 Player::func_801078B0() {
    return unk1B4;
}

s32 Player::func_801078A4() {
    return unk1B8;
}

s32 Player::isInputLocked() {
    return unk1C0;
}

void Player::func_80107890(CollideObject* v) {
    unk234 = v;
}

CollideObject* Player::func_80107884() {
    return unk234;
}

void Player::func_80107860(s32 v) {
    unk198 = v;
    if (v != 0) {
        func_80107810();
    }
}

void Player::func_8010783C(s32 v) {
    unk19C = v;
    if (v != 0) {
        func_80107810();
    }
}

void Player::setWheelieHeld(s32 v) {
    unk174 = v;
}

void Player::func_8010782C(s32 v) {
    unk1B0 = v;
}

void Player::func_80107824(s32 v) {
    unk1BC = v;
}

void Player::func_80107818() {
    unk1B4 = 1;
}

void Player::func_80107810() {
    unk1B4 = 0;
}

void Player::func_80107804() {
    unk1B8 = 1;
}

void Player::func_801077FC() {
    unk1B8 = 0;
}

s32 Player::isSkidTurning() {
    return unk164 != 0 || unk168 != 0;
}

f32 Player::getStickX() {
    return unk1D0;
}

f32 Player::getStickY() {
    return unk1D4;
}

s32 Player::func_801077B4() {
    return unk238;
}

void Player::func_801077AC(f32 v) {
    unk22C = v;
}

f32 Player::func_801077A0() {
    return unk22C;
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

f32 Player::func_80107714() {
    return unk230;
}

void Player::func_8010770C(f32 v) {
    unk230 = v;
}

s32 Player::getStunTime() {
    return unk1D8;
}

GroundProbe* Player::getProbe0() {
    return &unk260;
}

GroundProbe* Player::getProbe1() {
    return &unk2CC;
}

GroundProbe* Player::getProbe2() {
    return &unk338;
}

GroundProbe* Player::getProbe3() {
    return &unk3A4;
}

GroundProbe* Player::getProbe4() {
    return &unk410;
}

GroundProbe* Player::getProbe5() {
    return &unk47C;
}

s32 Player::getBumpDamage() {
    return unk4E8;
}

s32 Player::getHitDamage() {
    return unk4EC;
}

s32 Player::getSlamDamage() {
    return unk4F0;
}

s32 Player::getSmashDamage() {
    return unk4F4;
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

s32 Player::func_80107664() {
    return unk1CC;
}

void Player::func_8010765C(s32 v) {
    unk1CC = v;
}

s32 Player::isArrowLeft() {
    return unk1C4;
}

s32 Player::isArrowRight() {
    return unk1C8;
}

void Player::func_80107624(Vec3f* out) {
    *out = unk500;
}

void Player::func_80107604(Vec3f* out) {
    *out = unk50C;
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
                gRoundClock->addSecondsWhileRunning(gTricks[i].sfx);
                func_80107500(gTricks[i].label, pts, gTricks[i].sfx);
                name = gTricks[i].name;
                break;
            }
        }
    }
    points += pts;
    return pts;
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
        sprintf(buf, "+%d", shown);
    } else {
        buf[0] = 0;
    }
    hud->setTrickPoints(buf);
    if (unk2C != 0) {
        sprintf(buf, "%d", unk2C);
    } else {
        buf[0] = 0;
    }
    hud->setTrickScore(buf);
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

// vfunc60: the stick, then the throw arrows.
void Player::setStick(s32 a1, f32 x, f32 y) {
    unk1D0 = x;
    unk1D4 = y;
    updateArrows();
}

// vfunc24: keeps the power-up (property 0x3A) in the game context, then the base's.
void Player::release() {
    GameSubContext* ctx = gGameSubContext;
    ctx->unkE0 = getVar(OBB_VAR_POWERUP);
    ScriptedObject::release();
}

Player::~Player() {
    gPlayer = NULL;
}

// Action 0x154 pressed (message 0x8B): on the bike's states 0, 1, 0x40, 0x41 with a target, a
// wheelie (kind 0x49) and two effect-3 bursts.
void Player::pressAccelerate() {
    u32 state;

    unk154 = 1;
    state = this->state;
    actions |= 1;
    if (state < 2 || state == 0x40 || state == 0x41) {
        if (!hasNoTarget()) {
            ScriptedObject::perform(0x49, 10);
            handleEvent(OBB_EV_Stand);
            spitEffect(3, (s32)this);
            spitEffect(3, (s32)this);
        }
    }
}

void Player::releaseAccelerate() {
    unk154 = 0;
    actions &= ~0x1;
    sendInput(0x63);
}

void Player::pressBrake() {
    unk158 = 1;
    actions |= 0x2;
    sendInput(0x64);
}

void Player::releaseBrake() {
    unk158 = 0;
    actions &= ~0x2;
    sendInput(0x65);
}

void Player::pressTurnLeft() {
    unk15C = 1;
    actions |= 0x4;
    sendInput(0x66);
}

void Player::releaseTurnLeft() {
    unk15C = 0;
    actions &= ~0x4;
    sendInput(0x67);
}

void Player::pressTurnRight() {
    unk160 = 1;
    actions |= 0x8;
    sendInput(0x68);
}

void Player::releaseTurnRight() {
    unk160 = 0;
    actions &= ~0x8;
    sendInput(0x69);
}

void Player::pressSkidLeft() {
    unk164 = 1;
    actions |= 0x10;
    sendInput(0x6A);
}

void Player::releaseSkidLeft() {
    unk164 = 0;
    actions &= ~0x10;
    sendInput(0x6B);
}

void Player::pressSkidRight() {
    unk168 = 1;
    actions |= 0x20;
    sendInput(0x6C);
}

void Player::releaseSkidRight() {
    unk168 = 0;
    actions &= ~0x20;
    sendInput(0x6D);
}

void Player::pressSkidForward() {
    unk16C = 1;
}

void Player::releaseSkidForward() {
    unk16C = 0;
}

void Player::pressSkidBack() {
    unk170 = 1;
}

void Player::releaseSkidBack() {
    unk170 = 0;
}

void Player::windUpBunnyHop() {
    unk178 = 1;
    sendInput(0x6E);
}

void Player::shortBunnyHop() {
    unk178 = 0;
    actions |= 0x200;
    sendInput(0x6F);
}

void Player::fullBunnyHop() {
    unk178 = 0;
    actions |= 0x400;
    sendInput(0x70);
}

void Player::pressLeanForward() {
    unk14C = 1;
    actions |= 0x4000000;
    sendInput(0x71);
}

void Player::releaseLeanForward() {
    unk14C = 0;
    actions &= ~0x4000000;
    sendInput(0x72);
}

void Player::pressLeanBack() {
    unk150 = 1;
    actions |= 0x8000000;
    sendInput(0x73);
}

void Player::releaseLeanBack() {
    unk150 = 0;
    actions &= ~0x8000000;
    sendInput(0x74);
}

void Player::pressWheelie() {
    unk174 = 1;
    sendInput(0x75);
}

void Player::windUpPowerup() {
    sendInput(0x76);
}

// The single-action presses and releases (PlayerInput::handleEvent): each sets its held
// state, its `actions` bit and sends its message.
void Player::activatePowerup() {
    unk194 = getVar(OBB_VAR_POWERUP);
    sendInput(0x77);
    actions |= 0x2000000;
}

// Whether a throw can start: no target and no throw held.
static inline s32 Player_canThrow(Player* p) {
    return p->hasNoTarget() && p->isPosing() == 0;
}

// vfunc28: starts the round: the paper objects ("gopapr", faster when 0x280 of gCheatCodes is set),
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
    o = first;
    while (1) {
        if (o == NULL) {
            break;
        }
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
    subContext()->unkFC = 1;
    if (hasVar(OBB_VAR_LIVES)) {
        subContext()->unkFD = getVar(OBB_VAR_LIVES);
        subContext()->unkFC = getVar(OBB_VAR_LIVES);
    }
    subContext()->unk104 = 1;
    if (hasVar(OBB_VAR_DEATHENDSLEVEL)) {
        subContext()->unk104 = getVar(OBB_VAR_DEATHENDSLEVEL);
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
    if (gGameSettings->unk18 == 0) {
        setBrightness(0x200);
    }
    if (gCheatCodes->little != 0) {
        setScale(getScale() * 0.5f);
    }
}

// vfunc26: the update. Cheats start a jump/turbo; the riding animation follows the speed and
// the music's tempo the turbo; the paper count shows as the bike's transparency (key 0x37);
// throws enter and leave the throwing behaviour; time spent in the style animations (0x94..0x9D)
// adds score and seconds and is rated ("POSER".."CHEAT") when it ends; ramps (0x8D) puff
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
        if (!hasNoTarget()) {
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
    if (isFast()) {
        MusicPlayer_SetTempoFlag(music, 4);
    } else {
        MusicPlayer_ClearTempoFlag(music, 4);
    }
    papers = getVar(OBB_VAR_PAPERS);
    if (papers > 10) {
        papers = 10;
    }
    papers *= 25;
    setBlend(obj->obj->materials->getMaterial(0), &papers);
    if (!hasNoTarget()) {
        if (state == 0x6A) {
            enterBehavior(0);
        }
    } else if ((actions & 2) || hasNoTarget()) {
        if (state == 1) {
            enterBehavior(0);
        }
    } else if (state == 0) {
        enterBehavior(1);
    }
    if (action != 0) {
        gChaseCamera->unk2D8 = 0;
    } else {
        gChaseCamera->unk2D8 = 1;
    }
    kind = ((AnimWorldObject*)obj)->data->getAt(anim);
    if (kind == 0x94 || kind == 0x97 || kind == 0x9A || kind == 0x9D) {
        unk238 += dt;
    } else if (kind == 0x95 || kind == 0x98 || kind == 0x9B || kind == 0x9E) {
    } else if (kind == 0xA3 || kind == 0xA9 || kind == 0xA7 || kind == 0xA5) {
        unk238 = 0;
    } else {
        if (unk238 != 0) {
            u32 points = (u32)unk238 / 6;

            gLevelTable->unk68 += points;
            gLevelTable->unk84 += points;
            gRoundClock->addSecondsWhileRunning((u32)unk238 / 500);
            switch ((u32)unk238 / 500) {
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
            unk238 = 0;
        }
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
            gObjectNameTable->find("TAR")->disappear();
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
                gChaseCamera->unk448 = unk500;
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

// Takes power-up `n` (3 and up, property 0x3A): sound 0xBF and "FXpowrup". Returns whether it
// was new.
s32 Player::takePowerup(s32 n) {
    if (n >= 3 && getVar(OBB_VAR_POWERUP) != n) {
        char name[8];
        playSound(S_POWRGT);
        setVar(OBB_VAR_POWERUP, n);
        Name8_Copy(name, "FXpowrup");
        ((ParticleEffect*)findEffect(name))->emit(0, NULL, -1);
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

    script->findVariableIndex(0x37);
    if (hasVar(OBB_VAR_MAXPAPERS) != 0) {
        slot = script->findVariableIndex(0x38);
    } else {
        slot = script->findVariableIndex(0x37);
    }
    max = script->varValues[(u8)slot];
    cur = getVar(OBB_VAR_PAPERS);
    if (cur >= max) {
        return 0;
    }
    {
        char name[8];
        Name8_Copy(name, "FXbundle");
        ((ParticleEffect*)findEffect(name))->emit(0, NULL, -1);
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

    if ((flags >> 4) & 1) {
        return;
    }
    far = FALSE;
    if (sqrtf(offset->x * offset->x + offset->y * offset->y + offset->z * offset->z) > 50.0f) {
        do { far = TRUE; } while (0);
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
    if (Name8_ICompare(paper, unk1E0) == 0) {
        ((Newspaper*)obj)->start = pos;
    }
}

// vfunc59: the round events: 0 stop the clock and stun, 1 earthquake, 2 papers, 3 marker,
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
            if (!hasNoTarget()) {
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
            if (func_801078E8()) {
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
                if (unk3A4.surface->kind == 0x2C) {
                    spitEffect(4, (s32)this);
                    spitEffect(4, (s32)this);
                    spitEffect(4, (s32)this);
                } else {
                    spitEffect(11, (s32)this);
                }
                return;
            }
            break;
        case 13:
            if (!hasNoTarget()) {
                if (!isFast()) {
                    enterBehavior(6);
                }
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
            Vec_cross(&dir, &up, &side);
            Vec_addScaled(&D_80128FDC, &pos, &side, 2.0f);
            Vec_addScaled(&D_80128FE8, &pos, &side, -2.0f);
            Vec_addScaled(&D_80128FF4, &pos, &dir, 2.0f);
            Vec_addScaled(&D_80129000, &pos, &dir, -2.0f);
            Player_dropCorner(this, &D_80128FDC);
            Player_dropCorner(this, &D_80128FE8);
            Player_dropCorner(this, &D_80128FF4);
            Player_dropCorner(this, &D_80129000);
            Vec_sub(&dir, &D_80128FF4, &D_80129000);
            Vec_sub(&side, &D_80128FDC, &D_80128FE8);
            Vec_cross(&side, &dir, &up);
            if (!Vec_isZero(&dir) && !Vec_isZero(&up)) {
                vec3_normalize(&dir, &dir);
                vec3_normalize(&up, &up);
                turnTo(&dir, &up);
            }
            Vec_add(&pos, &D_80128FDC, &D_80128FE8);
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
    unk1D8 = t;
    setPassThrough();
}

// Ends a stun: camera back to 100.
void Player::endStun() {
    unk1D8 = 0;
    unk1DC = 0;
    gChaseCamera->setBlendRate(100.0f);
    clearPassThrough();
}

// Plays the effect `name` if it is not empty.
void Player::playEffect(const char* name) {
    if (*name != 0) {
        ((ParticleEffect*)findEffect(name))->emit(0, NULL, -1);
    }
}

// An earthquake: removes the player from the object manager, drops the camera, plays
// "FXQUAKE" and sound 0xC4.
void Player::earthquake() {
    char name[8];

    gGameObjectManager->slamNearby(this);
    gChaseCamera->springVel += -600.0f;
    Name8_Copy(name, "FXQUAKE");
    findEffect(name)->enable();
    playSound(S_EARTHQ);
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

// Aims at nothing for `a1` ticks: shows the marker ("TAR").
void Player::showMarker(s32 a1) {
    unk258 = a1;
    gObjectNameTable->find("TAR")->appear();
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
    if (unk25C != 0) {
        Vec3f p;
        Vec3f s;
        GameObject* mark = gObjectNameTable->find("TAR");
        ((GameObject*)unk25C)->getObjectCenter(&p);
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
    unk17C = 1;
    if (gRoundClock->isPaused() == 0) {
        handleEvent(OBB_EV_ThrowPaperLeftWindup);
    }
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

void Player::windUpRight() {
    unk180 = 1;
    if (gRoundClock->isPaused() == 0) {
        handleEvent(OBB_EV_ThrowPaperRightWindup);
    }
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

void Player::pressPose1() {
    if (Player_canThrow(this)) {
        unk184 = 1;
        if (gRoundClock->isPaused() == 0) {
            handleEvent(OBB_EV_Pose1);
        }
        actions |= 0x8000;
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

void Player::pressPose2() {
    if (Player_canThrow(this)) {
        unk188 = 1;
        if (gRoundClock->isPaused() == 0) {
            handleEvent(OBB_EV_Pose2);
        }
        actions |= 0x10000;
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

void Player::pressPose3() {
    if (Player_canThrow(this)) {
        unk18C = 1;
        if (gRoundClock->isPaused() == 0) {
            handleEvent(OBB_EV_Pose3);
        }
        actions |= 0x20000;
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

void Player::pressPose4() {
    if (Player_canThrow(this)) {
        unk190 = 1;
        if (gRoundClock->isPaused() == 0) {
            handleEvent(OBB_EV_Pose4);
        }
        actions |= 0x40000;
    }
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

void Player::nextAnim() {
    gGameObjectManager->func_800EB5F0();
}

// vfunc37, vfunc36: the object manager's func_800EB57C / func_800EB5F0 (gGameObjectManager).
void Player::prevAnim() {
    gGameObjectManager->func_800EB57C();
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
    if (canThrow()) {
        shadow = gObjectNameTable->find("SHAD");
        if (!(shadow->flags & 1)) {
            shadow->appear();
        }
        getObjectCenter(&me);
        GroundProbe* left = &unk3A4;
        GroundProbe* right = &unk410;
        at.x = (left->ground.x + right->ground.x) * 0.5f;
        at.y = (left->ground.y + right->ground.y) * 0.5f;
        at.z = (left->ground.z + right->ground.z) * 0.5f + 0.1f;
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
        Vec_scaleBy(&dir, fwd);
        Vec_scaleBy(&side, lat);
        Vec_addTo(&p, &dir);
        Vec_addTo(&p, &side);
        setMotion(&p, angle);
    }
    ScriptedObject::perform(kind, value);
}

// vfunc27: draws the player and its markers: on delivery levels (kind 0) the bobbing arrows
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

    if (!(flags & 1)) {
        return 0;
    }
    show = FALSE;
    if (gRoundClock->running != 0) {
        show = (u32)gRouteMap->unk60 > 0;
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
                        switch (o->desc->unk70) {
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
        if (gLevelTable->isScoredLevel()) {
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
    if (unk238 != 0) {
        char text[0x18];

        sprintf(text, "%d", unk238);
        if (unk184 != 0) {
            strcpy(D_80129620, "SUPERMAN");
        } else if (unk188 != 0) {
            strcpy(D_80129620, "TABLETOP");
        } else if (unk18C != 0) {
            strcpy(D_80129620, "HANDSTAND");
        } else if (unk190 != 0) {
            strcpy(D_80129620, "TAILWHIP");
        }
        tricks.func_80107500(D_80129620, (u32)unk238 / 6, (u32)unk238 / 500);
    } else {
        gUiManager->unkC8 = 0;
    }
    if (unk258 > 0 && unk25C != 0) {
        Vec3f p;
        Vec3f d;
        GameObject* mark = gObjectNameTable->find("TAR");

        ((GameObject*)unk25C)->getObjectCenter(&p);
        projectTo(&p, &d);
        d.x = d.x * 32.0f / (s32)gScreenWidth - 16.0f;
        d.y = 12.0f - d.y * 24.0f / (s32)gScreenHeight;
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

// vfunc54: a crash into `other`: unless the player is on a ramp, a comic-book word ("OW",
// "CRASH", "KAPOW", "SMACK", from the random table) in the "FXfont2" effect, sized by the
// camera's setting; then the base's.
static inline s32 isHeavy(Player* p) {
    return p->getMass() > 100;
}

void Player::crash(GameObject* other) {
    char name[8];
    ParticleEffect* fx;
    s32 show;

    if (isOnRamp() == 0) {
        unfreeze();
        show = 0;
        if (!isHeavy(this)) {
            show = !isPassThrough();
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
                switch ((u32)(gRandTable[gRandIndex] & 3)) {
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

// Whether the player is fast (vfunc29 above 100).
s32 Player::isFast() {
    return getMass() > 100;
}

// vfunc53: the base's.
void Player::bump(GameObject* other) {
    GameObject::bump(other);
}

// Starts a pause when the round allows one: pauses the music and the round.
void Player::pause() {
    if (gRoundClock->running != 0) {
        gSoundFrontEnd->pause();
        gRoundClock->setPaused(unk1C0 = 1);
    }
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

// Shows the throw arrow to the left.
void Player::showArrowLeft() {
    char name[8];

    unk1C4 = 1;
    unk1C8 = 0;
    Name8_Copy(name, "GIarrow");
    findEffect(name)->enable();
}

// Shows the throw arrow to the right.
void Player::showArrowRight() {
    char name[8];

    unk1C4 = 0;
    unk1C8 = 1;
    Name8_Copy(name, "GIarrow");
    findEffect(name)->enable();
}

// Hides the throw arrow ("GIarrow").
void Player::hideArrow() {
    char name[8];

    unk1C4 = 0;
    unk1C8 = 0;
    Name8_Copy(name, "GIarrow");
    findEffect(name)->disable();
}

void Player::func_80105F10(s32 a1) {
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
        fx->emitText(str, (s32)this);
    }
}

// Shows effect `id` at `a2`.
void Player::spitEffect(s8 id, s32 a2) {
    ((ParticleEffect*)findScriptEffect(id))->emit(a2, NULL, -1);
}

// Whether the ground under the player is a ramp (0x8D, 0x9F, 0xA0).
s32 Player::isOnRamp() {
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
static inline s32 surfaceKind(GroundProbe* probe) {
    return probe->surface->kind;
}

s32 Player::getGroundSound() {
    if (unk410.surface == NULL || hasNoTarget()) {
        return 0xA0;
    }
    if (isSkidTurning()) {
        return 0xE6;
    }
    switch (surfaceKind(&unk410)) {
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
static inline SfxPlayer* sfxPlayer() {
    return gSfxPlayer;
}

static inline MusicPlayer* musicPlayer() {
    return gMusicPlayer;
}

void Player::playSound(s32 id) {
    GameObject::playSound(id);
    if (subContext()->unk168 == 0) {
        switch (id) {
            case 0xCB:
                sfxPlayer()->unk4 = 1;
                if (FIELD(s32, subContext()->unk5DC, 0x24) == 7) {
                    musicPlayer()->play(SONG_WINBOSS9, 0);
                } else {
                    musicPlayer()->play(SONG_WINLEV, 0);
                }
                MusicPlayer_SetTempoFlag(musicPlayer(), 0x10);
                break;
            case 0xCC:
                sfxPlayer()->unk4 = 1;
                musicPlayer()->play(SONG_LOSELEV, 0);
                MusicPlayer_SetTempoFlag(musicPlayer(), 0x10);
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

