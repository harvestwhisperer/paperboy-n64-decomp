#ifndef INPUT_HANDLER_H
#define INPUT_HANDLER_H

#include "common.h"
#include "types/util/input_event_queue.h"

// A pair of button codes (InputDevice::getButtonState masks) of the tables at 0x34 and 0x44,
// set from .data arrays by the game state that builds the handler (game_session).
struct AxisButtonPair {
    /* 0x0 */ s32 plus;
    /* 0x4 */ s32 minus;
};
SIZE_ASSERT(AxisButtonPair, 0x8);

// The button and analog maps a device gets when input_router binds it to the handler
// (InputDevice::setCodeMaps), one pair per device slot.
struct InputHandler_Maps {
    /* 0x0 */ u16* buttons;
    /* 0x4 */ u16* axes;
};
SIZE_ASSERT(InputHandler_Maps, 0x8);

// An input handler: a queue of input events (InputEventQueue; a bound InputDevice pushes into it:
// the device's `handler` is this queue) that a subclass drains in processEvents, mapping each event's
// button through the device's button map. input_router's InputRouter binds devices to handlers and
// computes their analog values (`axes`).
// Abstract; game_session builds the subclasses CameraInput (camera_input, the rider), MenuInput
// (menu_input, the menus) and player_input's.
class InputHandler {
  public:
    /* 0x00 */ InputEventQueue queue;
    /* 0x1C */ union {
        InputHandler_Maps maps[3];
        u16* mapList[6]; // the same pointers, as the subclasses' reset clears them
    };
    /* 0x34 */ AxisButtonPair auxAxes[2];
    /* 0x44 */ AxisButtonPair padAxes[2];
    /* 0x54 */ f32 axes[2]; // the two analog values input_router computes each frame
    /* 0x5C */ s32 unk5C;
    /* 0x60 */ s32 unk60;
    /* 0x64 */ // vtable

    virtual void reset() = 0;
    virtual void clearState() = 0;
    virtual s32 processEvents() = 0;
    virtual void updateAnalog(s32 a) = 0;
    virtual void release() = 0;

    InputHandler();
    ~InputHandler();
    void setPadAxisButtons(AxisButtonPair* src);
    void setPadAxisButton(s32 i, AxisButtonPair v);
    void setAuxAxisButtons(AxisButtonPair* src);
    void setAuxAxisButton(s32 i, AxisButtonPair v);
    void setMaps(InputHandler_Maps* src);
    void setMap(s32 i, u16* buttons, u16* axes);
    void writeButtonMap(InputEvent* e, u16 value);
    u16 readButtonMap(InputEvent* e);
    s32 getEventCode(InputEvent* e);
    u16* getButtonMapSlot(InputEvent* e);
};
SIZE_ASSERT(InputHandler, 0x68);

#endif
