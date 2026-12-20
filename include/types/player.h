#ifndef PLAYER_H
#define PLAYER_H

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
    /* 0xE */ s16 seconds;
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
    /* 0x2C */ s32 shownSeconds;
    /* 0x30 */ s32 points;

    void addTurns(f32 da, f32 db);
    s32 award();
    void showAward(const char* label, s32 shown, s32 seconds); // shows them on the HUD

    TrickCounter();
    void startJump();  // no turns, angles 0, rates 1
};
SIZE_ASSERT(TrickCounter, 0x34);

// Player::actions: what the player does and has done (the tutorial's lessons test them). The held
// buttons' bits are cleared on release.
#define PLAYERACT_ACCELERATE 0x1
#define PLAYERACT_BRAKE 0x2
#define PLAYERACT_TURN_LEFT 0x4
#define PLAYERACT_TURN_RIGHT 0x8
#define PLAYERACT_SKID_LEFT 0x10
#define PLAYERACT_SKID_RIGHT 0x20
#define PLAYERACT_SHORT_HOP 0x200
#define PLAYERACT_FULL_HOP 0x400
#define PLAYERACT_POWER_THROW_LEFT 0x800
#define PLAYERACT_POWER_THROW_RIGHT 0x1000
#define PLAYERACT_THROW_LEFT 0x2000
#define PLAYERACT_THROW_RIGHT 0x4000
#define PLAYERACT_POSE1 0x8000
#define PLAYERACT_POSE2 0x10000
#define PLAYERACT_POSE3 0x20000
#define PLAYERACT_POSE4 0x40000
#define PLAYERACT_BUNDLE 0x80000           // picked up papers
#define PLAYERACT_TURBO 0x100000           // picked up a turbo
#define PLAYERACT_HIT_MAILBOX 0x200000
#define PLAYERACT_HIT_PORCH 0x400000
#define PLAYERACT_HIT_WINDOW 0x800000
#define PLAYERACT_HIT_TRASH_CAN 0x1000000
#define PLAYERACT_USE_POWERUP 0x2000000
#define PLAYERACT_LEAN_FORWARD 0x4000000
#define PLAYERACT_LEAN_BACK 0x8000000
#define PLAYERACT_RAMP_JUMP 0x10000000

