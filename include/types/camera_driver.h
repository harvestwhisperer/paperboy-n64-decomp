#ifndef CAMERA_DRIVER_H
#define CAMERA_DRIVER_H

#include "common.h"
#include "types/scripted_object.h"
#include "types/vector.h"

struct GolCameraBase;

// camera_driver's round object with a camera (`camera`): the base of chase_camera's ChaseCamera (behind
// the player, gChaseCamera) and free_camera's FreeCamera (gFreeCamera). It keeps a position,
// two direction vectors (0x15C, 0x168: the rows of its orientation, getViewMatrix) and two
// offsets (0x174, 0x180) blended by followTarget, and steering state (0x18C..0x1D4) that the
// camera's input handler (camera_input's CameraInput) drives through slots 61 and 63..78.
class CameraDriver : public ScriptedObject {
  public:
    /* 0x14C */ GolCameraBase* camera;
    /* 0x150 */ Vec3f smoothedPos;
    /* 0x15C */ Vec3f viewForward;
    /* 0x168 */ Vec3f viewUp;
    /* 0x174 */ Vec3f goalPos;
    /* 0x180 */ Vec3f goalDir;
    /* 0x18C */ f32 advanceSpeed;
    /* 0x190 */ f32 liftSpeed;
    /* 0x194 */ f32 strafeSpeed;
    /* 0x198 */ f32 glideSpeed;
    /* 0x19C */ f32 advanceGoal;
    /* 0x1A0 */ f32 liftGoal;
    /* 0x1A4 */ f32 strafeGoal;
    /* 0x1A8 */ f32 glideGoal;
    /* 0x1AC */ f32 yawRate;
    /* 0x1B0 */ f32 yawGoal;
    /* 0x1B4 */ f32 pitchRate;
    /* 0x1B8 */ f32 pitchGoal;
    /* 0x1BC */ f32 moveSpeed;
    /* 0x1C0 */ f32 turnScale;
    /* 0x1C4 */ f32 turnX;
    /* 0x1C8 */ f32 turnY;
    /* 0x1CC */ f32 smoothTurnX;
    /* 0x1D0 */ f32 smoothTurnY;
    /* 0x1D4 */ s32 isSelected;
    /* 0x1D8 */ f32 blendRate;
    /* 0x1DC */ f32 viewAngle;

    CameraDriver();
    virtual ~CameraDriver();
    void release();
    void reset();
    virtual void updateCamera(s32 dt, s32 b);
    virtual void setTurnInput(s32 a, f32 b, f32 c, s32 d);
    virtual void setCamera(GolCameraBase* camera);
    virtual void strafePlus();
    virtual void strafePlusOff();
    virtual void strafeMinus();
    virtual void strafeMinusOff();
    virtual void liftPlus();
    virtual void liftPlusOff();
    virtual void liftMinus();
    virtual void liftMinusOff();
    virtual void advancePlus();
    virtual void advancePlusOff();
    virtual void advanceMinus();
    virtual void advanceMinusOff();
    virtual void glidePlus();
    virtual void glidePlusOff();
    virtual void glideMinus();
    virtual void glideMinusOff();

    void followTarget(s32 dt);
    void setBlendRate(f32 value);
    f32 getFarPoint(Vec3f* out);
    void setViewAngle(f32 angle);
    void project(Vec3f* point, Vec3f* out);
    void setGoalDir(Vec3f* v);
    void getGoalDir(Vec3f* out);
    void setGoalPos(Vec3f* v);
    void getGoalPos(Vec3f* out);
    void getViewMatrix(Mat3f* out);
    void getUp(Vec3f* out);
    void getForward(Vec3f* out);
    void decreaseSpeed();
    void increaseSpeed();
    void resetSteering();
    f32 getBlendRate();
    void setForward(Vec3f* v);
    void setSmoothedPos(Vec3f* v);
    void func_800D0AF0() asm("func_800D0AF0");
    void func_800D0AF8() asm("func_800D0AF8");
    void pitchPlusOff();
    void pitchPlus();
    void pitchMinusOff();
    void pitchMinus();
    void yawMinusOff();
    void yawMinus();
    void yawPlusOff();
    void yawPlus();
    GolCameraBase* getCamera();
};
SIZE_ASSERT(CameraDriver, 0x1E0);

#endif
