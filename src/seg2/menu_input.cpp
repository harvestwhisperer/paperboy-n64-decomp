#include "common.h"
#include "types/game.h"
#include "types/menu_input.h"
#include "types/ui_manager.h"
#include "src/seg2/ui_manager.h"

INCLUDE_RODATA("src/seg2/menu_input", D_800B5730);

s32 MenuInput::processEvents() {
    while (queue.count != 0) {
        unk68 = gUiManager;
        InputEvent* e = queue.pop();
        switch (getEventCode(e)) {
            case -1:
                break;
            case 10:
                unk68->handleAction(3);
                break;
            case 12:
                unk68->handleAction(1);
                break;
            case 14:
                unk68->handleAction(7);
                break;
            case 16:
                unk68->handleAction(5);
                break;
            case 18:
                queue.clear();
                unk68->handleAction(0);
                break;
            case 20:
                unk68->handleAction(9);
                break;
            case 21:
                unk68->handleAction(10);
                break;
            case 11:
                unk68->handleAction(4);
                break;
            case 13:
                unk68->handleAction(2);
                break;
            case 15:
                unk68->handleAction(8);
                break;
            case 17:
                unk68->handleAction(6);
                break;
            case 24:
                unk68->handleAction(11);
                break;
            case 28:
                unk68->handleAction(13);
                break;
            case 26:
                unk68->handleAction(15);
                break;
            case 22:
                unk68->handleAction(17);
                break;
            case 30:
                unk68->handleAction(19);
                break;
            case 2:
                queue.clear();
                if (gGameSubContext->getState() == 5) {
                    return 2;
                }
                unk68->handleAction(0);
                break;
            case 0:
                queue.clear();
                return 0;
        }
    }
    return -1;
}

void MenuInput::updateAnalog(s32 a) {
}

void MenuInput::vfunc5() {
}

void MenuInput::clearState() {
}

void MenuInput::reset() {
    s32 i;
    for (i = 0; i < 6; i++) {
        mapList[i] = NULL;
    }
    for (i = 0; i < 2; i++) {
        axes[i] = 0;
    }
    unk68 = NULL;
    clearState();
}

void MenuInput::func_800D6148(s32 value) {
    unk6C = value;
}
