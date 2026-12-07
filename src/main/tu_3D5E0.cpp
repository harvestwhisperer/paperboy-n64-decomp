#include "common.h"
#include "types/audio.h"

MusicBank::~MusicBank() {
}

MusicBank::MusicBank() {
    this->unk0 = 0;
}

u32 MusicBank::getSongCount() {
    return this->unk0;
}
