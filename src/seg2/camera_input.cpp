#include "common.h"
#include "types/camera_input.h"
#include "types/camera_driver.h"
#include "types/game.h"
#include "src/seg2/camera_input.h"
#include "src/seg2/chase_camera.h"
#include "src/seg2/player.h"
#include "types/input/input_device.h"

u16 gCameraInputButtonMap[16] = {
    0x16, 0x18, 0x24, 0x22, 0x12, 0x14, 0xFFFF, 0xFFFF,
    0xA, 0xC, 0xE, 0x10, 0x2, 0x1E, 0x1C, 0x1A,
};

u16 gCameraInputAxisMap[4] = { 0xA, 0xC, 0xE, 0x10 };

AxisButtonPair gCameraInputAuxAxes[4] = { { INPUT_10000000, INPUT_10000000 }, { INPUT_10000000, INPUT_10000000 } };

AxisButtonPair gCameraInputPadAxes[4] = { { INPUT_PAD_RIGHT, INPUT_PAD_LEFT }, { INPUT_PAD_DOWN, INPUT_PAD_UP } };

InputHandler_Maps gCameraInputMaps[3] = { { gCameraInputButtonMap, gCameraInputAxisMap } };

s32 CameraInput::processEvents() {
    while (queue.count != 0) {
        InputEvent* e = queue.pop();
        switch (getEventCode(e)) {
            case -1:
                break;
            case 10:
                driver->yawGoal = 0.01f;
                break;
            case 12:
                driver->yawGoal = -0.01f;
                break;
            case 11:
            case 13:
                driver->yawGoal = 0.0f;
                break;
            case 14:
                driver->pitchGoal = -0.01f;
                break;
            case 16:
                driver->pitchGoal = 0.01f;
                break;
            case 15:
            case 17:
                driver->pitchGoal = 0.0f;
                break;
            case 18:
                driver->increaseSpeed();
                break;
            case 20:
                driver->decreaseSpeed();
                break;
            case 22:
                driver->strafePlus();
                break;
            case 23:
                driver->strafePlusOff();
                break;
            case 24:
                driver->strafeMinus();
                break;
            case 25:
                driver->strafeMinusOff();
                break;
            case 26:
                driver->liftPlus();
                break;
            case 27:
                driver->liftPlusOff();
                break;
            case 28:
                driver->liftMinus();
                break;
            case 29:
                driver->liftMinusOff();
                break;
            case 30:
                driver->advancePlus();
                break;
            case 31:
                driver->advancePlusOff();
                break;
            case 32:
                driver->advanceMinus();
                break;
            case 33:
                driver->advanceMinusOff();
                break;
            case 34:
                driver->glidePlus();
                break;
            case 35:
                driver->glidePlusOff();
                break;
            case 36:
                driver->glideMinus();
                break;
            case 37:
                driver->glideMinusOff();
                break;
            case 38:
                gChaseCamera->cycleZoom();
                break;
            case 40:
                gPlayer->prevAnim();
                break;
            case 2:
                queue.clear();
                return 2;
            case 0:
                queue.clear();
                return 0;
        }
    }
    return -1;
}

void CameraInput::reset() {
    s32 i;
    for (i = 0; i < 6; i++) {
        mapList[i] = NULL;
    }
    for (i = 0; i < 2; i++) {
        axes[i] = 0;
    }
    clearState();
}

void CameraInput::release() {
}

void CameraInput::clearState() {
}

void CameraInput::updateAnalog(s32 a) {
    driver->setTurnInput(a, axes[0], axes[1], 0);
}
