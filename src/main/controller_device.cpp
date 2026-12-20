#include "common.h"
#include "types/input/controller_device.h"
#include "types/n64_controller_system.h"

s32 ControllerDevice::getButtonCount() {
    return 16;
}

s32 ControllerDevice::getAxisCount() {
    return 2;
}

void ControllerDevice::setDeadzone(s32 dz) {
    this->deadzone = dz;
}

void ControllerDevice::vfunc27() {
    this->flagB8 = 1;
}

s32 ControllerDevice::vfunc28() {
    this->flagB8 = 0;
    return 1;
}

void ControllerDevice::vfunc29() {
    this->flagBC = 1;
}

s32 ControllerDevice::vfunc30() {
    this->flagBC = 0;
    return 1;
}

s32 ControllerDevice::vfunc31() {
    return this->flagB8;
}

s32 ControllerDevice::vfunc32() {
    return this->flagBC;
}

void ControllerDevice::setPad(OSContPad* p) {
    this->pad = p;
}

OSPfs* ControllerDevice::getPfs() {
    return &this->pfs;
}

s32 ControllerDevice::hasRumblePak() {
    return this->rumblePakPresent;
}

ControllerDevice::ControllerDevice() {
    init();
}

ControllerDevice::~ControllerDevice() {
    disconnect();
}

void ControllerDevice::init() {
    InputDevice::init();
    this->system = NULL;
    memset(&this->prev, 0, sizeof(this->prev));
    memset(this->buttonStates, 0, 4);
    memset(this->sticks, 0, 8);
    this->numButtons = 14;
    this->numAxes = 2;
    this->repeatMask = 3;
    this->setDeadzone(11);
    this->flagBC = 0;
    this->flagB8 = 0;
    this->deviceType = 4;
    this->unk50 = 2;
    memset(&this->pfs, 0, sizeof(this->pfs));
    this->rumblePakPresent = 0;
}

s32 ControllerDevice::bind(InputManager* system, s32 port) {
    this->disconnect();
    this->system = system;
    this->port = port;
    this->enabled = 1;
    return 1;
}

s32 ControllerDevice::disconnect() {
    if (this->enabled) {
        return InputDevice::disconnect();
    }
    return 1;
}

/* A stick axis with the dead zone taken out, scaled to [-1, 1] (full tilt is 75). */
f32 ControllerDevice::scaleStick(s8 raw) {
    s32 stick;
    s32 dz;

    stick = raw;
    dz = this->deadzone;
    if (dz >= stick) {
        if (stick < -dz) {
            stick += dz;
        } else {
            stick = 0;
        }
    } else {
        stick -= dz;
    }
    f32 r = (f32)stick / (75.0f - (f32)this->deadzone);
    if (r > 1.0f) {
        r = 1.0f;
    } else if (r < -1.0f) {
        r = -1.0f;
    }
    return r;
}

void ControllerDevice::sendButtonChanges() {
    if (this->handler != NULL) {
        if (this->pad->button != this->prev.button) {
            s32 i = 0;
            s32 mask = 1;
            do {
                s32 curBit = this->pad->button & mask;
                if (curBit != (this->prev.button & mask)) {
                    this->onInput(i | INPUT_PAD_BUTTON, curBit != 0, 1);
                }
                i++;
                mask <<= 1;
            } while (i < 16);
        }
        if (this->hasAnalogHooks != 0) {
            this->sendStickChanges();
        }
    }
}

s32 ControllerDevice::getButtonState(s32 code) {
    switch (code & INPUT_KIND) {
        case INPUT_PAD_BUTTON:
            return this->prev.button & (1 << code);
        case INPUT_ANALOG:
            return this->buttonStates[code & INPUT_INDEX];
        default:
            return 0;
    }
}

f32 ControllerDevice::getAxisValue(s32 mask) {
    s32 m = 1;
    for (s32 i = 0; i < 2; i++, m <<= 1) {
        if (mask == m) {
            return this->sticks[i];
        }
    }
    return 0.0f;
}

