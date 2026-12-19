#include "common.h"
#include "types/audio.h"

u32 MusicBank::getSongCount() {
    return this->songCount;
}

MusicBank::MusicBank() {
    this->songCount = 0;
}

MusicBank::~MusicBank() {
}
