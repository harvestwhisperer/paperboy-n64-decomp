#include "common.h"
#include "types/audio.h"
#include "types/gol_stream.h"
#include "src/main/game_music.h"
#include "src/main/gol_stream.h"

GameMusic* gGameMusic = NULL;

void GameMusic::stopSong() {
    if (this->unk80 != NULL) {
        this->unk80->stop();
        this->unk7C->destroySong(this->unk80);
        this->unk80 = NULL;
    }
}

MusSong* GameMusic::playSong(s32 track) {
    this->stopSong();
    GolStream::setCurrentDir("GAMEDATA\\AUDIO\\AUDION64");
    return this->unk80 = this->unk7C->createSong(track);
}

void GameMusic::close() {
    this->unk78 = 0;
    this->stopSong();
    this->destroyMusicBank(this->unk7C);
    this->unk7C = 0;
    this->shutdown();
}

void GameMusic::open(s32 channels) {
    this->unk78 = 1;
    this->init(channels);
    this->unk7C = this->createMusicBank();
    GolStream::setCurrentDir("GAMEDATA\\AUDIO\\AUDION64");
    this->unk7C->load("GAMEMSC");
    GolStream::setCurrentDir("GAMEDATA");
}

GameMusic::~GameMusic() {
    gGameMusic = NULL;
}

GameMusic::GameMusic() {
    unk78 = 0;
    unk7C = 0;
    unk80 = 0;
    gGameMusic = this;
}

GameMusic* GameMusic::instance() {
    return gGameMusic;
}
