#ifndef CHASE_CAMERA_H
#define CHASE_CAMERA_H


#include "common.h"
#include "types/camera_driver.h"
#include "types/world_collision.h"

// One zoom preset of the chase camera (gChaseCameraZoomPresets), picked by `zoomPreset` (0..6).
struct ChaseCamera_Params {
    /* 0x00 */ f32 trailDistMax;
    /* 0x04 */ f32 trailDistMin;
    /* 0x08 */ f32 distance;
    /* 0x0C */ f32 lookAhead;
    /* 0x10 */ f32 turnRate;
    /* 0x14 */ f32 viewAngle;
    /* 0x18 */ f32 elevation;
    /* 0x1C */ f32 lookPitch;
    /* 0x20 */ f32 orbitAngle;
};
SIZE_ASSERT(ChaseCamera_Params, 0x24);


// chase_camera's CameraDriver: the camera behind the player (one instance gChaseCamera). updateCamera
// is its frame step; slots 63..78 set its tuning inputs (0x420..0x42C); `zoomPreset` is the row of
// gChaseCameraZoomPresets in use.
class ChaseCamera : public CameraDriver {
  public:
    /* 0x1E0 */ ScriptedObject* followed; // the object it follows
    /* 0x1E4 */ Vec3f followPos;
    /* 0x1F0 */ Vec3f prevFollowPos;
    /* 0x1FC */ Vec3f followOffset;
    /* 0x208 */ Vec3f followStep;
    /* 0x214 */ Vec3f groundPoint;
    /* 0x220 */ Vec3f behindPoint;
    /* 0x22C */ Vec3f obstacleCenter;   // the centre of obstacle (updateView)
    /* 0x238 */ f32 obstacleRadius;    // its radius
    /* 0x23C */ Vec3f headingPoint;
    /* 0x248 */ Vec3f heading;
    /* 0x254 */ Vec3f headingSide;
    /* 0x260 */ f32 trailDistMin;
    /* 0x264 */ f32 trailDistMax;
    /* 0x268 */ f32 turnRate;
    /* 0x26C */ f32 trailDist;
    /* 0x270 */ Vec3f trailPoint;
    /* 0x27C */ Vec3f viewDir;
    /* 0x288 */ f32 distance;
    /* 0x28C */ f32 lookAhead;
    /* 0x290 */ f32 sideOffsetMax;
    /* 0x294 */ f32 elevation;
    /* 0x298 */ f32 lookPitch;
    /* 0x29C */ f32 groundRange;
    /* 0x2A0 */ f32 orbitAngle;
    /* 0x2A4 */ Vec3f unk2A4;
    /* 0x2B0 */ f32 sideOffset;
    /* 0x2B4 */ s32 zoomPreset;
    /* 0x2B8 */ u32 zoomStep;
    /* 0x2BC */ s32 unk2BC;
    /* 0x2C0 */ s32 endMove;
    /* 0x2C4 */ f32 springPos; // a damped spring (stepSpring)
    /* 0x2C8 */ f32 springVel;
    /* 0x2CC */ f32 springMass;
    /* 0x2D0 */ f32 springDamping;
    /* 0x2D4 */ f32 springStiffness;
    /* 0x2D8 */ s32 autoTurn;
    /* 0x2DC */ GroundProbe unk2DC;
    /* 0x348 */ GroundProbe unk348;
    /* 0x3B4 */ GroundProbe unk3B4;
    /* 0x420 */ f32 strafeInput;
    /* 0x424 */ f32 liftInput;
    /* 0x428 */ f32 advanceInput;
    /* 0x42C */ f32 glideInput;
    /* 0x430 */ f32 yaw;
    /* 0x434 */ f32 unk434;
    /* 0x438 */ f32 lookZoom;
    /* 0x43C */ Vec3f interestPoint;
    /* 0x448 */ Vec3f pathDir;
    /* 0x454 */ f32 pathValue;
    /* 0x458 */ GameObject* obstacle;
    /* 0x45C */ s32 nearVolcano;
    /* 0x460 */ s32 bossLevel;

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

    void applyZoomPreset(s32 zoomPreset);
    void trackTarget();
    void updateView(s32 dt);
    void calcHeading(s32 dt);  // dt: not used
    void updateTargets(s32 dt);
    void pushOutOf(GameObject* other);
    void stepSpring(s32 dt);
    void updateSideOffset();
    void attachToPlayer();
    s32 func_800D32F0() asm("func_800D32F0");
    void requestSnap();
    void calcFollowOffset();
    void follow(ScriptedObject* target);
    void setZoomStep(s32 zoomPreset);
    void cycleZoom();
    void getTrailPoint(Vec3f* out);
    void setTrailPoint(Vec3f* v);
    void setPathDir(Vec3f* v);
    void setPathValue(f32 value);
    void setInterestPoint(Vec3f* v);
    void addSpringVelocity(f32 value);
    s32 getZoomPreset();
    void setOrbitAngle(f32 value);
    void disableAutoTurn();
    void enableAutoTurn();
};
SIZE_ASSERT(ChaseCamera, 0x464);

#endif