// Updates the state behind a button or stick code and tells the handler, then the key repeat.
void ControllerDevice::onInput(s32 code, s32 value, s32 deliver) {
    s32 outCode = code & INPUT_KIND;
    s32 fullCode = code;
    code &= INPUT_INDEX;
    s8 state = value;
    s32 bit = 1 << code;

    switch (outCode) {
        case INPUT_PAD_BUTTON:
            if (state != 0) {
                this->prev.button |= bit;
            } else {
                this->prev.button &= ~bit;
            }
            outCode |= this->buttonMap[code];
            break;
        case INPUT_ANALOG:
            this->buttonStates[code] = state;
            outCode |= this->analogMap[code];
            break;
    }
    if (deliver != 0) {
        InputDevice::Callback* cb = this->handler;
        if (cb != NULL) {
            if (state != 0) {
                cb->onPressed(this, outCode, this->timestamp);
            } else {
                cb->onReleased(this, outCode, this->timestamp);
            }
        }
    }
    InputDevice::onInput(fullCode, state, deliver);
}

void ControllerDevice::onRepeat(s32 axis, f32 val) {
    s32 mask = 1;
    if (!this->enabled) {
        return;
    }
    for (s32 i = 0; i < 7; i++, mask <<= 1) {
        if (axis == mask) {
            this->sticks[i] = val;
        }
    }
}

s32 ControllerDevice::motorInit() {
    if (this->system == NULL) {
        return 1;
    }
    return this->mapMotorResult(((N64ControllerSystem*)this->system)->motorInit(&this->pfs, this->port));
}

s32 ControllerDevice::motorStart() {
    if (this->system == NULL && this->rumblePakPresent != 0) {
        return 1;
    }
    return this->mapMotorResult(((N64ControllerSystem*)this->system)->motorStart(&this->pfs));
}

s32 ControllerDevice::motorStop() {
    if (this->system == NULL && this->rumblePakPresent != 0) {
        return 1;
    }
    return this->mapMotorResult(((N64ControllerSystem*)this->system)->motorStop(&this->pfs));
}

s32 ControllerDevice::mapMotorResult(s32 rc) {
    switch (rc) {
        case 0:
            this->rumblePakPresent = 1;
            return 0;
        case 1:
            this->rumblePakPresent = 0;
            return 1;
        case 4:
            this->rumblePakPresent = 0;
            return 3;
        default:
            this->rumblePakPresent = 0;
            return 2;
    }
}

s32 ControllerDevice::motorReset() {
    if (this->system == NULL && this->rumblePakPresent != 0) {
        return 1;
    }
    ((N64ControllerSystem*)this->system)->motorInit(&this->pfs, this->port);
    return this->mapMotorResult(((N64ControllerSystem*)this->system)->motorForceStop(&this->pfs));
}

f32 ControllerDevice::getAxisRaw(s32 axis) {
    return this->sticks[axis];
}

s32 ControllerDevice::vfunc15() {
    return 0;
}

s32 ControllerDevice::vfunc14() {
    return 0;
}

s32 ControllerDevice::vfunc16() {
    return 0;
}

s32 ControllerDevice::vfunc17() {
    return 0;
}

void ControllerDevice::vfunc22() {
}

void ControllerDevice::vfunc21() {
}

void ControllerDevice::vfunc23() {
}

void ControllerDevice::vfunc24() {
}

void ControllerDevice::vfunc25() {
}

void ControllerDevice::vfunc26() {
}

void ControllerDevice::sendStickChanges() {
    this->sendAxisChange(this->scaleStick(this->pad->stick_x), this->sticks[0], INPUT_ANALOG);
    this->sendAxisChange(this->scaleStick(this->pad->stick_y), this->sticks[1], INPUT_ANALOG | 2);
}

s32 ControllerDevice::update(s32 arg1) {
    if (this->pad->errno != 0) {
        s32 err = this->pad->errno & CONT_NO_RESPONSE_ERROR;
        return err != 0;
    }
    this->pad->stick_y = -this->pad->stick_y;
    this->sendButtonChanges();
    this->sticks[0] = this->scaleStick(this->pad->stick_x);
    this->sticks[1] = this->scaleStick(this->pad->stick_y);
    this->prev = *this->pad;
    InputDevice::update(arg1);
    return 0;
}
