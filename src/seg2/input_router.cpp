#include "common.h"
#include "types/input_router.h"
#include "types/input_handler.h"
#include "types/n64_controller_system.h"
#include "types/input/input_device.h"
#include "types/app.h"
#include "types/game.h"
#include "src/main/game_context.h"
#include "src/seg2/input_router.h"
#include "src/seg2/player_input.h"

InputRouter* gInputRouter = NULL;
f32 gLastStickX = 0.0f;
f32 gLastStickY = 0.0f;

static inline ControllerDevice* Input_getEntry(InputManager* input, s32 i) {
    return input->entries[i];
}

InputRouter_Port::InputRouter_Port() {
    flags = 0;
    timer = 0;
    strength = 0;
}

InputRouter_Port::~InputRouter_Port() {
}

InputRouter::InputRouter() {
    gInputRouter = this;
}

InputRouter::~InputRouter() {
    gInputRouter = NULL;
}

void InputRouter::clearQueues() {
    for (s32 i = 0; i < 4; i++) {
        if (handlers[i] != NULL) {
            handlers[i]->queue.clear();
        }
    }
}

s32 InputRouter::hasRumblePak() {
    input = gGameContextPtr->app->getControllerSystem();
    for (u8 i = 0; i < 1; i++) {
        ControllerDevice* dev = Input_getEntry(input, 0);
        if (dev != NULL) {
            return dev->motorInit() == 0;
        }
    }
    return 0;
}

void InputRouter::startRumble(s32 port, s32 time, f32 strength) {
    if (port < 1 && gGameSubContext->playingDemo == 0 && ports[port].hasPak()) {
        ControllerDevice* dev = Input_getEntry(input, port);
        if (dev != NULL && dev->motorStart() == 0) {
            if (ports[port].timer < time) {
                ports[port].timer = time;
                ports[port].strength = strength;
            }
            ports[port].flags |= RUMBLE_ON;
        }
    }
}

void InputRouter::pauseRumble(s32 port) {
    if (port < 1) {
        s32 on = FALSE;
        if (ports[port].hasPak()) {
            on = ports[port].isRumbling() != 0;
        }
        if (on) {
            ControllerDevice* dev = Input_getEntry(input, port);
            if (dev == NULL) {
                return;
            }
            dev->motorStop();
        }
        ports[port].setPaused();
    }
}

void InputRouter::resumeRumble(s32 port) {
    if (port < 1) {
        s32 on = FALSE;
        if (ports[port].hasPak()) {
            on = ports[port].isRumbling() != 0;
        }
        if (on) {
            ControllerDevice* dev = Input_getEntry(input, port);
            if (dev != NULL) {
                dev->motorStart();
            }
        }
        ports[port].clearPaused();
    }
}

void InputRouter::checkRumblePaks() {
    for (s32 port = 0; port < 1; port++) {
        ControllerDevice* dev = Input_getEntry(input, port);
        if (dev != NULL) {
            dev->motorReset();
        }
    }
}

void InputRouter::replayPlayerInput() {
    ((PlayerInput*)handlers[1])->replayChanges(1);
}

void InputRouter::func_800D5A94() {
}

void InputRouter::unbindAll() {
    s32 i;
    for (i = 0; i < 3; i++) {
        bind(-1, i);
    }
    for (i = 0; i < 1; i++) {
        stopRumble(i);
    }
}

void InputRouter::setHandler(s32 i, InputHandler* handler) {
    handlers[i] = handler;
}

void InputRouter::init() {
    s32 i;

    input = gGameContextPtr->app->getControllerSystem();
    mode = 0;
    for (i = 0; i < 4; i++) {
        handlers[i] = NULL;
    }
    for (i = 0; i < 1; i++) {
        ControllerDevice* dev = Input_getEntry(input, i);
        if (dev != NULL && dev->motorInit() == 0) {
            ports[i].setHasPak(TRUE);
        }
    }
}

