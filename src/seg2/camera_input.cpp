#include "common.h"
#include "types/camera_input.h"
#include "types/camera_driver.h"
#include "types/game.h"
#include "src/seg2/chase_camera.h"
#include "src/seg2/player.h"

s32 CameraInput::processEvents() {
    while (queue.count != 0) {
        InputEvent* e = queue.pop();
        switch (getEventCode(e)) {
            case -1:
                break;
            case 10:
                unk68->unk1B0 = 0.01f;
                break;
            case 12:
                unk68->unk1B0 = -0.01f;
                break;
            case 11:
            case 13:
                unk68->unk1B0 = 0.0f;
                break;
            case 14:
                unk68->unk1B8 = -0.01f;
                break;
            case 16:
                unk68->unk1B8 = 0.01f;
                break;
            case 15:
            case 17:
                unk68->unk1B8 = 0.0f;
                break;
            case 18:
                unk68->increaseSpeed();
                break;
            case 20:
                unk68->decreaseSpeed();
                break;
            case 22:
                unk68->strafePlus();
                break;
            case 23:
                unk68->strafePlusOff();
                break;
            case 24:
                unk68->strafeMinus();
                break;
            case 25:
                unk68->strafeMinusOff();
                break;
            case 26:
                unk68->liftPlus();
                break;
            case 27:
                unk68->liftPlusOff();
                break;
            case 28:
                unk68->liftMinus();
                break;
            case 29:
                unk68->liftMinusOff();
                break;
            case 30:
                unk68->advancePlus();
                break;
            case 31:
                unk68->advancePlusOff();
                break;
            case 32:
                unk68->advanceMinus();
                break;
            case 33:
                unk68->advanceMinusOff();
                break;
            case 34:
                unk68->glidePlus();
                break;
            case 35:
                unk68->glidePlusOff();
                break;
            case 36:
                unk68->glideMinus();
                break;
            case 37:
                unk68->glideMinusOff();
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

void CameraInput::updateAnalog(s32 a) {
    unk68->setTurnInput(a, axes[0], axes[1], 0);
}

void CameraInput::clearState() {
}

void CameraInput::vfunc5() {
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
