#ifndef CHASE_CAMERA_H
#define CHASE_CAMERA_H


#include "common.h"
#include "types/camera_driver.h"
#include "types/world_collision.h"

// One row of the bike's handling table gChaseCameraZoomPresets, picked by the gear (`gear`, 0..6).
struct ChaseCamera_Params {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 viewAngle;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
};
SIZE_ASSERT(ChaseCamera_Params, 0x24);


// chase_camera's CameraDriver: the paperboy's bike (one instance gChaseCamera). Slot 60 is its
// physics step; slots 63..78 set the rider's inputs (0x420..0x42C); `gear` selects a row of the
// handling table D_80127540.
class ChaseCamera : public CameraDriver {
  public:
    /* 0x1E0 */ ScriptedObject* unk1E0; // the object it follows
    /* 0x1E4 */ Vec3f unk1E4;
    /* 0x1F0 */ Vec3f unk1F0;
    /* 0x1FC */ Vec3f unk1FC;
    /* 0x208 */ Vec3f unk208;
    /* 0x214 */ Vec3f unk214;
    /* 0x220 */ Vec3f unk220;
    /* 0x22C */ Vec3f unk22C;   // the centre of unk458 (updateView)
    /* 0x238 */ f32 unk238;    // its radius
    /* 0x23C */ Vec3f unk23C;
    /* 0x248 */ Vec3f unk248;
    /* 0x254 */ Vec3f unk254;
    /* 0x260 */ f32 unk260;
    /* 0x264 */ f32 unk264;
    /* 0x268 */ f32 unk268;
    /* 0x26C */ f32 unk26C;
    /* 0x270 */ Vec3f unk270;
    /* 0x27C */ Vec3f unk27C;
    /* 0x288 */ f32 unk288;
    /* 0x28C */ f32 unk28C;
    /* 0x290 */ f32 unk290;
    /* 0x294 */ f32 unk294;
    /* 0x298 */ f32 unk298;
    /* 0x29C */ f32 unk29C;
    /* 0x2A0 */ f32 unk2A0;
    /* 0x2A4 */ Vec3f unk2A4;
    /* 0x2B0 */ f32 unk2B0;
    /* 0x2B4 */ s32 gear;
    /* 0x2B8 */ u32 unk2B8;
    /* 0x2BC */ s32 unk2BC;
    /* 0x2C0 */ s32 unk2C0;
    /* 0x2C4 */ f32 springPos; // a damped spring (stepSpring)
    /* 0x2C8 */ f32 springVel;
    /* 0x2CC */ f32 springMass;
    /* 0x2D0 */ f32 springDamping;
    /* 0x2D4 */ f32 springStiffness;
    /* 0x2D8 */ s32 unk2D8;
    /* 0x2DC */ GroundProbe unk2DC;
    /* 0x348 */ GroundProbe unk348;
    /* 0x3B4 */ GroundProbe unk3B4;
    /* 0x420 */ f32 unk420;
    /* 0x424 */ f32 unk424;
    /* 0x428 */ f32 unk428;
    /* 0x42C */ f32 unk42C;
    /* 0x430 */ f32 unk430;
    /* 0x434 */ f32 unk434;
    /* 0x438 */ f32 unk438;
    /* 0x43C */ Vec3f unk43C;
    /* 0x448 */ Vec3f unk448;
    /* 0x454 */ f32 unk454;
    /* 0x458 */ ScriptedObject* unk458;
    /* 0x45C */ s32 unk45C;
    /* 0x460 */ s32 unk460;

    ChaseCamera();
    virtual ~ChaseCamera();
    s32 render();
    void moveTo(Vec3f* pos, s32 b);
    void updateCamera(s32 dt, s32 selected);
    void setTurnInput(s32 a, f32 b, f32 c, s32 d);
    void setCamera(GolCameraBase* camera);
    void strafePlus();
    void strafePlusOff();
    void strafeMinus();
    void strafeMinusOff();
    void liftPlus();
    void liftPlusOff();
    void liftMinus();
    void liftMinusOff();
    void advancePlus();
    void advancePlusOff();
    void advanceMinus();
    void advanceMinusOff();
    void glidePlus();
    void glidePlusOff();
    void glideMinus();
    void glideMinusOff();

    void applyZoomPreset(s32 gear);
    void trackTarget();
    void updateView(s32 dt);
    void calcHeading(s32 dt) asm("calcHeading__11ChaseCamera");  // dt: not used
    void updateTargets(s32 dt);
    void pushOutOf(GameObject* other);
    void stepSpring(s32 dt);
    void updateSlope();
    void attachToPlayer();
    s32 func_800D32F0() asm("func_800D32F0");
    void requestSnap();
    void calcFollowOffset();
    void follow(ScriptedObject* target);
    void setZoomStep(s32 gear);
    void cycleZoom();
    void func_800D3714(Vec3f* out) asm("func_800D3714");
    void func_800D3734(Vec3f* v) asm("func_800D3734");
    void func_800D3754(Vec3f* v) asm("func_800D3754");
    void func_800D3774(f32 value) asm("func_800D3774");
    void func_800D377C(Vec3f* v) asm("func_800D377C");
    void addSpringVelocity(f32 value);
    s32 getZoomPreset();
    void func_800D37BC(f32 value) asm("func_800D37BC");
    void func_800D37C4() asm("func_800D37C4");
    void func_800D37CC() asm("func_800D37CC");
};
SIZE_ASSERT(ChaseCamera, 0x464);

#endif
