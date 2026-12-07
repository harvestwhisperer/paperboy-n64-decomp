#include "common.h"
#include "types/input/input_device.h"
#include "types/n64_controller_system.h"

/* A stick axis with the dead zone taken out, scaled to [-1, 1] (full tilt is 75). */
static inline f32 stickValue(ControllerDevice* self, s8 raw) {
    s32 stick;
    s32 dz;

    stick = raw;
    dz = self->deadzone;
    if (dz >= stick) {
        if (stick < -dz) {
            stick += dz;
        } else {
            stick = 0;
        }
    } else {
        stick -= dz;
    }
    f32 r = (f32)stick / (75.0f - (f32)self->deadzone);
    if (r > 1.0f) {
        r = 1.0f;
    } else if (r < -1.0f) {
        r = -1.0f;
    }
    return r;
}

void ControllerDevice::sendStickChanges() {
    this->sendAxisChange(stickValue(this, this->pad->stick_x), this->sticks[0], 0x40000000);
    this->sendAxisChange(stickValue(this, this->pad->stick_y), this->sticks[1], 0x40000002);
}

s32 ControllerDevice::update(s32 arg1) {
    s32 mask;
    s32 i;

    if (this->pad->errno != 0) {
        s32 err = this->pad->errno & 8;
        return err != 0;
    }
    this->pad->stick_y = -this->pad->stick_y;
    if (this->handler != NULL) {
        if (this->pad->button != this->prev.button) {
            i = 0;
            mask = 1;
            do {
                s32 curBit = this->pad->button & mask;
                if (curBit != (this->prev.button & mask)) {
                    this->onInput(i | 0x30000000, curBit != 0, 1);
                }
                i++;
                mask <<= 1;
            } while (i < 16);
        }
        if (this->hasAnalogHooks != 0) {
            this->sendStickChanges();
        }
    }
    this->sticks[0] = stickValue(this, this->pad->stick_x);
    this->sticks[1] = stickValue(this, this->pad->stick_y);
    this->prev = *this->pad;
    InputDevice::update(arg1);
    return 0;
}

void ControllerDevice::vfunc26() {
}

void ControllerDevice::vfunc25() {
}

void ControllerDevice::vfunc24() {
}

void ControllerDevice::vfunc23() {
}

void ControllerDevice::vfunc21() {
}

void ControllerDevice::vfunc22() {
}

s32 ControllerDevice::vfunc17() {
    return 0;
}

s32 ControllerDevice::vfunc16() {
    return 0;
}

s32 ControllerDevice::vfunc14() {
    return 0;
}

s32 ControllerDevice::vfunc15() {
    return 0;
}

f32 ControllerDevice::getAxisRaw(s32 axis) {
    return this->sticks[axis];
}

static inline s32 mapPfsRc(ControllerDevice* self, s32 rc) {
    switch (rc) {
        case 0:
            self->pakPresent = 1;
            return 0;
        case 1:
            self->pakPresent = 0;
            return 1;
        case 4:
            self->pakPresent = 0;
            return 3;
        default:
            self->pakPresent = 0;
            return 2;
    }
}

s32 ControllerDevice::pakCheck() {
    if (this->system == NULL && this->pakPresent != 0) {
        return 1;
    }
    ((N64ControllerSystem*)this->system)->motorInit(&this->pfs, this->port);
    return mapPfsRc(this, ((N64ControllerSystem*)this->system)->motorForceStop(&this->pfs));
}

s32 ControllerDevice::mapPakResult(s32 rc) {
    return mapPfsRc(this, rc);
}

s32 ControllerDevice::motorStop() {
    if (this->system == NULL && this->pakPresent != 0) {
        return 1;
    }
    return this->mapPakResult(((N64ControllerSystem*)this->system)->motorStop(&this->pfs));
}

s32 ControllerDevice::motorStart() {
    if (this->system == NULL && this->pakPresent != 0) {
        return 1;
    }
    return this->mapPakResult(((N64ControllerSystem*)this->system)->motorStart(&this->pfs));
}

