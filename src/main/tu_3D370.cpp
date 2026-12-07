#pragma implementation "audio_driver.h"
#include "common.h"
#include "types/audio_driver.h"

void AudioDriver::deactivateListener(SoundListener* l) {
    SoundListener* prev;
    SoundListener* cur;
    if (this->unk8 == NULL) {
        return;
    }
    if (this->unk8 == l) {
        this->unk8 = l->activeNext;
        l->activeNext = NULL;
        return;
    }
    prev = this->unk8;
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

void AudioDriver::activateListener(SoundListener* l) {
    SoundListener* cur;
    for (cur = this->unk8; cur != NULL; cur = cur->activeNext) {
        if (cur == l) {
            return;
        }
    }
    l->activeNext = this->unk8;
    this->unk8 = l;
}

SoundListener* AudioDriver::removeListener(SoundListener* l) {
    SoundListener* prev;
    SoundListener* cur;
    if (this->unk4 == NULL) {
        return NULL;
    }
    if (this->unk4 == l) {
        this->unk4 = l->next;
        l->next = NULL;
        return l;
    }
    prev = this->unk4;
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

void AudioDriver::addListener(SoundListener* l) {
    SoundListener* cur;
    for (cur = this->unk4; cur != NULL; cur = cur->next) {
        if (cur == l) {
            return;
        }
    }
    l->next = this->unk4;
    this->unk4 = l;
}

inline Song::~Song() {
}

inline AudioDriver::AudioDriver() {
    this->unk0 = 0;
    this->unk8 = NULL;
    this->unk4 = NULL;
    this->unkC = 1.0f;
    this->unk10 = 1.0f;
}

inline AudioDriver::~AudioDriver() {
    this->shutdown();
}

inline void AudioDriver::shutdown() {
    this->unk0 = 0;
    this->unk8 = NULL;
    this->unkC = 1.0f;
    this->unk10 = 1.0f;
}
