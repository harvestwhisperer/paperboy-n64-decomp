#include "common.h"
#include "types/audio.h"

INCLUDE_RODATA("src/main/mus_sound_source", _vt.14MusSoundSource);

MusSoundBank* MusSoundSource::getBank() {
    return this->bank;
}

// Recomputes the source for the listeners and passes the result to the voice.
void MusSoundSource::update(SoundListener* listeners) {
    this->SoundSource::update(listeners);
    this->voice.setVolume(this->outVolume);
    this->voice.setPan(this->outPan);
    this->voice.setPitch(this->outPitch);
}

s32 MusSoundSource::isPlaying() {
    return this->voice.isPlaying();
}

void MusSoundSource::stop() {
    this->voice.stop();
}

void MusSoundSource::start(s32 loop) {
    this->voice.setVolume(0.0f);
    this->voice.start(loop);
}

void MusSoundSource::releaseVoice() {
    this->voice.release();
}

// Resets the source and takes the voice for an effect.
void MusSoundSource::init(s32 effect) {
    this->outPan = 0.0f;
    this->pos.x = 0.0f;
    this->pos.y = 0.0f;
    this->pos.z = 0.0f;
    this->vel.x = 0.0f;
    this->vel.y = 0.0f;
    this->vel.z = 0.0f;
    this->volume = 1.0f;
    this->pitch = 1.0f;
    this->outVolume = 1.0f;
    this->outPitch = 1.0f;
    this->minDist2 = 8.0f;
    this->maxDist2 = 1024.0f;
    this->voice.init(effect);
}

MusSoundSource::~MusSoundSource() {
    this->releaseVoice();
}

MusSoundSource::MusSoundSource() {
    this->bank = NULL;
    this->next = NULL;
}

void MusSoundSource::resume() {
    this->voice.resume();
}

void MusSoundSource::pause() {
    this->voice.pause();
}

void MusSoundSource::poll() {
    this->voice.poll();
}

void MusSoundSource::setPriority(s32 priority) {
    this->voice.setPriority(priority);
}

s32 MusSoundSource::isInUse() {
    return this->voice.flags & 1;
}

void MusSoundSource::setBank(MusSoundBank* bank) {
    this->bank = bank;
    this->voice.bank = bank;
}

void MusSoundSource::setNext(MusSoundSource* next) {
    this->next = next;
}

MusSoundSource* MusSoundSource::getNext() {
    return this->next;
}
