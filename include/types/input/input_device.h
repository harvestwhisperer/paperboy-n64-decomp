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
struct Unk_80004458_Entry;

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
    virtual s32 vfunc6(s32 deliver) asm("func_800418F8");
    virtual s32 isActive();
    virtual s32 getButtonCount();
    virtual s32 getAxisCount();
    virtual const u16* vfunc10(s32 code) asm("func_80041770");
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
    virtual s32 vfunc36() = 0;
    virtual s32 vfunc37() = 0;
    virtual s32 pakCheck();

    void func_800410E0(f32 val, f32 prev, u32 id) asm("func_800410E0");
    void func_80041270(s32 delta) asm("func_80041270");
    s32 func_800414E4(void* listener) asm("func_800414E4");
    s32 func_80041564(void* listener) asm("func_80041564");
    s32 func_80041580(s32 axis1, s32 axis2) asm("func_80041580");
    void func_800416F8() asm("func_800416F8");
    u16* func_80041814() asm("func_80041814");
    u16* func_80041834() asm("func_80041834");
    void func_80041854(u16* a1, u16* a2) asm("func_80041854");
    void func_80041884(const char* name) asm("func_80041884");
    void func_800418B4(s32 rate, s32 delay) asm("func_800418B4");
    void func_800418DC(s32 rate, s32 delay) asm("func_800418DC");
    void func_80041988() asm("func_80041988");
    s32 func_80041C00() asm("func_80041C00");
    s32 func_80041C0C() asm("func_80041C0C");
    void func_80041C18(s32 a1) asm("func_80041C18");
    void func_80041C34() asm("func_80041C34");
    void func_80041C3C() asm("func_80041C3C");
    void func_80041C48() asm("func_80041C48");
    void func_80041C50(GolStringTable* val) asm("func_80041C50");
    void func_80041C58(GolStringTable* val) asm("func_80041C58");
    void func_80041C60(s32 a1) asm("func_80041C60");
    void func_80041C80(s32 val) asm("func_80041C80");
    void func_80041C88(s32 val) asm("func_80041C88");
    void func_80041C90(InputDevice::Callback* val) asm("func_80041C90");
    s32 func_80041C98() asm("func_80041C98");
    s32 func_80041CA4() asm("func_80041CA4");
    s32 func_80041CB0() asm("func_80041CB0");
    s32 func_80041CBC() asm("func_80041CBC");
    s32 func_80041CC8() asm("func_80041CC8");
    char* func_80041CD4() asm("func_80041CD4");
    s32 func_80041CDC() asm("func_80041CDC");
    s32 func_80041CE8() asm("func_80041CE8");
    s32 func_80041CF4() asm("func_80041CF4");
    InputDevice::Callback* func_80041D00() asm("func_80041D00");
    u32 func_80041D0C() asm("func_80041D0C");
    s32 func_80041D28() asm("func_80041D28");
    u32 func_80041D34() asm("func_80041D34");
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
    virtual s32 vfunc6(s32 deliver) asm("func_80048024");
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
    virtual s32 vfunc36() asm("func_80048414");
    virtual s32 vfunc37() asm("func_800483C4");
    virtual s32 pakCheck();

    void func_80047ED0() asm("func_80047ED0");
    s32 func_8004836C(s32 rc) asm("func_8004836C");
    void func_8004869C() asm("func_8004869C");
    f32 func_80048758(s8 raw) asm("func_80048758");
    s32 func_8004880C(InputManager* system, s32 port) asm("func_8004880C");
    s32 func_800489A8() asm("func_800489A8");
    OSPfs* func_800489B4() asm("func_800489B4");
    void func_800489BC(OSContPad* p) asm("func_800489BC");
};

// Receives a device's button events; Unk_80004458 (an input handler's event queue) queues them.
class InputDevice::Callback {
  public:
    virtual Unk_80004458_Entry* onPressed(InputDevice* dev, s32 code, s32 time) = 0;
    virtual Unk_80004458_Entry* onReleased(InputDevice* dev, s32 code, s32 time) = 0;
    virtual Unk_80004458_Entry* onRepeat(InputDevice* dev, s32 code, s32 time) = 0;
};

#endif
