#ifndef INPUT_ROUTER_H
#define INPUT_ROUTER_H

#include "common.h"

struct N64ControllerSystem;
class InputHandler;
class ControllerDevice;

// The rumble state of one controller port: flags 1 = the port has a rumble pak (pakInit
// succeeded), 2 = rumbling, 4 = paused; the time left and the strength of the current rumble.
struct InputRouter_Port {
    /* 0x0 */ u32 flags;
    /* 0x4 */ s32 timer;
    /* 0x8 */ f32 strength;

    InputRouter_Port();
    ~InputRouter_Port();
    s32 hasPak() {
        if (flags & 1) {
            return TRUE;
        }
        return FALSE;
    }
    u32 isRumbling() { return flags & 2; }
    u32 isPaused() { return flags & 4; }
    void setHasPak(s32 on) {
        if (on) {
            flags |= 1;
        } else {
            flags &= ~1;
        }
    }
    void setPaused() { flags |= 4; }
    void clearPaused() { flags &= ~4; }
};
SIZE_ASSERT(InputRouter_Port, 0xC);

// input_router's input router (constructor __11InputRouter, one instance gInputRouter, the game session's
// unk4C, built by game_session): binds the controller system's devices to up to four input
// handlers (InputHandler; `mode` picks which handler gets which device), runs the handlers each
// frame (their analog values, then vfunc3/vfunc4), turns the stick into press/release events,
// and drives the rumble pak of each port.
class InputRouter {
  public:
    /* 0x00 */ N64ControllerSystem* input;
    /* 0x04 */ InputHandler* handlers[4];
    /* 0x14 */ InputRouter_Port ports[1];
    /* 0x20 */ s32 mode;

    InputRouter();
    ~InputRouter();
    void init();
    void stopRumble(s32 port);
    void stickToEvents(InputHandler* handler, ControllerDevice* dev);
    s32 processEvents();
    void calcAxes(s32 i);
    void update(s32 dt);
    void bind(s32 handler, s32 device);
    void setDeadZone(f32 deadzone);
    void setMode(s32 mode);
    void setHandler(s32 i, InputHandler* handler);
    void unbindAll();
    void func_800D5A94() asm("func_800D5A94");
    void replayPlayerInput();
    void checkRumblePaks();
    void resumeRumble(s32 port);
    void pauseRumble(s32 port);
    void startRumble(s32 port, s32 time, f32 strength);
    s32 hasRumblePak();
    void clearQueues();
};
SIZE_ASSERT(InputRouter, 0x24);

#endif