void InputRouter::stopRumble(s32 port) {
    if (port < 1 && gGameSubContext->playingDemo == 0) {
        if (ports[port].hasPak()) {
            if (ports[port].isRumbling()) {
                ControllerDevice* dev = Input_getEntry(input, port);
                if (dev != NULL && dev->motorStop() == 0) {
                    ports[port].timer = 0;
                    ports[port].strength = 0;
                    ports[port].flags &= ~RUMBLE_ON;
                }
            }
        }
    }
}

static inline f32 Stick_abs(f32 v) {
    if (v < 0.0f) {
        return -v;
    }
    return v;
}

void InputRouter::stickToEvents(InputHandler* handler, ControllerDevice* dev) {
    f32 x = dev->getAxisValue(1);
    f32 y = dev->getAxisValue(2);

    if (Stick_abs(x) < 32.0f) {
        x = 0.0f;
    }
    if (Stick_abs(y) < 32.0f) {
        y = 0.0f;
    }

    if (x != 0.0f) {
        if (x > 0.0f) {
            if (gLastStickX < 0.0f) {
                ((InputDevice::Callback*)&handler->queue)->onReleased(dev, dev->getAnalogMap()[1], 0);
            }
            if (gLastStickX <= 0.0f) {
                ((InputDevice::Callback*)&handler->queue)->onPressed(dev, dev->getAnalogMap()[0], 0);
            }
        } else {
            if (gLastStickX > 0.0f) {
                ((InputDevice::Callback*)&handler->queue)->onReleased(dev, dev->getAnalogMap()[0], 0);
            }
            if (gLastStickX >= 0.0f) {
                ((InputDevice::Callback*)&handler->queue)->onPressed(dev, dev->getAnalogMap()[1], 0);
            }
        }
    } else if (gLastStickX < 0.0f) {
        ((InputDevice::Callback*)&handler->queue)->onReleased(dev, dev->getAnalogMap()[1], 0);
    } else if (gLastStickX > 0.0f) {
        ((InputDevice::Callback*)&handler->queue)->onReleased(dev, dev->getAnalogMap()[0], 0);
    }

    if (y != 0.0f) {
        if (y > 0.0f) {
            if (gLastStickY < 0.0f) {
                ((InputDevice::Callback*)&handler->queue)->onReleased(dev, dev->getAnalogMap()[2], 0);
            }
            if (gLastStickY <= 0.0f) {
                ((InputDevice::Callback*)&handler->queue)->onPressed(dev, dev->getAnalogMap()[3], 0);
            }
        } else {
            if (gLastStickY > 0.0f) {
                ((InputDevice::Callback*)&handler->queue)->onReleased(dev, dev->getAnalogMap()[3], 0);
            }
            if (gLastStickY >= 0.0f) {
                ((InputDevice::Callback*)&handler->queue)->onPressed(dev, dev->getAnalogMap()[2], 0);
            }
        }
    } else if (gLastStickY < 0.0f) {
        ((InputDevice::Callback*)&handler->queue)->onReleased(dev, dev->getAnalogMap()[2], 0);
    } else if (gLastStickY > 0.0f) {
        ((InputDevice::Callback*)&handler->queue)->onReleased(dev, dev->getAnalogMap()[3], 0);
    }

    gLastStickX = x;
    gLastStickY = y;
}

s32 InputRouter::processEvents() {
    ControllerDevice* dev = input->mouse;
    InputHandler* bound = NULL;
    if (dev != NULL) {
        bound = (InputHandler*)dev->handler;
    }
    for (s32 i = 0; i < 4; i++) {
        if (handlers[i] == NULL) {
            continue;
        }
        if (handlers[i] == bound) {
            do {  // the block's loop level decides which of `this` and `bound` gets the lower register
                stickToEvents(bound, dev);
            } while (0);
        }
        switch (handlers[i]->processEvents()) {
            case 0:
                return 0;
            case 8:
                return 8;
            case 2:
                mode = (mode + 1) % 4;
                setMode(mode);
                return 2;
        }
    }
    return -1;
}

