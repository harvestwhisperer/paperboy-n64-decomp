#include "common.h"
#include "types/audio.h"

MusicBank::~MusicBank() {
}

MusicBank::MusicBank() {
    this->songCount = 0;
}

u32 MusicBank::getSongCount() {
    return this->songCount;
}
