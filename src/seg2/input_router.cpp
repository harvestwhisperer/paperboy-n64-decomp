#include "common.h"
#pragma implementation "input_router.h"
#include "types/input_router.h"
#include "types/input_handler.h"
#include "types/n64_controller_system.h"
#include "types/input/input_device.h"
#include "types/app.h"
#include "types/game.h"
#include "src/main/game_context.h"
#include "src/seg2/input_router.h"
#include "src/seg2/player_input.h"

// Inlined into the router's constructor and destructor; #pragma implementation also emits
// them at the end of the TU, in reverse order.
inline InputRouter_Port::InputRouter_Port() {
    flags = 0;
    timer = 0;
    strength = 0;
}

inline InputRouter_Port::~InputRouter_Port() {
}

#ifdef NON_MATCHING
void InputRouter::init() {  // differs: the port loop keeps its counter and offset in other registers; flags set through a computed address
    input = gGameContextPtr->unk48->getControllerSystem();
    mode = 0;
    for (s32 i = 0; i < 4; i++) {
        handlers[i] = NULL;
    }
    for (s32 port = 0; port < 1; port++) {
        ControllerDevice* dev = input->entries[port];
        if (dev != NULL && dev->pakInit() == 0) {
            ports[port].flags |= 1;
        }
    }
}
#else
INCLUDE_ASM("src/seg2/input_router", init__11InputRouter);
#endif

#ifdef NON_MATCHING
void InputRouter::stopRumble(s32 port) {  // differs: the ROM reloads the port's flags for each test (offset + this)
    if (port < 1 && gGameSubContext->unk168 == 0 && (ports[port].flags & 1) && (ports[port].flags & 2)) {
        ControllerDevice* dev = input->entries[port];
        if (dev != NULL && dev->motorStop() == 0) {
            InputRouter_Port* p = &ports[port];
            p->timer = 0;
            p->strength = 0;
            p->flags &= ~2;
        }
    }
}
#else
INCLUDE_ASM("src/seg2/input_router", stopRumble__11InputRouterl);
#endif

#ifdef NON_MATCHING
void InputRouter::stickToEvents(InputHandler* handler, ControllerDevice* dev) {  // differs: the handler and device swap registers; float zero kept in another register
    InputDevice::Callback* q = &handler->queue;
    f32 x = dev->getAxisValue(1);
    f32 y = dev->getAxisValue(2);
    f32 ax;

    ax = x;
    if (x < 0.0f) {
        ax = -x;
    }
    if (ax < 32.0f) {
        x = 0.0f;
    }
    ax = y;
    if (y < 0.0f) {
        ax = -y;
    }
    if (ax < 32.0f) {
        y = 0.0f;
    }

    if (x != 0.0f) {
        if (x > 0.0f) {
            if (gLastStickX < 0.0f) {
                q->onReleased(dev, dev->getAnalogMap()[1], 0);
            }
            if (gLastStickX <= 0.0f) {
                q->onPressed(dev, dev->getAnalogMap()[0], 0);
            }
        } else {
            if (gLastStickX > 0.0f) {
                q->onReleased(dev, dev->getAnalogMap()[0], 0);
            }
            if (gLastStickX >= 0.0f) {
                q->onPressed(dev, dev->getAnalogMap()[1], 0);
            }
        }
    } else if (gLastStickX < 0.0f) {
        q->onReleased(dev, dev->getAnalogMap()[1], 0);
    } else if (gLastStickX > 0.0f) {
        q->onReleased(dev, dev->getAnalogMap()[0], 0);
    }

    if (y != 0.0f) {
        if (y > 0.0f) {
            if (gLastStickY < 0.0f) {
                q->onReleased(dev, dev->getAnalogMap()[2], 0);
            }
            if (gLastStickY <= 0.0f) {
                q->onPressed(dev, dev->getAnalogMap()[3], 0);
            }
        } else {
            if (gLastStickY > 0.0f) {
                q->onReleased(dev, dev->getAnalogMap()[3], 0);
            }
            if (gLastStickY >= 0.0f) {
                q->onPressed(dev, dev->getAnalogMap()[2], 0);
            }
        }
    } else if (gLastStickY < 0.0f) {
        q->onReleased(dev, dev->getAnalogMap()[2], 0);
    } else if (gLastStickY > 0.0f) {
        q->onReleased(dev, dev->getAnalogMap()[3], 0);
    }

    gLastStickX = x;
    gLastStickY = y;
}
#else
INCLUDE_ASM("src/seg2/input_router", stickToEvents__11InputRouterP12InputHandlerP16ControllerDevice);
#endif

