#ifndef UNK_800D5E54_H
#define UNK_800D5E54_H

#pragma interface

#include "common.h"

struct N64ControllerSystem;
class Unk_800B55D8;
class ControllerDevice;

// The rumble state of one controller port: flags 1 = the port has a rumble pak (pakInit
// succeeded), 2 = rumbling, 4 = paused; the time left and the strength of the current rumble.
struct Unk_800D5E54_Port {
    /* 0x0 */ u32 flags;
    /* 0x4 */ s32 timer;
    /* 0x8 */ f32 strength;

    Unk_800D5E54_Port();
    ~Unk_800D5E54_Port();
};
SIZE_ASSERT(Unk_800D5E54_Port, 0xC);

// tu_9D0B0's input router (constructor __12Unk_800D5E54, one instance D_80127700, the game session's
// unk4C, built by tu_86D20): binds the controller system's devices to up to four input
// handlers (Unk_800B55D8; `mode` picks which handler gets which device), runs the handlers each
// frame (their analog values, then vfunc3/vfunc4), turns the stick into press/release events,
// and drives the rumble pak of each port.
class Unk_800D5E54 {
  public:
    /* 0x00 */ N64ControllerSystem* input;
    /* 0x04 */ Unk_800B55D8* handlers[4];
    /* 0x14 */ Unk_800D5E54_Port ports[1];
    /* 0x20 */ s32 mode;

    Unk_800D5E54() asm("__12Unk_800D5E54");
    ~Unk_800D5E54();
    void func_800D4CD0() asm("func_800D4CD0");
    void func_800D4DA0(s32 port) asm("func_800D4DA0");
    void func_800D4E54(Unk_800B55D8* handler, ControllerDevice* dev) asm("func_800D4E54");
    s32 func_800D5224() asm("func_800D5224");
    void func_800D5358(s32 i) asm("func_800D5358");
    void func_800D5668(s32 dt) asm("func_800D5668");
    void func_800D5760(s32 handler, s32 device) asm("func_800D5760");
    void func_800D5884(f32 deadzone) asm("func_800D5884");
    void func_800D5914(s32 mode) asm("func_800D5914");
    void func_800D5A20(s32 i, Unk_800B55D8* handler) asm("func_800D5A20");
    void func_800D5A30() asm("func_800D5A30");
    void func_800D5A94() asm("func_800D5A94");
    void func_800D5A9C() asm("func_800D5A9C");
    void func_800D5ABC() asm("func_800D5ABC");
    void func_800D5B20(s32 port) asm("func_800D5B20");
    void func_800D5BD4(s32 port) asm("func_800D5BD4");
    void func_800D5C74(s32 port, s32 time, f32 strength) asm("func_800D5C74");
    s32 func_800D5D3C() asm("func_800D5D3C");
    void func_800D5DB8() asm("func_800D5DB8");
};
SIZE_ASSERT(Unk_800D5E54, 0x24);

#endif
