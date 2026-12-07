#ifndef INPUT_INPUT_DEVICE_H
#define INPUT_INPUT_DEVICE_H

#pragma interface

#include "common.h"

extern "C" {
#include <PR/os_cont.h>
#include <PR/os_pfs.h>
}

class ControllerDevice;
class InputManager;
class GolStringTable;
struct InputEvent;

class InputDevice {
  public:
    class Callback;
    /* 0x00 */ void* listeners[4];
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
    /* 0x44 */ s32 unk44;
    /* 0x48 */ s32 unk48;
    /* 0x4C */ s32 listenerCount;
    /* 0x50 */ s32 unk50;
    /* 0x54 */ s32 deviceType;
    /* 0x58 */ char name[0x20];
    /* 0x78 */ u8 pad78[0x10];
    /* 0x88 */ s32 port;
    /* 0x8C */ InputDevice::Callback* handler;
    /* 0x90 */ GolStringTable* buttonDevice;
    /* 0x94 */ GolStringTable* analogDevice;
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
    virtual s32 pakInit() = 0;
    virtual s32 motorStart() = 0;
    virtual s32 motorStop() = 0;
    virtual s32 pakCheck();

    void sendAxisChange(f32 val, f32 prev, u32 id);
    void updateRepeat(s32 delta);
    s32 removeListener(void* listener);
    s32 addListener(void* listener);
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
    s32 func_80041CDC() asm("func_80041CDC");
    s32 func_80041CE8() asm("func_80041CE8");
    s32 getRepeatRate();
    InputDevice::Callback* getHandler();
    u32 func_80041D0C() asm("func_80041D0C");
    s32 getAnalogHooks();
    u32 isEnabled();
};

class ControllerDevice : public InputDevice {
  public:
    /* 0x09C */ OSContPad prev;
    /* 0x0A2 */ u8 pad_A2[0x02];
    /* 0x0A4 */ OSContPad* pad;
    /* 0x0A8 */ u8 buttonStates[4];
    /* 0x0AC */ f32 sticks[2];
    /* 0x0B4 */ s32 deadzone;
    /* 0x0B8 */ s32 flagB8;
    /* 0x0BC */ s32 flagBC;
    /* 0x0C0 */ s32 pakPresent;
    /* 0x0C4 */ u8 pad_C4[0x20];
    /* 0x0E4 */ InputManager* system;
    /* 0x0E8 */ OSPfs pfs;
    /* 0x150 */

    ControllerDevice();
    virtual void init();
    virtual void onInput(s32 code, s32 value, s32 deliver);
    virtual void onRepeat(s32 axis, f32 val);
    virtual ~ControllerDevice();
    virtual s32 disconnect();
    virtual s32 update(s32 deliver);
    virtual s32 getButtonCount();
    virtual s32 getAxisCount();
    virtual f32 getAxisRaw(s32 axis);
    virtual f32 getAxisValue(s32 mask);
    virtual s32 getButtonState(s32 code);
    virtual s32 vfunc14() asm("func_80048290");
    virtual s32 vfunc15() asm("func_80048298");
    virtual s32 vfunc16() asm("func_80048288");
    virtual s32 vfunc17() asm("func_80048280");
    virtual void setDeadzone(s32 dz);
    virtual void vfunc21() asm("func_80048270");
    virtual void vfunc22() asm("func_80048278");
    virtual void vfunc23() asm("func_80048268");
    virtual void vfunc24() asm("func_80048260");
    virtual void vfunc25() asm("func_80048258");
    virtual void vfunc26() asm("func_80048250");
    virtual void vfunc27() asm("func_80048A00");
    virtual s32 vfunc28() asm("func_800489F4");
    virtual void vfunc29() asm("func_800489E8");
    virtual s32 vfunc30() asm("func_800489DC");
    virtual s32 vfunc31() asm("func_800489D0");
    virtual s32 vfunc32() asm("func_800489C4");
    virtual s32 pakInit();
    virtual s32 motorStart();
    virtual s32 motorStop();
    virtual s32 pakCheck();

    void sendStickChanges();
    s32 mapPakResult(s32 rc);
    void sendButtonChanges();
    f32 scaleStick(s8 raw);
    s32 bind(InputManager* system, s32 port);
    s32 isPakPresent();
    OSPfs* getPfs();
    void setPad(OSContPad* p);
};

// Receives a device's button events; InputEventQueue (an input handler's event queue) queues them.
class InputDevice::Callback {
  public:
    virtual InputEvent* onPressed(InputDevice* dev, s32 code, s32 time) = 0;
    virtual InputEvent* onReleased(InputDevice* dev, s32 code, s32 time) = 0;
    virtual InputEvent* onRepeat(InputDevice* dev, s32 code, s32 time) = 0;
};

#endif
