#ifndef UNK_80128FD8_H
#define UNK_80128FD8_H

// The vtable stays asm (INCLUDE_RODATA in player) and the inline members are emitted there
// (as ordinary functions while the TU is not whole): this keeps the compiler from emitting them.
#pragma interface

#include "common.h"
#include "types/vector.h"
#include "types/scripted_object.h"
#include "types/world_collision.h"

class GolAnimatedEntity;
class CollideObject;

// One trick of the table gTricks (137 entries): awarded when the four turn counts of an
// TrickCounter reach `count`; `name` ("NO WAY", "KING%CSPIN", ...) and `label` are
// shown, `points` scored and sound `sfx` played.
struct Trick {
    /* 0x0 */ const char* name;
    /* 0x4 */ const char* label;
    /* 0x8 */ s8 count[4];
    /* 0xC */ s16 points;
    /* 0xE */ s16 sfx;
};
SIZE_ASSERT(Trick, 0x10);

// The trick counter of a jump (the player's at 0x520; driving_motion uses it too): two angles that wrap at
// pi/2, counting the quarter turns in each direction, then the best trick of gTricks those
// counts make.
class TrickCounter {
  public:
    /* 0x00 */ s32 turns[4];
    /* 0x10 */ f32 angle[2];
    /* 0x18 */ f32 rate[2];
    /* 0x20 */ const char* label;
    /* 0x24 */ const char* name;
    /* 0x28 */ s32 shown;  // points shown ("+%d")
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 points;

    void addTurns(f32 da, f32 db);
    s32 award();
    void func_80107500(const char* label, s32 shown, s32 unk) asm("func_80107500");

    // Inline in the original header; emitted in player as func_801075D4.
    TrickCounter() {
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

    // Starts a jump: no turns, angles 0, rates 1 (inline; emitted as startJump__12TrickCounter).
    void startJump() {
        turns[3] = 0;
        turns[2] = 0;
        turns[1] = 0;
        turns[0] = 0;
        angle[1] = 0.0f;
        angle[0] = 0.0f;
        rate[1] = 1.0f;
        rate[0] = 1.0f;
    }
};
SIZE_ASSERT(TrickCounter, 0x34);

// The player (paperboy-n64 `ObjDB8`): the object at gPlayer (player; vtable _vt.6Player,
// constructor __6Player, destructor _._6Player; 0x554 bytes, built by makePlayer).
// 0x154..0x190 are the held states of the control actions (PlayerInput sets them), each with a
// bit in `actions` (0x254).
class Player : public ScriptedObject {
  public:
    /* 0x14C */ s32 unk14C;
    /* 0x150 */ s32 unk150;
    /* 0x154 */ s32 unk154;
    /* 0x158 */ s32 unk158;
    /* 0x15C */ s32 unk15C;
    /* 0x160 */ s32 unk160;
    /* 0x164 */ s32 unk164;
    /* 0x168 */ s32 unk168;
    /* 0x16C */ s32 unk16C;
    /* 0x170 */ s32 unk170;
    /* 0x174 */ s32 unk174;
    /* 0x178 */ s32 unk178;
    /* 0x17C */ s32 unk17C;
    /* 0x180 */ s32 unk180;
    /* 0x184 */ s32 unk184;
    /* 0x188 */ s32 unk188;
    /* 0x18C */ s32 unk18C;
    /* 0x190 */ s32 unk190;
    /* 0x194 */ s8 unk194;
    /* 0x195 */ u8 pad195[3];
    /* 0x198 */ s32 unk198;
    /* 0x19C */ s32 unk19C;
    /* 0x1A0 */ s32 unk1A0;
    /* 0x1A4 */ s32 unk1A4;
    /* 0x1A8 */ s32 unk1A8;
    /* 0x1AC */ s32 unk1AC;
    /* 0x1B0 */ s32 unk1B0;
    /* 0x1B4 */ s32 unk1B4;
    /* 0x1B8 */ s32 unk1B8;
    /* 0x1BC */ s32 unk1BC;
    /* 0x1C0 */ s32 unk1C0;
    /* 0x1C4 */ s32 unk1C4;
    /* 0x1C8 */ s32 unk1C8;
    /* 0x1CC */ s32 unk1CC;
    /* 0x1D0 */ f32 unk1D0;
    /* 0x1D4 */ f32 unk1D4;
    /* 0x1D8 */ s32 unk1D8;
    /* 0x1DC */ s32 unk1DC;
    /* 0x1E0 */ char unk1E0[0x20];
    /* 0x200 */ u8 pad200[0x22C - 0x200];
    /* 0x22C */ f32 unk22C;
    /* 0x230 */ f32 unk230;
    /* 0x234 */ CollideObject* unk234;  // a second ground (driving_motion's Driving_PickGround)
    /* 0x238 */ s32 unk238;
    /* 0x23C */ Vec3f unk23C;
    /* 0x248 */ Vec3f unk248;
    /* 0x254 */ u32 actions;
    /* 0x258 */ s32 unk258;
    /* 0x25C */ s32 unk25C;
    /* 0x260 */ GroundProbe unk260;
    /* 0x2CC */ GroundProbe unk2CC;
    /* 0x338 */ GroundProbe unk338;
    /* 0x3A4 */ GroundProbe unk3A4;
    /* 0x410 */ GroundProbe unk410;
    /* 0x47C */ GroundProbe unk47C;
    /* 0x4E8 */ s32 unk4E8;
    /* 0x4EC */ s32 unk4EC;
    /* 0x4F0 */ s32 unk4F0;
    /* 0x4F4 */ s32 unk4F4;
    /* 0x4F8 */ s32 unk4F8;
    /* 0x4FC */ s32 unk4FC;
    /* 0x500 */ Vec3f unk500;
    /* 0x50C */ Vec3f unk50C;
    /* 0x518 */ u8 unk518;
    /* 0x519 */ u8 pad519[3];
    /* 0x51C */ s32 unk51C;
    /* 0x520 */ TrickCounter tricks;

