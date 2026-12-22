#include "common.h"
#include "types/audio.h"

MusSoundSource* MusSoundSource::getNext() {
    return this->next;
}

void MusSoundSource::setNext(MusSoundSource* next) {
    this->next = next;
}

void MusSoundSource::setBank(MusSoundBank* bank) {
    this->bank = bank;
    this->voice.bank = bank;
}

s32 MusSoundSource::isInUse() {
    return this->voice.flags & MUSVOICE_IN_USE;
}

void MusSoundSource::setPriority(s32 priority) {
    this->voice.setPriority(priority);
}

void MusSoundSource::poll() {
    this->voice.poll();
}

void MusSoundSource::pause() {
    this->voice.pause();
}

void MusSoundSource::resume() {
    this->voice.resume();
}

MusSoundSource::MusSoundSource() {
    this->bank = NULL;
    this->next = NULL;
}

MusSoundSource::~MusSoundSource() {
    this->releaseVoice();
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

void MusSoundSource::releaseVoice() {
    this->voice.release();
}

void MusSoundSource::start(s32 loop) {
    this->voice.setVolume(0.0f);
    this->voice.start(loop);
}

void MusSoundSource::stop() {
    this->voice.stop();
}

s32 MusSoundSource::isPlaying() {
    return this->voice.isPlaying();
}

// Recomputes the source for the listeners and passes the result to the voice.
void MusSoundSource::update(SoundListener* listeners) {
    this->SoundSource::update(listeners);
    this->voice.setVolume(this->outVolume);
    this->voice.setPan(this->outPan);
    this->voice.setPitch(this->outPitch);
}

MusSoundBank* MusSoundSource::getBank() {
    return this->bank;
}
