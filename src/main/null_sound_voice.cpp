#include "common.h"
#include "types/audio.h"

void NullSoundVoice::start() {
}

void NullSoundVoice::stop() {
}

s32 NullSoundVoice::isPlaying() {
    return 0;
}

void NullSoundVoice::setVolume() {
}

void NullSoundVoice::setPan() {
}

void NullSoundVoice::setPitch() {
}

void NullSoundVoice::setPriority() {
}

s32 NullSoundVoice::getBank() {
    return 0;
}