    // The vtable's own slots (func_8010747C) and the overrides, in ROM order.
    virtual void startObject();
    virtual void advance(s32 dt);
    void updateArrows();
    void readInputs();
    Player();
    virtual void shoot(Vec3f* offset, Vec3f* v, const char* name);
    virtual void custom(u8 event);
    GameObject* findAimTarget();
    void placeShadow(s32 a1);
    virtual void perform(s32 kind, u8 value);
    virtual s32 render();
    virtual void crash(GameObject* other);
    void updateRiding();
    s32 getGroundSound();
    s32 rightIfFlipped();
    virtual void playSound(s32 id);
    virtual void openSounds();
    s32 func_80105D48() asm("func_80105D48");
    void unpause();
    s32 isOnRamp();
    void spitEffect(s8 id, s32 a2);
    void showText(const char* str);
    void func_80105F10(s32 a1) asm("func_80105F10");
    void hideArrow();
    void showArrowRight();
    void showArrowLeft();
    void resume();
    void pause();
    virtual void bump(GameObject* other);
    s32 isFast();
    s32 canThrow();
    virtual void prevAnim();
    virtual void nextAnim();
    void releasePose4();
    void pressPose4();
    void releasePose3();
    void pressPose3();
    void releasePose2();
    void pressPose2();
    void releasePose1();
    void pressPose1();
    void throwPowerRight();
    void throwRight();
    void windUpRight();
    void throwPowerLeft();
    void throwLeft();
    void windUpLeft();
    void sendInput(s32 msg);
    void placeMarker();
    ScriptedObject* findNearHouseTarget();
    static s32 isHouseTarget(GameObject* obj);
    static s32 canTakePaper(GameObject* obj);
    void showMarker(s32 a1);
    virtual void unfreeze();
    void unfreezeWithPapers(s32 a1);
    void earthquake();
    void playEffect(const char* name);
    void endStun();
    void stun(s32 t);
    s32 pickUpBundle(s32 n);
    s32 takePowerup(s32 n);
    void activatePowerup();
    void windUpPowerup();
    void pressWheelie();
    void releaseLeanBack();
    void pressLeanBack();
    void releaseLeanForward();
    void pressLeanForward();
    void fullBunnyHop();
    void shortBunnyHop();
    void windUpBunnyHop();
    void releaseSkidBack();
    void pressSkidBack();
    void releaseSkidForward();
    void pressSkidForward();
    void releaseSkidRight();
    void pressSkidRight();
    void releaseSkidLeft();
    void pressSkidLeft();
    void releaseTurnRight();
    void pressTurnRight();
    void releaseTurnLeft();
    void pressTurnLeft();
    void releaseBrake();
    void pressBrake();
    void releaseAccelerate();
    void pressAccelerate();
    virtual ~Player();
    virtual void release();
    virtual void setStick(s32 a1, f32 x, f32 y);
    virtual void reset();

