#include "common.h"
#include "types/input_handler.h"
#include "types/input/input_device.h"
#include "src/seg2/input_handler.h"

const s32 D_800B55C0[6] = { 0, 2, 4, 1, 3, 5 };

InputHandler::InputHandler() {
    unk5C = 0;
    unk60 = 0;
    queue.InputEventQueue::allocate(8);
}

InputHandler::~InputHandler() {
    queue.InputEventQueue::release();
}

u16* InputHandler::getButtonMapSlot(InputEvent* e) {
    s32 button = (u16)e->code;
    return &e->dev->getButtonMap()[button];
}

s32 InputHandler::getEventCode(InputEvent* e) {
    s32 button = (u16)e->code;
    if (button == -1) {
        return button;
    }
    if (e->pressed != 0) {
        return button;
    }
    return button + 1;
}

u16 InputHandler::readButtonMap(InputEvent* e) {
    return *getButtonMapSlot(e);
}

void InputHandler::writeButtonMap(InputEvent* e, u16 value) {
    *getButtonMapSlot(e) = value;
}

void InputHandler::setMap(s32 i, u16* buttons, u16* axes) {
    u16** buttonsSlot = &mapList[i * 2];
    u16** axesSlot = &mapList[i * 2 + 1];
    *buttonsSlot = buttons;
    *axesSlot = axes;
}

void InputHandler::setMaps(InputHandler_Maps* src) {
    for (s32 i = 0; i < 3; i++) {
        setMap(i, src[i].buttons, src[i].axes);
    }
}

void InputHandler::setAuxAxisButton(s32 i, AxisButtonPair v) {
    auxAxes[i].plus = v.plus;
    auxAxes[i].minus = v.minus;
}

void InputHandler::setAuxAxisButtons(AxisButtonPair* src) {
    for (s32 i = 0; i < 2; i++) {
        setAuxAxisButton(i, src[i]);
    }
}

void InputHandler::setPadAxisButton(s32 i, AxisButtonPair v) {
    padAxes[i].plus = v.plus;
    padAxes[i].minus = v.minus;
}

void InputHandler::setPadAxisButtons(AxisButtonPair* src) {
    for (s32 i = 0; i < 2; i++) {
        setPadAxisButton(i, src[i]);
    }
}
