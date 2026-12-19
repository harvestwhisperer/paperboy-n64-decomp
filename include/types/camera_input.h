#ifndef CAMERA_INPUT_H
#define CAMERA_INPUT_H

#include "common.h"
#include "types/input_handler.h"

class CameraDriver;

// The cameras' input handler (camera_input): processEvents drains the input queue into the round object
// driver (a CameraDriver: steering values, its slots 63..78), the chase camera (gChaseCamera) and
// the player. Built by game_session (0x6C bytes).
class CameraInput : public InputHandler {
  public:
    /* 0x68 */ CameraDriver* driver;

    void reset();
    void clearState();
    s32 processEvents();
    void updateAnalog(s32 a);
    void release();
};
SIZE_ASSERT(CameraInput, 0x6C);

#endif