s32 ControllerDevice::pakInit() {
    if (this->system == NULL) {
        return 1;
    }
    return this->mapPakResult(((N64ControllerSystem*)this->system)->motorInit(&this->pfs, this->port));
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

#ifdef NON_MATCHING
void ControllerDevice::onInput(s32 code, s32 value, s32 deliver) {  // differs: value and index in t0/a0 (ROM: a0/a1)
    s8 state;
    s32 outCode;
    s32 codeSave;
    s32 idx;
    s32 bit;

    outCode = code & 0xF0000000;
    codeSave = code;
    idx = codeSave & 0xFFFF;
    state = value;
    bit = 1 << idx;

    switch (outCode) {
        case 0x30000000:
            if (state != 0) {
                this->prev.button = this->prev.button | bit;
            } else {
                this->prev.button = this->prev.button & ~bit;
            }
            outCode |= this->buttonMap[idx];
            break;
        case 0x40000000:
            this->buttonStates[idx] = state;
            outCode |= this->analogMap[idx];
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
    InputDevice::onInput(codeSave, state, deliver);
}
#else
INCLUDE_ASM("src/main/controller_device", onInput__16ControllerDevicelll);
#endif

f32 ControllerDevice::getAxisValue(s32 mask) {
    s32 m = 1;
    for (s32 i = 0; i < 2; i++, m <<= 1) {
        if (mask == m) {
            return this->sticks[i];
        }
    }
    return 0.0f;
}

s32 ControllerDevice::getButtonState(s32 code) {
    switch (code & 0xF0000000) {
        case 0x30000000:
            return this->prev.button & (1 << code);
        case 0x40000000:
            return this->buttonStates[code & 0xFFFF];
        default:
            return 0;
    }
}

void ControllerDevice::sendButtonChanges() {
    if (this->handler != NULL) {
        if (this->pad->button != this->prev.button) {
            s32 i = 0;
            s32 mask = 1;
            do {
                s32 curBit = this->pad->button & mask;
                if (curBit != (this->prev.button & mask)) {
                    this->onInput(i | 0x30000000, curBit != 0, 1);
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

INCLUDE_RODATA("src/main/controller_device", _vt.16ControllerDevice);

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

s32 ControllerDevice::disconnect() {
    if (this->enabled) {
        return InputDevice::disconnect();
    }
    return 1;
}

s32 ControllerDevice::bind(InputManager* system, s32 port) {
    this->disconnect();
    this->system = system;
    this->port = port;
    this->enabled = 1;
    return 1;
}

void ControllerDevice::init() {
    InputDevice::init();
    this->system = NULL;
    memset(&this->prev, 0, sizeof(this->prev));
    memset(this->buttonStates, 0, 4);
    memset(this->sticks, 0, 8);
    this->unk44 = 0xE;
    this->unk48 = 2;
    this->repeatMask = 3;
    this->setDeadzone(0xB);
    this->flagBC = 0;
    this->flagB8 = 0;
    this->deviceType = 4;
    this->unk50 = 2;
    memset(&this->pfs, 0, 0x68);
    this->pakPresent = 0;
}

ControllerDevice::~ControllerDevice() {
    disconnect();
}

ControllerDevice::ControllerDevice() {
    init();
}

s32 ControllerDevice::isPakPresent() {
    return this->pakPresent;
}

OSPfs* ControllerDevice::getPfs() {
    return &this->pfs;
}

void ControllerDevice::setPad(OSContPad* p) {
    this->pad = p;
}

s32 ControllerDevice::vfunc32() {
    return this->flagBC;
}

s32 ControllerDevice::vfunc31() {
    return this->flagB8;
}

s32 ControllerDevice::vfunc30() {
    this->flagBC = 0;
    return 1;
}

void ControllerDevice::vfunc29() {
    this->flagBC = 1;
}

s32 ControllerDevice::vfunc28() {
    this->flagB8 = 0;
    return 1;
}

void ControllerDevice::vfunc27() {
    this->flagB8 = 1;
}

void ControllerDevice::setDeadzone(s32 dz) {
    this->deadzone = dz;
}

s32 ControllerDevice::getAxisCount() {
    return 2;
}

s32 ControllerDevice::getButtonCount() {
    return 0x10;
}

#if defined(VERSION_PAL)
INCLUDE_ASM("src/main/controller_device", func_pal_80048A54);

INCLUDE_ASM("src/main/controller_device", func_pal_80048A5C);
#endif
