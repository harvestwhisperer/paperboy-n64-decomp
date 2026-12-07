#ifndef CAMERA_INPUT_H
#define CAMERA_INPUT_H

#include "common.h"
#include "types/input_handler.h"

class CameraDriver;

// The rider's input handler (camera_input): vfunc3 drains the input queue into the round object
// unk68 (an CameraDriver: steering values, its slots 63..78), the bike (gChaseCamera) and the
// player. Built by game_session (0x6C bytes).
class CameraInput : public InputHandler {
  public:
    /* 0x68 */ CameraDriver* unk68;

    void reset();
    void clearState();
    s32 processEvents();
    void updateAnalog(s32 a);
    void vfunc5() asm("func_800D4C60");
};
SIZE_ASSERT(CameraInput, 0x6C);

#endif
