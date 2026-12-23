#include "common.h"
#include "types/input/input_device.h"
#include "types/input/direction_pad.h"
#include "types/util/input_event_queue.h"
#include "types/gol_string_table.h"
#include "src/main/input_device.h"
#include "src/main/direction_pad.h"
#include "src/main/math.h"

// Built -O3 (Makefile O3_SRCS): only sendAxisChange and updateRepeat are emitted in place, the rest at the end of
// the TU in reverse order.

u16 gIdentityCodeMap[256];

static inline const u16* emptyEntry() {
    static const u16 entry[4] = { 0 };
    return entry;
}

void InputDevice::sendAxisChange(f32 val, f32 prev, u32 id) {
    s32 pressed = -1;
    s32 released = pressed;
    u32 code = id;
    id &= INPUT_INDEX;
    if (val > 0.0f) {
        if (prev <= 0.0f)
            pressed = id;
        if (this->getButtonState(code + 1)) {
            released = id + 1;
        }
    } else if (val < 0.0f) {
        if (prev >= 0.0f)
            pressed = id + 1;
        if (this->getButtonState(code)) {
            released = id;
        }
    } else {
        if (this->getAxisRaw(id >> 1) > 0.0f) {
            released = id;
        } else if (this->getAxisRaw(id >> 1) < 0.0f) {
            released = id + 1;
        }
    }
    if (pressed >= 0) {
        this->onInput(pressed | INPUT_ANALOG, 1, 1);
    }
    if (released >= 0) {
        this->onInput(released | INPUT_ANALOG, 0, 1);
    }
}

void InputDevice::updateRepeat(s32 delta) {
    u32 prefix = 0;
    this->repeatTimer -= delta;
    if (!this->repeatEnabled)
        return;
    if (this->repeatTimer > 0)
        return;
    if (!this->handler)
        return;

    switch (this->deviceType) {
        case 4:
            prefix = INPUT_PAD_BUTTON;
            break;
        case 3:
            prefix = INPUT_10000000;
            break;
        case 2:
            prefix = INPUT_20000000;
            break;
    }
    s32 repeated = 0;
    s32 i = repeated;
    while (1) {
        if (i >= this->getButtonCount())
            break;
        if (this->getButtonState(prefix | i)) {
            repeated++;
            this->handler->onRepeat(this, prefix | this->buttonMap[i], this->timestamp);
        }
        i++;
    }
    if (this->hasAnalogHooks) {
        s32 j = 0;
        while (1) {
            if (j >= this->getAxisCount() * 2)
                break;
            if (this->getButtonState(j | INPUT_ANALOG)) {
                repeated++;
                this->handler->onRepeat(this, this->analogMap[j] | INPUT_ANALOG, this->timestamp);
            }
            j++;
        }
    }
    if (repeated) {
        this->repeatTimer = this->repeatRate;
    } else {
        this->repeatTimer = this->repeatDelay;
    }
    for (s32 k = 0; k < this->listenerCount; k++) {
        this->listeners[k]->onKeyRepeat(this->timestamp, this);
    }
}

u32 InputDevice::isEnabled() {
    return this->enabled;
}

s32 InputDevice::getAnalogHooks() {
    return this->hasAnalogHooks;
}

u32 Input_GetCodeType(u32 id) {
    return id & INPUT_KIND;
}

u32 InputEvent::getCodeType() {
    return (u32)code & INPUT_KIND;
}

InputDevice::Callback* InputDevice::getHandler() {
    return this->handler;
}

s32 InputDevice::getRepeatRate() {
    return this->repeatRate;
}

s32 InputDevice::getNumButtons() {
    return this->numButtons;
}

s32 InputDevice::getNumAxes() {
    return this->numAxes;
}

char* InputDevice::getName() {
    return this->name;
}

s32 InputDevice::getRepeatMask() {
    return this->repeatMask;
}

s32 InputDevice::getDeviceType() {
    return this->deviceType;
}

s32 InputDevice::func_80041CB0() {
    return this->unk50;
}

s32 InputDevice::getPort() {
    return this->port;
}

s32 InputDevice::func_80041C98() {
    return this->unk10;
}

void InputDevice::setHandler(InputDevice::Callback* val) {
    this->handler = val;
}

void InputDevice::setDeviceType(s32 val) {
    this->deviceType = val;
}

void InputDevice::func_80041C80(s32 val) {
    this->unk50 = val;
}

void InputDevice::setRepeatRate(s32 a1) {
    setRepeat(a1, this->repeatDelay);
}

void InputDevice::setButtonNames(GolStringTable* val) {
    this->buttonNames = val;
}

void InputDevice::setAnalogNames(GolStringTable* val) {
    this->analogNames = val;
}

void InputDevice::disableAnalogHooks() {
    this->hasAnalogHooks = 0;
}

void InputDevice::enableAnalogHooks() {
    this->hasAnalogHooks = 1;
}

void InputDevice::disableRepeat() {
    this->repeatEnabled = 0;
}

void InputDevice::setRepeatInterval(s32 a1) {
    enableRepeat(a1, a1);
}

s32 InputDevice::setDirty() {
    this->dirty = 1;
    return 1;
}

s32 InputDevice::isDirty() {
    return this->dirty;
}

InputDevice::InputDevice() {
    u16 i = 0;
    do {
        gIdentityCodeMap[i] = i;
        i++;
    } while (i < 256);
    init();
}

InputDevice::~InputDevice() {
    disconnect();
}

