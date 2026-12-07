#ifndef FREE_CAMERA_H
#define FREE_CAMERA_H

#include "common.h"
#include "types/camera_driver.h"

// free_camera's CameraDriver (one instance gFreeCamera, constructor __10FreeCamera): a free-flying
// camera driver: slot 60 integrates the steering values (0x19C..0x1BC) into the camera's
// position and orientation, slots 63..78 set the four rates to 0 or ±unk1BC.
class FreeCamera : public CameraDriver {
  public:
    FreeCamera();
    virtual ~FreeCamera();
    void updateCamera(s32 dt, s32 selected);
    void setTurnInput(s32 a, f32 b, f32 c, s32 d);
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
};
SIZE_ASSERT(FreeCamera, 0x1E0);

#endif
