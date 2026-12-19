#ifndef INPUT_INPUT_MANAGER_H
#define INPUT_INPUT_MANAGER_H

#include "types/input/controller_device.h"

class InputManager {
  public:
    /* 0x00 */ s32 suspended[4];
    /* 0x10 */ s32 keyboardSuspended;
    /* 0x14 */ s32 mouseSuspended;
    /* 0x18 */ s32 unk18[4];
    /* 0x28 */ s32 started;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ s32 count;
    /* 0x38 */ ControllerDevice* keyboard;
    /* 0x3C */ ControllerDevice* mouse;
    /* 0x40 */ ControllerDevice* entries[4];
    /* 0x50 */ /* vptr */

    InputManager();
    virtual void init();
    virtual ~InputManager();
    virtual ControllerDevice* findByPort(s32 port);
    virtual ControllerDevice* findOrDefault(s32 port);
    virtual s32 shutdown() = 0;
    virtual s32 restart() = 0;
    virtual s32 poll(s32 arg1) = 0;
    virtual s32 getChangeCount() = 0;

    void resumeDevices();
    void suspendDevices();
    void disableAllAnalogHooks();
    void enableAllAnalogHooks();
    void func_8004210C(s32 i, s32 val) asm("func_8004210C");
    ControllerDevice* getEntry(s32 i);
    ControllerDevice* getMouse();
    ControllerDevice* getKeyboard();
    s32 func_80042148(s32 i) asm("func_80042148");
    s32 getCount();
    s32 func_80042168() asm("func_80042168");
    s32 func_80042174() asm("func_80042174");
    s32 isStarted();
};

#endif
