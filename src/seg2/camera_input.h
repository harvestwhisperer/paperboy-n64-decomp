#ifndef SRC_SEG2_CAMERA_INPUT_H
#define SRC_SEG2_CAMERA_INPUT_H

#include "common.h"
#include "types/input_handler.h"

#ifdef __cplusplus
extern "C" {
#endif
// The maps and axis buttons game_session gives the camera input handlers.
extern u16 gCameraInputButtonMap[16];
extern u16 gCameraInputAxisMap[4];
extern AxisButtonPair gCameraInputAuxAxes[4];
extern AxisButtonPair gCameraInputPadAxes[4];
extern InputHandler_Maps gCameraInputMaps[3];
#ifdef __cplusplus
}
#endif

#endif
