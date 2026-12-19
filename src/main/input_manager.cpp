#include "common.h"
#include "types/input/input_manager.h"

void InputManager::resumeDevices() {
    for (u32 i = 0; i < 4; i++) {
        if (this->suspended[i]) {
            this->suspended[i] = (this->entries[i]->enable() == 0);
        }
    }
    if (this->keyboardSuspended && this->keyboard) {
        this->keyboardSuspended = (this->keyboard->enable() == 0);
    }
    if (this->mouseSuspended && this->mouse) {
        this->mouseSuspended = (this->mouse->enable() == 0);
    }
}

void InputManager::suspendDevices() {
    for (u32 i = 0; i < 4; i++) {
        if (this->entries[i] && this->entries[i]->isActive()) {
            this->suspended[i] = 1;
            this->entries[i]->disable();
        }
    }
    if (this->keyboard && this->keyboard->isActive()) {
        this->keyboardSuspended = 1;
        this->keyboard->disable();
    }
    if (this->mouse && this->mouse->isActive()) {
        this->mouseSuspended = 1;
        this->mouse->disable();
    }
}

s32 InputManager::isStarted() {
    return this->started;
}

s32 InputManager::func_80042174() {
    return this->unk2C;
}

s32 InputManager::func_80042168() {
    return this->unk30;
}

s32 InputManager::getCount() {
    return this->count;
}

s32 InputManager::func_80042148(s32 i) {
    return this->unk18[i];
}

ControllerDevice* InputManager::getKeyboard() {
    return this->keyboard;
}

ControllerDevice* InputManager::getMouse() {
    return this->mouse;
}

ControllerDevice* InputManager::getEntry(s32 i) {
    return this->entries[i];
}

void InputManager::func_8004210C(s32 i, s32 val) {
    this->unk18[i] = val;
}

InputManager::InputManager() {
    init();
}

InputManager::~InputManager() {
}

void InputManager::init() {
    this->started = 0;
    this->count = 0;
    this->unk30 = 0;
    this->unk2C = 0;
    this->mouse = NULL;
    this->keyboard = NULL;
    memset(this->entries, 0, sizeof(this->entries));
    memset(this->suspended, 0, sizeof(this->suspended));
    memset(this->unk18, 0, sizeof(this->unk18));
    this->mouseSuspended = 0;
    this->keyboardSuspended = 0;
}

void InputManager::enableAllAnalogHooks() {
    s32 i = 0;
    while (1) {
        if (i >= this->count)
            break;
        this->entries[i]->hasAnalogHooks = 1;
        i++;
    }
}

void InputManager::disableAllAnalogHooks() {
    s32 i = 0;
    while (1) {
        if (i >= this->count)
            break;
        this->entries[i]->hasAnalogHooks = 0;
        i++;
    }
}

ControllerDevice* InputManager::findByPort(s32 port) {
    s32 i = 0;
    while (i < this->count) {
        ControllerDevice* d = this->entries[i];
        if (d->port == port) {
            return d;
        }
        i++;
    }
    return NULL;
}

ControllerDevice* InputManager::findOrDefault(s32 port) {
    if (this->keyboard && this->keyboard->port == port)
        return this->keyboard;
    if (this->mouse && this->mouse->port == port)
        return this->mouse;
    return this->findByPort(port);
}
