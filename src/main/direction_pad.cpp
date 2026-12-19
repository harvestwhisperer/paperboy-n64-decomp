#include "common.h"
#include "types/input/direction_pad.h"
#include "src/main/direction_pad.h"

// Handler codes: 0x5 in bits 28-31, the listener's id from bit 24, the direction in the low
// bits.
static inline s32 dirTag(s32 dir) {
    return dir | 0x50000000;
}

static inline s32 shiftId(s32 id) {
    return id << 24;
}

#define DIRECTION_CODE(l, dir) (shiftId((l)->id) | dirTag(dir))

static inline s32 wrap4(s32 i) {
    if (i >= 0) {
        i %= 4;
    } else {
        i += 4;
    }
    return i;
}

// The direction the held buttons make, 0 for none.
s32 DirectionPad::getHeldDirection(InputDevice* dev) {
    s32 dir = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (dev->getButtonState(this->codes[i])) {
            dir = i * 2 + 1;
            if (dev->getButtonState(this->codes[wrap4(i - 1)])) {
                dir--;
            }
            if (dev->getButtonState(this->codes[wrap4(i + 1)])) {
                dir++;
            }
        }
    }
    return dir;
}

s32 DirectionPad::onPressed(InputDevice* dev, s32 code, s32 userData) {
    s32 dir = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (code == this->codes[i]) {
            dir = i * 2 + 1;
            if (dev->getButtonState(this->codes[wrap4(i - 1)])) {
                dir--;
            }
            if (dev->getButtonState(this->codes[wrap4(i + 1)])) {
                dir++;
            }
        }
    }
    if (dir != 0 && dir != this->direction) {
        if (dev->handler != NULL) {
            dev->handler->onReleased((ControllerDevice*)dev, DIRECTION_CODE(this, this->direction), userData);
            dev->handler->onPressed((ControllerDevice*)dev, DIRECTION_CODE(this, dir), userData);
        }
        this->direction = dir;
    }
    return 1;
}

s32 DirectionPad::onRepeat(InputDevice* dev, s32 code, s32 userData) {
    s32 dir = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (code == this->codes[i]) {
            dir = i * 2 + 1;
            if (dev->getButtonState(this->codes[wrap4(i - 1)])) {
                dir--;
            }
            if (dev->getButtonState(this->codes[wrap4(i + 1)])) {
                dir++;
            }
        }
    }
    if (dir != this->direction) {
        return 1;
    }
    if (dev->handler != NULL) {
        dev->handler->onRepeat(dev, DIRECTION_CODE(this, dir), userData);
    }
    return 1;
}

s32 DirectionPad::isActive() {
    return this->active;
}

s32 DirectionPad::getDirection() {
    return this->direction;
}

DirectionPad::DirectionPad() {
    this->init();
}

DirectionPad::~DirectionPad() {
    this->shutdown();
}

void DirectionPad::init() {
    this->active = 0;
    this->direction = 0;
    this->settleTime = 0;
    memset(this->codes, 0, sizeof(this->codes));
}

void DirectionPad::bind(s32 id, s32 code0, s32 code1, s32 code2, s32 code3) {
    this->id = id;
    this->codes[0] = code0;
    this->codes[1] = code1;
    this->active = 1;
    this->codes[2] = code2;
    this->codes[3] = code3;
}

s32 DirectionPad::shutdown() {
    if (this->active) {
        this->active = 0;
        this->direction = 0;
        this->settleTime = 0;
        memset(this->codes, 0, sizeof(this->codes));
    }
    return this->active == 0;
}

// Per tick: a changed direction is reported once it has held for 50 time units.
s32 DirectionPad_Tick(void* listener, s32 timestamp, void* device) {
    DirectionPad* l = (DirectionPad*)listener;
    InputDevice* dev = (InputDevice*)device;

    if (l->settleTime != 0) {
        if ((u32)timestamp >= l->settleTime) {
            s32 old = l->direction;
            l->settleTime = 0;
            l->direction = l->getHeldDirection(dev);
            if (dev->handler != NULL) {
                if (old != 0) {
                    dev->handler->onReleased((ControllerDevice*)dev, DIRECTION_CODE(l, old), timestamp);
                }
                if (l->direction != 0) {
                    dev->handler->onPressed((ControllerDevice*)dev, DIRECTION_CODE(l, l->direction), timestamp);
                }
            }
        }
    } else if (l->direction != l->getHeldDirection(dev)) {
        l->settleTime = timestamp + 50;
    }
    return 1;
}

s32 DirectionPad::wrapIndex(s32 index) {
    return wrap4(index);
}

// Key repeat: re-sends the current direction.
s32 DirectionPad_OnKeyRepeat(void* listener, s32 timestamp, void* device) {
    DirectionPad* l = (DirectionPad*)listener;
    InputDevice* dev = (InputDevice*)device;

    if (l->direction != 0) {
        dev->handler->onRepeat(dev, DIRECTION_CODE(l, l->direction), timestamp);
    }
    return 1;
}

// The direction `code` makes together with the held neighbouring buttons.
s32 DirectionPad::getCodeDirection(InputDevice* dev, s32 code) {
    s32 dir = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (code == this->codes[i]) {
            dir = i * 2 + 1;
            if (dev->getButtonState(this->codes[wrap4(i - 1)])) {
                dir--;
            }
            if (dev->getButtonState(this->codes[wrap4(i + 1)])) {
                dir++;
            }
        }
    }
    return dir;
}

s32 DirectionPad::onReleased(InputDevice* dev, s32 code, s32 userData) {
    s32 dir = this->getHeldDirection(dev);
    s32 old = this->direction;

    if (dir != old && dev->handler != NULL) {
        if (old != 0) {
            dev->handler->onReleased((ControllerDevice*)dev, DIRECTION_CODE(this, old), userData);
        }
        if (dir != 0) {
            dev->handler->onPressed((ControllerDevice*)dev, DIRECTION_CODE(this, dir), userData);
        }
        this->direction = dir;
    }
    return 1;
}