#ifdef NON_MATCHING
s32 InputRouter::processEvents() {  // differs: this and the bound handler swap saved registers
    ControllerDevice* dev = (ControllerDevice*)input->unk3C;
    InputHandler* bound = NULL;
    if (dev != NULL) {
        bound = (InputHandler*)dev->handler;
    }
    for (s32 i = 0; i < 4; i++) {
        if (handlers[i] == NULL) {
            continue;
        }
        if (handlers[i] == bound) {
            stickToEvents(bound, dev);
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
#else
INCLUDE_ASM("src/seg2/input_router", processEvents__11InputRouter);
#endif

#ifdef NON_MATCHING
void InputRouter::calcAxes(s32 i) {  // differs: loop and pointer registers differ
    InputHandler* h = handlers[i];
    ControllerDevice* dev;
    s32 a;

    if (h == NULL) {
        return;
    }
    f32* axes = h->axes;
    for (a = 0; a < 2; a++) {
        axes[a] = 0.0f;
    }
    for (s32 port = 0; port < 1; port++) {
        dev = input->entries[port];
        if (dev == NULL || dev->handler != &h->queue) {
            continue;
        }
        for (a = 0; a < 2; a++) {
            axes[a] += dev->getAxisValue(1 << a);
            if ((h->unk44[a].unk0 & 0x30000000) && dev->getButtonState(h->unk44[a].unk0)) {
                axes[a] += 1.0f;
            }
            if ((h->unk44[a].unk4 & 0x30000000) && dev->getButtonState(h->unk44[a].unk4)) {
                axes[a] += -1.0f;
            }
        }
    }
    dev = input->unk3C;
    if (dev != NULL && dev->handler == &h->queue) {
        for (a = 0; a < 2; a++) {
            axes[a] += dev->getAxisValue(1 << a) * 0.0625f;
        }
    }
    dev = input->unk38;
    if (dev != NULL && dev->handler == &h->queue) {
        for (a = 0; a < 2; a++) {
            if (dev->getButtonState(h->unk34[a].unk0)) {
                axes[a] += 1.0f;
            }
            if (dev->getButtonState(h->unk34[a].unk4)) {
                axes[a] += -1.0f;
            }
        }
    }
    for (a = 0; a < 2; a++) {
        if (axes[a] > 1.0f) {
            axes[a] = 1.0f;
        } else if (axes[a] < -1.0f) {
            axes[a] = -1.0f;
        }
    }
}
#else
INCLUDE_ASM("src/seg2/input_router", calcAxes__11InputRouterl);
#endif

#ifdef NON_MATCHING
void InputRouter::update(s32 dt) {  // differs: the port loop's address computation (offset + this, flags reloaded)
    s32 i;
    for (i = 0; i < 4; i++) {
        if (handlers[i] != NULL) {
            calcAxes(i);
            handlers[i]->updateAnalog(dt);
        }
    }
    for (i = 0; i < 1; i++) {
        s32 running = FALSE;
        if (ports[i].flags & 2) {
            running = !(ports[i].flags & 4);
        }
        if (running) {
            ports[i].timer -= dt;
            if (ports[i].timer <= 0) {
                stopRumble(i);
            }
        }
    }
}
#else
INCLUDE_ASM("src/seg2/input_router", update__11InputRouterl);
#endif

static inline InputHandler_Maps* Handler_maps(InputHandler* h, s32 i) {
    return &h->maps[i];
}

#ifdef NON_MATCHING
void InputRouter::bind(s32 handler, s32 device) {  // differs: the maps element address is copied to a second register
    ControllerDevice* dev = NULL;
    switch (device) {
        case -1:
            break;
        case 2:
            dev = input->unk38;
            break;
        case 1:
            dev = input->unk3C;
            break;
        default:
            dev = input->entries[device];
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
        dev->setCodeMaps(Handler_maps(handlers[handler], device)->buttons,
                           Handler_maps(handlers[handler], device)->axes);
    }
}
#else
INCLUDE_ASM("src/seg2/input_router", bind__11InputRouterll);
#endif

void InputRouter::setDeadZone(f32 deadzone) {
    ControllerDevice* dev = input->entries[0];
    if (dev != NULL) {
        dev->setDeadzone(deadzone * 11.0f);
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

void InputRouter::setHandler(s32 i, InputHandler* handler) {
    handlers[i] = handler;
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

void InputRouter::func_800D5A94() {
}

void InputRouter::replayPlayerInput() {
    ((PlayerInput*)handlers[1])->replayChanges(1);
}

void InputRouter::checkRumblePaks() {
    for (s32 port = 0; port < 1; port++) {
        ControllerDevice* dev = input->entries[port];
        if (dev != NULL) {
            dev->pakCheck();
        }
    }
}

#ifdef NON_MATCHING
void InputRouter::resumeRumble(s32 port) {  // differs: the ROM reloads the port's flags for each test (offset + this)
    if (port < 1) {
        s32 on = FALSE;
        if (ports[port].flags & 1) {
            on = (ports[port].flags & 2) != 0;
        }
        if (on) {
            ControllerDevice* dev = input->entries[port];
            if (dev != NULL) {
                dev->motorStart();
            }
        }
        ports[port].flags &= ~4;
    }
}
#else
INCLUDE_ASM("src/seg2/input_router", resumeRumble__11InputRouterl);
#endif

#ifdef NON_MATCHING
void InputRouter::pauseRumble(s32 port) {  // differs: the ROM reloads the port's flags for each test (offset + this)
    if (port < 1) {
        s32 on = FALSE;
        if (ports[port].flags & 1) {
            on = (ports[port].flags & 2) != 0;
        }
        if (on) {
            ControllerDevice* dev = input->entries[port];
            if (dev == NULL) {
                return;
            }
            dev->motorStop();
        }
        ports[port].flags |= 4;
    }
}
#else
INCLUDE_ASM("src/seg2/input_router", pauseRumble__11InputRouterl);
#endif

#ifdef NON_MATCHING
void InputRouter::startRumble(s32 port, s32 time, f32 strength) {  // differs: the port's address is offset + this
    if (port < 1 && gGameSubContext->unk168 == 0 && (ports[port].flags & 1)) {
        ControllerDevice* dev = input->entries[port];
        if (dev != NULL && dev->motorStart() == 0) {
            InputRouter_Port* p = &ports[port];
            if (p->timer < time) {
                p->timer = time;
                p->strength = strength;
            }
            p->flags |= 2;
        }
    }
}
#else
INCLUDE_ASM("src/seg2/input_router", startRumble__11InputRouterllf);
#endif

s32 InputRouter::hasRumblePak() {
    input = gGameContextPtr->unk48->getControllerSystem();
    for (u8 i = 0; i < 1; i++) {
        ControllerDevice* dev = input->entries[0];
        if (dev != NULL) {
            return dev->pakInit() == 0;
        }
    }
    return 0;
}

void InputRouter::clearQueues() {
    for (s32 i = 0; i < 4; i++) {
        if (handlers[i] != NULL) {
            handlers[i]->queue.clear();
        }
    }
}

InputRouter::~InputRouter() {
    gInputRouter = NULL;
}

InputRouter::InputRouter() {
    gInputRouter = this;
}
