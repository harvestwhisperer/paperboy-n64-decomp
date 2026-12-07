#include "common.h"
#include "types/audio.h"

s32 NullSoundVoice::getBank() {
    return 0;
}

void NullSoundVoice::setPriority() {
}

void NullSoundVoice::setPitch() {
}

void NullSoundVoice::setPan() {
}

void NullSoundVoice::setVolume() {
}

s32 NullSoundVoice::isPlaying() {
    return 0;
}

void NullSoundVoice::stop() {
}

void NullSoundVoice::start() {
}