void InputRouter::calcAxes(s32 i) {
    ControllerDevice* dev;
    if (handlers[i] == NULL) {
        return;
    }
    InputHandler* h = handlers[i];
    InputDevice::Callback* q = &h->queue;
    f32* axes = h->axes;
    for (s32 a = 0; a < 2; a++) {
        axes[a] = 0.0f;
    }
    for (s32 port = 0; port < 1; port++) {
        dev = Input_getEntry(input, port);
        if (dev == NULL || dev->handler != q) {
            continue;
        }
        for (s32 a = 0; a < 2; a++) {
            axes[a] += dev->getAxisValue(1 << a);
            if ((h->padAxes[a].plus & INPUT_PAD_BUTTON) && dev->getButtonState(h->padAxes[a].plus)) {
                axes[a] += 1.0f;
            }
            if ((h->padAxes[a].minus & INPUT_PAD_BUTTON) && dev->getButtonState(h->padAxes[a].minus)) {
                axes[a] += -1.0f;
            }
        }
    }
    dev = input->mouse;
    if (dev != NULL && dev->handler == q) {
        for (s32 a = 0; a < 2; a++) {
            axes[a] += dev->getAxisValue(1 << a) * 0.0625f;
        }
    }
    dev = input->keyboard;
    if (dev != NULL && dev->handler == q) {
        for (s32 a = 0; a < 2; a++) {
            if (dev->getButtonState(h->auxAxes[a].plus)) {
                axes[a] += 1.0f;
            }
            if (dev->getButtonState(h->auxAxes[a].minus)) {
                axes[a] += -1.0f;
            }
        }
    }
    for (s32 a = 0; a < 2; a++) {
        if (axes[a] > 1.0f) {
            axes[a] = 1.0f;
        } else if (axes[a] < -1.0f) {
            axes[a] = -1.0f;
        }
    }
}

void InputRouter::update(s32 dt) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (handlers[i] != NULL) {
            calcAxes(i);
            handlers[i]->updateAnalog(dt);
        }
    }
    for (i = 0; i < 1; i++) {
        s32 running = FALSE;
        if (ports[i].isRumbling()) {
            running = !ports[i].isPaused();
        }
        if (running) {
            ports[i].timer -= dt;
            if (ports[i].timer <= 0) {
                stopRumble(i);
            }
        }
    }
}

void InputRouter::bind(s32 handler, s32 device) {
    ControllerDevice* dev = NULL;
    switch (device) {
        case -1:
            break;
        case 2:
            dev = input->keyboard;
            break;
        case 1:
            dev = input->mouse;
            break;
        default:
            dev = Input_getEntry(input, device);
            break;
    }
    if (dev == NULL) {
        return;
    }
    if (handler == -1) {
        dev->handler = NULL;
        dev->setCodeMaps(NULL, NULL);
        dev->disable();
    } else if (handlers[handler] != NULL) {
        dev->handler = &handlers[handler]->queue;
        dev->hasAnalogHooks = 1;
        dev->enable();
        u16** buttons = &handlers[handler]->mapList[device * 2];
        u16** axes = &handlers[handler]->mapList[device * 2 + 1];
        dev->setCodeMaps(*buttons, *axes);
    }
}

void InputRouter::setMode(s32 m) {
    mode = m;
    switch (m) {
        case 1:
            bind(1, 0);
            bind(2, 2);
            bind(2, 1);
            break;
        case 2:
            bind(2, 0);
            bind(2, 2);
            bind(2, 1);
            break;
        case 3:
            bind(3, 0);
            bind(3, 2);
            bind(3, 1);
            break;
        case 0:
            bind(0, 0);
            bind(0, 2);
            bind(0, 1);
            break;
    }
}

u16 Input_FindCode(u16* map, s32 code) {
    for (u16 i = 0; i < 16; i++) {
        if (map[i] == code * 2) {
            return i;
        }
    }
    return 0xFFFF;
}

void InputRouter::setDeadZone(f32 deadzone) {
    ControllerDevice* dev = Input_getEntry(input, 0);
    if (dev != NULL) {
        dev->setDeadzone(deadzone * 11.0f);
    }
}
