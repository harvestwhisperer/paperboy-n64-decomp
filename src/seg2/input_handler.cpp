#include "common.h"
#include "types/input_handler.h"
#include "types/input/input_device.h"
#include "src/seg2/input_handler.h"

const s32 D_800B55C0[6] = { 0, 2, 4, 1, 3, 5 };

static inline void InputHandler_set44(InputHandler* self, s32 i, AxisButtonPair v) {
    self->unk44[i].unk0 = v.unk0;
    self->unk44[i].unk4 = v.unk4;
}

void InputHandler::setPadAxisButtons(AxisButtonPair* src) {
    for (s32 i = 0; i < 2; i++) {
        InputHandler_set44(this, i, src[i]);
    }
}

void InputHandler::setPadAxisButton(s32 i, AxisButtonPair v) {
    unk44[i].unk0 = v.unk0;
    unk44[i].unk4 = v.unk4;
}

static inline void InputHandler_set34(InputHandler* self, s32 i, AxisButtonPair v) {
    self->unk34[i].unk0 = v.unk0;
    self->unk34[i].unk4 = v.unk4;
}

void InputHandler::setAuxAxisButtons(AxisButtonPair* src) {
    for (s32 i = 0; i < 2; i++) {
        InputHandler_set34(this, i, src[i]);
    }
}

void InputHandler::setAuxAxisButton(s32 i, AxisButtonPair v) {
    unk34[i].unk0 = v.unk0;
    unk34[i].unk4 = v.unk4;
}

#ifdef NON_MATCHING
static inline void InputHandler_setMaps(InputHandler* self, s32 i, u16* buttons, u16* axes) {
    self->maps[i].buttons = buttons;
    self->maps[i].axes = axes;
}

void InputHandler::setMaps(InputHandler_Maps* src) {  // differs: one pointer for both fields; ROM keeps two offsets added to this
    for (s32 i = 0; i < 3; i++) {
        InputHandler_setMaps(this, i, src[i].buttons, src[i].axes);
    }
}
#else
INCLUDE_ASM("src/seg2/input_handler", setMaps__12InputHandlerP17InputHandler_Maps);
#endif

#ifdef NON_MATCHING
void InputHandler::setMap(s32 i, u16* buttons, u16* axes) {  // differs: ROM copies the element address to a second register
    maps[i].buttons = buttons;
    maps[i].axes = axes;
}
#else
INCLUDE_ASM("src/seg2/input_handler", setMap__12InputHandlerlPUsT2);
#endif

#ifdef NON_MATCHING
void InputHandler::writeButtonMap(InputEvent* e, u16 value) {  // differs: addu operand order (map + offset)
    s32 button = (u16)e->code;
    e->dev->getButtonMap()[button] = value;
}
#else
INCLUDE_ASM("src/seg2/input_handler", writeButtonMap__12InputHandlerP10InputEventUs);
#endif

#ifdef NON_MATCHING
u16 InputHandler::readButtonMap(InputEvent* e) {  // differs: addu operand order (map + offset)
    s32 button = (u16)e->code;
    return e->dev->getButtonMap()[button];
}
#else
INCLUDE_ASM("src/seg2/input_handler", readButtonMap__12InputHandlerP10InputEvent);
#endif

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

u16* InputHandler::getButtonMapSlot(InputEvent* e) {
    s32 button = (u16)e->code;
    return &e->dev->getButtonMap()[button];
}

InputHandler::~InputHandler() {
    queue.InputEventQueue::release();
}

InputHandler::InputHandler() {
    unk5C = 0;
    unk60 = 0;
    queue.InputEventQueue::allocate(8);
}
