#ifndef INPUT_ROUTER_H
#define INPUT_ROUTER_H

#include "common.h"

struct N64ControllerSystem;
class InputHandler;
class ControllerDevice;

// InputRouter_Port::flags bits.
#define RUMBLE_HAS_PAK 0x1      // the port has a rumble pak (pakInit succeeded)
#define RUMBLE_ON 0x2
#define RUMBLE_PAUSED 0x4

// The rumble state of one controller port: its RUMBLE_* flags, the time left and the strength of the current rumble.
struct InputRouter_Port {
    /* 0x0 */ u32 flags;
    /* 0x4 */ s32 timer;
    /* 0x8 */ f32 strength;

    InputRouter_Port();
    ~InputRouter_Port();
    s32 hasPak() {
        if (flags & RUMBLE_HAS_PAK) {
            return TRUE;
        }
        return FALSE;
    }
    u32 isRumbling() { return flags & RUMBLE_ON; }
    u32 isPaused() { return flags & RUMBLE_PAUSED; }
    void setHasPak(s32 on) {
        if (on) {
            flags |= RUMBLE_HAS_PAK;
        } else {
            flags &= ~RUMBLE_HAS_PAK;
        }
    }
    void setPaused() { flags |= RUMBLE_PAUSED; }
    void clearPaused() { flags &= ~RUMBLE_PAUSED; }
};
SIZE_ASSERT(InputRouter_Port, 0xC);

// input_router's input router (one instance gInputRouter, GameSession::
// inputRouter): binds the controller system's devices to up to four input
// handlers (InputHandler; `mode` picks which handler gets which device), runs the handlers each
// frame (their analog values, then processEvents/updateAnalog), turns the stick into press/release events,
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