void InputDevice::init() {
    this->dirty = 0;
    this->hasAnalogHooks = 0;
    this->repeatEnabled = 0;
    this->active = 0;
    this->enabled = 0;
    this->analogMap = gIdentityCodeMap;
    this->buttonMap = gIdentityCodeMap;
    memset(this->listeners, 0, sizeof(this->listeners));
    this->unk10 = 0;
    this->buttonNames = 0;
    this->analogNames = 0;
    this->numButtons = 0;
    this->numAxes = 0;
    this->listenerCount = 0;
    this->deviceType = 0;
    this->unk50 = 0;
    this->repeatMask = 0;
    this->port = 0;
    this->timestamp = 0;
    this->repeatRate = 0;
    this->repeatTimer = 0;
    this->name[0] = 0;
    this->handler = 0;
}

s32 InputDevice::disconnect() {
    if (this->enabled == 0) {
        return 1;
    }
    this->init();
    return this->enabled < 1;
}

void InputDevice::releaseAllButtons() {
    u32 prefix = 0;
    switch (this->deviceType) {
        case 4:
            prefix = INPUT_PAD_BUTTON;
            break;
        case 3:
            prefix = INPUT_10000000;
            break;
        case 2:
            prefix = INPUT_20000000;
            break;
    }
    s32 i = 0;
    while (1) {
        if (i >= this->getButtonCount())
            break;
        if (this->getButtonState(prefix | i)) {
            this->onInput(prefix | i, 0, 1);
        }
        i++;
    }
}

s32 InputDevice::update(s32 delta) {
    s32 i = 0;
    this->timestamp += delta;
    while (i < this->listenerCount) {
        this->listeners[i]->tick(this->timestamp, this);
        i++;
    }
    this->updateRepeat(delta);
    return 0;
}

void InputDevice::enableRepeat(s32 rate, s32 delay) {
    this->repeatDelay = delay;
    this->repeatRate = rate;
    this->repeatEnabled = 1;
    this->repeatTimer = this->repeatDelay;
}

void InputDevice::setRepeat(s32 rate, s32 delay) {
    if (rate) {
        this->repeatDelay = delay;
        this->repeatRate = rate;
        this->repeatEnabled = 1;
        this->repeatTimer = this->repeatDelay;
    } else {
        this->repeatEnabled = 0;
    }
}

void InputDevice::setName(const char* n) {
    strncpy(this->name, n, 31);
    this->name[31] = 0;
}

void InputDevice::setCodeMaps(u16* a1, u16* a2) {
    this->buttonMap = a1;
    if (!a1) {
        this->buttonMap = gIdentityCodeMap;
    }
    this->analogMap = a2;
    if (!a2) {
        this->analogMap = gIdentityCodeMap;
    }
}

u16* InputDevice::getButtonMap() {
    if (this->buttonMap == gIdentityCodeMap)
        return 0;
    return this->buttonMap;
}

u16* InputDevice::getAnalogMap() {
    if (this->analogMap == gIdentityCodeMap)
        return 0;
    return this->analogMap;
}

const u16* InputDevice::getCodeName(s32 code) {
    u16 index = code;
    GolStringTable* device;
    code &= INPUT_KIND;
    u32 type = code;
    switch (type) {
        case INPUT_10000000:
        case INPUT_20000000:
        case INPUT_PAD_BUTTON:
            device = this->buttonNames;
            break;
        case INPUT_ANALOG:
            device = this->analogNames;
            break;
        default:
            return emptyEntry();
    }
    if (device && index < device->count) {
        return device->getEntry(index);
    }
    return emptyEntry();
}

void InputDevice::resetRepeatAxes() {
    s32 mask = 1;
    s32 buttons = this->repeatMask;
    s32 i = 0;
    while (i < 16) {
        if (mask & buttons) {
            this->onRepeat(mask, 0);
        }
        i++;
        mask <<= 1;
    }
}

void InputDevice::onInput(s32 a1, s32 value, s32 deliver) {
    s8 save = value;
    if (save) {
        this->repeatTimer = this->repeatDelay;
    }
}

s32 InputDevice::getDirection(s32 axis1, s32 axis2) {
    f32 x = this->getAxisValue(axis1);
    f32 y = this->getAxisValue(axis2);
    if (axis1 == 2) {
        x = -x;
    } else if (axis2 == 2) {
        y = -y;
    }
    if (x == 0.0f) {
        if (y == 0.0f)
            return 0;
        if (y > 0.0f)
            return 3;
        return 7;
    }
    if (y == 0.0f) {
        if (x > 0.0f)
            return 1;
        return 5;
    }
    f32 angle = atanf(y / x);
    if (x < 0.0f) {
        angle = angle + 3.14159265f;
    }
    if (angle < 0.0f) {
        angle = angle + 6.28318530f;
    }
    angle = angle + 0.3926999867f;
    angle = angle / 0.78539816f;
    return (s32)angle + 1;
}

s32 InputDevice::addListener(DirectionPad* listener) {
    this->listeners[this->listenerCount++] = listener;
    return this->listenerCount;
}

s32 InputDevice::removeListener(DirectionPad* listener) {
    s32 i = 0;
    while (i < this->listenerCount) {
        if (this->listeners[i] == listener) {
            while (i < 4) {
                this->listeners[i] = this->listeners[i + 1];
                i++;
            }
            this->listenerCount--;
            return 1;
        }
        i++;
    }
    return 0;
}

s32 InputDevice::getButtonCount() {
    return 256;
}

s32 InputDevice::getAxisCount() {
    return 16;
}

s32 InputDevice::vfunc18() {
    return 0;
}

void InputDevice::poll() {
}

s32 InputDevice::isActive() {
    return this->active;
}

s32 InputDevice::enable() {
    this->active = 1;
    return 1;
}

s32 InputDevice::disable() {
    this->active = 0;
    return 0;
}

s32 InputDevice::motorReset() {
    return this->motorStop();
}