// The player (paperboy-n64 `ObjDB8`): the object at gPlayer (player; 0x554 bytes, built by makePlayer).
// 0x154..0x190 are the held states of the control actions (PlayerInput sets them), each with a
// bit in `actions` (0x254).
class Player : public ScriptedObject {
  public:
    /* 0x14C */ s32 leanForwardHeld;
    /* 0x150 */ s32 leanBackHeld;
    /* 0x154 */ s32 accelerateHeld;
    /* 0x158 */ s32 brakeHeld;
    /* 0x15C */ s32 turnLeftHeld;
    /* 0x160 */ s32 turnRightHeld;
    /* 0x164 */ s32 skidLeftHeld;
    /* 0x168 */ s32 skidRightHeld;
    /* 0x16C */ s32 skidForwardHeld;
    /* 0x170 */ s32 skidBackHeld;
    /* 0x174 */ s32 wheelieHeld;
    /* 0x178 */ s32 bunnyHopHeld;
    /* 0x17C */ s32 throwLeftHeld;
    /* 0x180 */ s32 throwRightHeld;
    /* 0x184 */ s32 pose1Held;
    /* 0x188 */ s32 pose2Held;
    /* 0x18C */ s32 pose3Held;
    /* 0x190 */ s32 pose4Held;
    /* 0x194 */ s8 usedPowerup;
    /* 0x195 */ u8 pad195[3];
    /* 0x198 */ s32 frontContact;
    /* 0x19C */ s32 backContact;
    /* 0x1A0 */ s32 frontGrounded;
    /* 0x1A4 */ s32 backGrounded;
    /* 0x1A8 */ s32 frontChanging;
    /* 0x1AC */ s32 backChanging;
    /* 0x1B0 */ s32 unk1B0;
    /* 0x1B4 */ s32 poseArmed;
    /* 0x1B8 */ s32 shadowVisible;
    /* 0x1BC */ s32 turbo;
    /* 0x1C0 */ s32 looking;
    /* 0x1C4 */ s32 arrowLeft;
    /* 0x1C8 */ s32 arrowRight;
    /* 0x1CC */ s32 bounced;
    /* 0x1D0 */ f32 stickX;
    /* 0x1D4 */ f32 stickY;
    /* 0x1D8 */ s32 stunTime;
    /* 0x1DC */ s32 stunBlink;
    /* 0x1E0 */ char paperName[8];     // "gopapr"
    /* 0x1E8 */ u8 pad1E8[0x18];
    /* 0x200 */ u8 pad200[0x22C - 0x200];
    /* 0x22C */ f32 lean;
    /* 0x230 */ f32 pitchRate;
    /* 0x234 */ CollideObject* groundObject;  // a second ground (driving_motion's Driving_PickGround)
    /* 0x238 */ u32 poseTime;
    /* 0x23C */ Vec3f unk23C;
    /* 0x248 */ Vec3f unk248;
    /* 0x254 */ u32 actions;
    /* 0x258 */ s32 aimTime;
    /* 0x25C */ GameObject* aimTarget;
    /* 0x260 */ GroundProbe frontObjectProbe;
    /* 0x2CC */ GroundProbe backObjectProbe;
    /* 0x338 */ GroundProbe unk338;
    /* 0x3A4 */ GroundProbe frontProbe;
    /* 0x410 */ GroundProbe backProbe;
    /* 0x47C */ GroundProbe headProbe;
    /* 0x4E8 */ s32 bumpDamage;
    /* 0x4EC */ s32 hitDamage;
    /* 0x4F0 */ s32 slamDamage;
    /* 0x4F4 */ s32 smashDamage;
    /* 0x4F8 */ s32 unk4F8;
    /* 0x4FC */ s32 unk4FC;
    /* 0x500 */ Vec3f pathDir;
    /* 0x50C */ Vec3f nearPathPoint;
    /* 0x518 */ u8 pathNode;
    /* 0x519 */ u8 pad519[3];
    /* 0x51C */ s32 ridingSound;
    /* 0x520 */ TrickCounter tricks;

    // The vtable's own slots (Player::setStick) and the overrides, in ROM order.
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
    s32 isOnResetGround();
    void unpause();
    s32 isInTurbo();
    void spitEffect(s8 id, GameObject* target);
    void showText(const char* str);
    void setRoundResult(s32 a1);
    void hideArrow();
    void showArrowRight();
    void showArrowLeft();
    void stopLook();
    void startLook();
    virtual void bump(GameObject* other);
    s32 isMonster();
    s32 isInControl();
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
    void startHoming(s32 a1);
    virtual void unfreeze();
    void stopTime(s32 a1);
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
    void getNearPathPoint(Vec3f* out);
    void getPathDir(Vec3f* out);
    s32 isArrowRight();
    s32 isArrowLeft();
    void setBounced(s32 v);
    s32 hasBounced();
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
    void setPitchRate(f32 v);
    f32 getPitchRate();
    void func_80107720(Vec3f* v) asm("func_80107720");
    void func_80107740(Vec3f* out) asm("func_80107740");
    void func_80107760(Vec3f* v) asm("func_80107760");
    void func_80107780(Vec3f* out) asm("func_80107780");
    f32 getLean();
    void setLean(f32 v);
    s32 getPoseTime();
    f32 getStickY();
    f32 getStickX();
    s32 isSkidTurning();
    void hideShadow();
    void showShadow();
    void disarmPose();
    void armPose();
    void setTurbo(s32 v);
    void func_8010782C(s32 v) asm("func_8010782C");
    void setWheelieHeld(s32 v);
    void setBackContact(s32 v);
    void setFrontContact(s32 v);
    CollideObject* getGroundObject();
    void setGroundObject(CollideObject* v);
    s32 isLooking();
    s32 isShadowVisible();
    s32 isPoseArmed();
    s32 isStanding();
    s32 isAirborne();
    s32 hasNoContact();
    s32 isBackGrounded();
    s32 isFrontGrounded();
    s32 hasBackContact();
    s32 hasFrontContact();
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