    // Accessors (inline in the original header).
    void func_80107604(Vec3f* out) asm("func_80107604");
    void func_80107624(Vec3f* out) asm("func_80107624");
    s32 isArrowRight();
    s32 isArrowLeft();
    void func_8010765C(s32 v) asm("func_8010765C");
    s32 func_80107664() asm("func_80107664");
    void addActions(u32 bits);
    void clearActions();
    u32 getActions();
    s32 func_80107694() asm("func_80107694");
    s32 getSmashDamage();
    s32 getSlamDamage();
    s32 getHitDamage();
    s32 getBumpDamage();
    GroundProbe* getProbe5();
    GroundProbe* getProbe4();
    GroundProbe* getProbe3();
    GroundProbe* getProbe2();
    GroundProbe* getProbe1();
    GroundProbe* getProbe0();
    s32 getStunTime();
    void func_8010770C(f32 v) asm("func_8010770C");
    f32 func_80107714() asm("func_80107714");
    void func_80107720(Vec3f* v) asm("func_80107720");
    void func_80107740(Vec3f* out) asm("func_80107740");
    void func_80107760(Vec3f* v) asm("func_80107760");
    void func_80107780(Vec3f* out) asm("func_80107780");
    f32 func_801077A0() asm("func_801077A0");
    void func_801077AC(f32 v) asm("func_801077AC");
    s32 func_801077B4() asm("func_801077B4");
    f32 getStickY();
    f32 getStickX();
    s32 isSkidTurning();
    void func_801077FC() asm("func_801077FC");
    void func_80107804() asm("func_80107804");
    void func_80107810() asm("func_80107810");
    void func_80107818() asm("func_80107818");
    void func_80107824(s32 v) asm("func_80107824");
    void func_8010782C(s32 v) asm("func_8010782C");
    void setWheelieHeld(s32 v);
    void func_8010783C(s32 v) asm("func_8010783C");
    void func_80107860(s32 v) asm("func_80107860");
    CollideObject* func_80107884() asm("func_80107884");
    void func_80107890(CollideObject* v) asm("func_80107890");
    s32 isInputLocked();
    s32 func_801078A4() asm("func_801078A4");
    s32 func_801078B0() asm("func_801078B0");
    s32 func_801078BC() asm("func_801078BC");
    s32 hasNoTarget();
    s32 func_801078E8() asm("func_801078E8");
    s32 func_80107904() asm("func_80107904");
    s32 func_80107910() asm("func_80107910");
    s32 func_8010791C() asm("func_8010791C");
    s32 func_80107928() asm("func_80107928");
    s32 isPosing();
    s32 isPose4Held();
    s32 isPose3Held();
    s32 isPose2Held();
    s32 isPose1Held();
    s32 isThrowRightHeld();
    s32 isThrowLeftHeld();
    s32 isBunnyHopHeld();
    s32 isWheelieHeld();
    s32 isSkidBackHeld();
    s32 isSkidForwardHeld();
    s32 isSkidRightHeld();
    s32 isSkidLeftHeld();
    s32 isTurnRightHeld();
    s32 isTurnLeftHeld();
    s32 isBrakeHeld();
    s32 isAccelerateHeld();
    static s32 exists();
    static Player* get();
};
SIZE_ASSERT(Player, 0x554);

#endif
