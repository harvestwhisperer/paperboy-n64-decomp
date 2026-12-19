#ifndef INPUT_CONTROLLER_DEVICE_H
#define INPUT_CONTROLLER_DEVICE_H

#include "types/input/input_device.h"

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
    /* 0x0C0 */ s32 rumblePakPresent;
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
    virtual s32 motorInit();
    virtual s32 motorStart();
    virtual s32 motorStop();
    virtual s32 motorReset();

    void sendStickChanges();
    s32 mapMotorResult(s32 rc);
    void sendButtonChanges();
    f32 scaleStick(s8 raw);
    s32 bind(InputManager* system, s32 port);
    s32 hasRumblePak();
    OSPfs* getPfs();
    void setPad(OSContPad* p);
};

#endif
