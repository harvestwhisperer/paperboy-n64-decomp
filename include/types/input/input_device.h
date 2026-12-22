#ifndef INPUT_INPUT_DEVICE_H
#define INPUT_INPUT_DEVICE_H

#include "common.h"

extern "C" {
#include <PR/os_cont.h>
#include <PR/os_pfs.h>
}

class ControllerDevice;
class InputManager;
class GolStringTable;
struct InputEvent;
class DirectionPad;

// Input codes: the kind of control, and its index in the low 16 bits.
#define INPUT_KIND 0xF0000000
#define INPUT_INDEX 0xFFFF
#define INPUT_10000000 0x10000000      // a button of a type 3 device
#define INPUT_20000000 0x20000000      // a button of a type 2 device
#define INPUT_PAD_BUTTON 0x30000000    // a button of a controller (type 4)
#define INPUT_ANALOG 0x40000000        // a direction of an analog axis
#define INPUT_PAD_DIRECTION 0x50000000 // a direction of a controller's pad (DirectionPad)
// Controller buttons by their bit in OSContPad::button.
#define INPUT_PAD_RIGHT (INPUT_PAD_BUTTON | 8)
#define INPUT_PAD_LEFT (INPUT_PAD_BUTTON | 9)
#define INPUT_PAD_DOWN (INPUT_PAD_BUTTON | 10)
#define INPUT_PAD_UP (INPUT_PAD_BUTTON | 11)
#define INPUT_PAD_START (INPUT_PAD_BUTTON | 12)
#define INPUT_PAD_A (INPUT_PAD_BUTTON | 15)

class InputDevice {
  public:
    class Callback;
    /* 0x00 */ DirectionPad* listeners[4];
    /* 0x10 */ s32 unk10;
    /* 0x14 */ u32 enabled;
    /* 0x18 */ s32 active;
    /* 0x1C */ s32 repeatEnabled;
    /* 0x20 */ s32 hasAnalogHooks;
    /* 0x24 */ s32 dirty;
    /* 0x28 */ u16* buttonMap;
    /* 0x2C */ u16* analogMap;
    /* 0x30 */ s32 timestamp;
    /* 0x34 */ s32 repeatMask;
    /* 0x38 */ s32 repeatDelay;
    /* 0x3C */ s32 repeatRate;
    /* 0x40 */ s32 repeatTimer;
    /* 0x44 */ s32 numButtons;
    /* 0x48 */ s32 numAxes;
    /* 0x4C */ s32 listenerCount;
    /* 0x50 */ s32 unk50;
    /* 0x54 */ s32 deviceType;
    /* 0x58 */ char name[32];
    /* 0x78 */ u8 pad78[0x10];
    /* 0x88 */ s32 port;
    /* 0x8C */ InputDevice::Callback* handler;
    /* 0x90 */ GolStringTable* buttonNames;
    /* 0x94 */ GolStringTable* analogNames;
    /* 0x98 */ // vtable

    InputDevice();
    virtual void init();
    virtual void onInput(s32 code, s32 value, s32 deliver);
    virtual void onRepeat(s32 axis, f32 val) = 0;
    virtual ~InputDevice();
    virtual s32 disconnect();
    virtual s32 update(s32 deliver);
    virtual s32 isActive();
    virtual s32 getButtonCount();
    virtual s32 getAxisCount();
    virtual const u16* getCodeName(s32 code);
    virtual f32 getAxisRaw(s32 axis) = 0;
    virtual f32 getAxisValue(s32 mask) = 0;
    virtual s32 getButtonState(s32 code) = 0;
    virtual s32 vfunc14() = 0;
    virtual s32 vfunc15() = 0;
    virtual s32 vfunc16() = 0;
    virtual s32 vfunc17() = 0;
    virtual s32 vfunc18() asm("func_800414CC");
    virtual void setDeadzone(s32 dz) = 0;
    virtual void poll();
    virtual void vfunc21() = 0;
    virtual void vfunc22() = 0;
    virtual void vfunc23() = 0;
    virtual void vfunc24() = 0;
    virtual void vfunc25() = 0;
    virtual void vfunc26() = 0;
    virtual void vfunc27() = 0;
    virtual s32 vfunc28() = 0;
    virtual void vfunc29() = 0;
    virtual s32 vfunc30() = 0;
    virtual s32 vfunc31() = 0;
    virtual s32 vfunc32() = 0;
    virtual s32 enable();
    virtual s32 disable();
    virtual s32 motorInit() = 0;
    virtual s32 motorStart() = 0;
    virtual s32 motorStop() = 0;
    virtual s32 motorReset();

    void sendAxisChange(f32 val, f32 prev, u32 id);
    void updateRepeat(s32 delta);
    s32 removeListener(DirectionPad* listener);
    s32 addListener(DirectionPad* listener);
    s32 getDirection(s32 axis1, s32 axis2);
    void resetRepeatAxes();
    u16* getAnalogMap();
    u16* getButtonMap();
    void setCodeMaps(u16* a1, u16* a2);
    void setName(const char* name);
    void setRepeat(s32 rate, s32 delay);
    void enableRepeat(s32 rate, s32 delay);
    void releaseAllButtons();
    s32 isDirty();
    s32 setDirty();
    void setRepeatInterval(s32 a1);
    void disableRepeat();
    void enableAnalogHooks();
    void disableAnalogHooks();
    void setAnalogNames(GolStringTable* val);
    void setButtonNames(GolStringTable* val);
    void setRepeatRate(s32 a1);
    void func_80041C80(s32 val) asm("func_80041C80");
    void setDeviceType(s32 val);
    void setHandler(InputDevice::Callback* val);
    s32 func_80041C98() asm("func_80041C98");
    s32 getPort();
    s32 func_80041CB0() asm("func_80041CB0");
    s32 getDeviceType();
    s32 getRepeatMask();
    char* getName();
    s32 getNumAxes();
    s32 getNumButtons();
    s32 getRepeatRate();
    InputDevice::Callback* getHandler();
    s32 getAnalogHooks();
    u32 isEnabled();
};

// Receives a device's button events; InputEventQueue (an input handler's event queue) queues them.
class InputDevice::Callback {
  public:
    virtual InputEvent* onPressed(InputDevice* dev, s32 code, s32 time) = 0;
    virtual InputEvent* onReleased(InputDevice* dev, s32 code, s32 time) = 0;
    virtual InputEvent* onRepeat(InputDevice* dev, s32 code, s32 time) = 0;
};

#endif
