#include "common.h"
#include "types/game.h"
#include "types/menu_input.h"
#include "types/ui_manager.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/player_input.h"
#include "types/input/input_device.h"

// The menus' button and stick codes (MenuInput::processEvents), and the axes' button masks.
static u16 gMenuInputButtonMap[16] = {
    22, 24, 26, 28, 20, 0xFFFF, 0xFFFF, 0xFFFF,
    10, 12, 14, 16, 2, 0xFFFF, 30, 18,
};
static u16 gMenuInputAxisMap[4] = { 10, 12, 14, 16 };
AxisButtonPair gMenuInputAuxAxes[4] = { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } };
AxisButtonPair gMenuInputPadAxes[4] = {
    { INPUT_PAD_RIGHT, INPUT_PAD_LEFT },
    { INPUT_PAD_DOWN, INPUT_PAD_UP },
    { 0, 0 },
    { 0, 0 },
};
InputHandler_Maps gMenuInputMaps[3] = {
    { gMenuInputButtonMap, gMenuInputAxisMap },
    { NULL, NULL },
    { NULL, NULL },
};

// An unused "NULL" of a header's inline function.
static inline const char* nullName() {
    return "NULL";
}

s32 MenuInput::processEvents() {
    while (queue.count != 0) {
        uiManager = gUiManager;
        InputEvent* e = queue.pop();
        switch (getEventCode(e)) {
            case -1:
                break;
            case 10:
                uiManager->handleAction(3);
                break;
            case 12:
                uiManager->handleAction(1);
                break;
            case 14:
                uiManager->handleAction(7);
                break;
            case 16:
                uiManager->handleAction(5);
                break;
            case 18:
                queue.clear();
                uiManager->handleAction(0);
                break;
            case 20:
                uiManager->handleAction(9);
                break;
            case 21:
                uiManager->handleAction(10);
                break;
            case 11:
                uiManager->handleAction(4);
                break;
            case 13:
                uiManager->handleAction(2);
                break;
            case 15:
                uiManager->handleAction(8);
                break;
            case 17:
                uiManager->handleAction(6);
                break;
            case 24:
                uiManager->handleAction(11);
                break;
            case 28:
                uiManager->handleAction(13);
                break;
            case 26:
                uiManager->handleAction(15);
                break;
            case 22:
                uiManager->handleAction(17);
                break;
            case 30:
                uiManager->handleAction(19);
                break;
            case 2:
                queue.clear();
                if (gGameSubContext->getState() == 5) {
                    return 2;
                }
                uiManager->handleAction(0);
                break;
            case 0:
                queue.clear();
                return 0;
        }
    }
    return -1;
}

void MenuInput::func_800D6148(s32 value) {
    unk6C = value;
}

void MenuInput::reset() {
    s32 i;
    for (i = 0; i < 6; i++) {
        mapList[i] = NULL;
    }
    for (i = 0; i < 2; i++) {
        axes[i] = 0;
    }
    uiManager = NULL;
    clearState();
}

void MenuInput::clearState() {
}

void MenuInput::release() {
}

void MenuInput::updateAnalog(s32 a) {
}
