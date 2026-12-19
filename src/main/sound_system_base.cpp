#include "common.h"
#include "types/audio_driver.h"

Song::~Song() {
}

AudioDriver::AudioDriver() {
    this->flags = 0;
    this->activeListeners = NULL;
    this->listeners = NULL;
    this->soundVolume = 1.0f;
    this->musicVolume = 1.0f;
}

AudioDriver::~AudioDriver() {
    this->shutdown();
}

void AudioDriver::shutdown() {
    this->flags = 0;
    this->activeListeners = NULL;
    this->soundVolume = 1.0f;
    this->musicVolume = 1.0f;
}

void AudioDriver::addListener(SoundListener* l) {
    SoundListener* cur;
    for (cur = this->listeners; cur != NULL; cur = cur->next) {
        if (cur == l) {
            return;
        }
    }
    l->next = this->listeners;
    this->listeners = l;
}

SoundListener* AudioDriver::removeListener(SoundListener* l) {
    SoundListener* prev;
    SoundListener* cur;
    if (this->listeners == NULL) {
        return NULL;
    }
    if (this->listeners == l) {
        this->listeners = l->next;
        l->next = NULL;
        return l;
    }
    prev = this->listeners;
    cur = prev->next;
    while (1) {
        if (cur == NULL) {
            break;
        }
        if (cur == l) {
            prev->next = cur->next;
            cur->next = NULL;
            return cur;
        }
        prev = cur;
        cur = cur->next;
    }
    return NULL;
}

void AudioDriver::activateListener(SoundListener* l) {
    SoundListener* cur;
    for (cur = this->activeListeners; cur != NULL; cur = cur->activeNext) {
        if (cur == l) {
            return;
        }
    }
    l->activeNext = this->activeListeners;
    this->activeListeners = l;
}

void AudioDriver::deactivateListener(SoundListener* l) {
    SoundListener* prev;
    SoundListener* cur;
    if (this->activeListeners == NULL) {
        return;
    }
    if (this->activeListeners == l) {
        this->activeListeners = l->activeNext;
        l->activeNext = NULL;
        return;
    }
    prev = this->activeListeners;
    cur = prev->activeNext;
    while (1) {
        if (cur == NULL) {
            break;
        }
        if (cur == l) {
            prev->activeNext = cur->activeNext;
            cur->activeNext = NULL;
            return;
        }
        prev = cur;
        cur = cur->activeNext;
    }
}
