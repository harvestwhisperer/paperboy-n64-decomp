#include "common.h"
#include "types/audio.h"
#include "src/main/mus_sound_voice.h"

INCLUDE_RODATA("src/main/mus_sound_voice", _vt.13MusSoundVoice);

MusSoundBank* MusSoundVoice::getBank() {
    return this->bank;
}

// Restarts a looping sound (after a pause).
void MusSoundVoice::resume() {
    if (this->flags & 4) {
        this->start(1);
    }
}

// Pauses: stops a one-shot sound; stops a looping one and marks it paused.
void MusSoundVoice::pause() {
    if (!(this->flags & 4)) {
        this->stop();
    } else {
        MusHandleStop(this->handle, 0);
        this->flags |= 8;
    }
}

// Clears the playing flags once libmus has finished the effect.
void MusSoundVoice::poll() {
    if ((this->flags & 2) && MusHandleAsk(this->handle) <= 0) {
        MusHandleStop(this->handle, 0);
        this->flags &= ~6;
    }
}

void MusSoundVoice::setPriority(s32 priority) {
    this->priority = priority;
}

void MusSoundVoice::setPitch(f32 pitch) {
    u32 i = (s32)(pitch * 1024.0f);
    if (i >= 0x800) {
        i = 0x7FF;
    }
    this->freqOffset = gSemitoneTable[i];
    if (this->flags & 2) {
        MusHandleSetFreqOffset(this->handle, this->freqOffset);
    }
}

void MusSoundVoice::setPan(f32 pan) {
    if (this->bank->owner->unk0 & 4) {
        pan = 0.0f;
    }
    this->pan = (s32)(pan * 128.0f) + 0x80;
    if (this->pan < 0) {
        this->pan = 0;
    }
    if (this->pan > 0x100) {
        this->pan = 0x100;
    }
    MusHandleSetPan(this->handle, this->pan);
}

void MusSoundVoice::setVolume(f32 volume) {
    this->volume = (s32)(volume * 128.0f);
    if (this->volume < 0) {
        this->volume = 0;
    }
    if (this->volume > 0x100) {
        this->volume = 0x100;
    }
    if (this->flags & 2) {
        MusHandleSetVolume(this->handle, (s32)(this->volume * this->bank->getDriver()->unkC));
    }
}

s32 MusSoundVoice::isPlaying() {
    return this->flags & 2;
}

void MusSoundVoice::stop() {
    if (this->flags & 2) {
        MusHandleStop(this->handle, 0);
        this->flags &= ~6;
    }
}

#ifdef NON_MATCHING
void MusSoundVoice::start(s32 loop) {  // differs: the stack argument is stored before the effect number is loaded into $a0
    s32 flags;
    if ((this->flags & 0xA) != 2) {
        MusFxBankSetSingle(this->bank->fxBank);
        MusPtrBankSetSingle(this->bank->ptrBank);
        s32 effect = this->effect;
        this->handle = MusStartEffect2(effect, this->volume, this->pan, 0, this->priority);
        MusHandleSetFreqOffset(this->handle, this->freqOffset);
        MusHandleSetVolume(this->handle, (s32)(this->volume * this->bank->getDriver()->unkC));
        MusHandleSetPan(this->handle, this->pan);
        flags = this->flags & ~8;
        this->flags = flags | 2;
        if (loop) {
            this->flags = flags | 6;
        }
    }
}
#else
INCLUDE_ASM("src/main/mus_sound_voice", start__13MusSoundVoicel);
#endif

// Releases the voice: stops it and clears every flag.
void MusSoundVoice::release() {
    if (this->flags & 1) {
        this->stop();
        this->flags = 0;
    }
}

void MusSoundVoice::init(s32 effect) {
    this->flags = 1;
    this->volume = 0x80;
    this->pan = 0x80;
    this->effect = effect;
    this->freqOffset = 0.0f;
    this->priority = -1;
}

MusSoundVoice::~MusSoundVoice() {
    this->release();
}

MusSoundVoice::MusSoundVoice() {
    this->volume = 0x80;
    this->pan = 0x80;
    this->bank = NULL;
    this->next = NULL;
    this->flags = 0;
    this->freqOffset = 0.0f;
    this->priority = -1;
    this->effect = 0;
    this->handle = 0;
}

MusSoundBank* MusSoundVoice::getOwner() {
    return this->bank;
}

s32 MusSoundVoice::isInUse() {
    return this->flags & 1;
}

void MusSoundVoice::setOwner(MusSoundBank* bank) {
    this->bank = bank;
}

void MusSoundVoice::setNext(MusSoundVoice* next) {
    this->next = next;
}

MusSoundVoice* MusSoundVoice::getNext() {
    return this->next;
}
