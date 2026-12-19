#include "common.h"
#include "types/audio.h"
#include "types/gol_stream.h"
#include "src/main/game_music.h"
#include "src/main/gol_stream.h"

GameMusic* gGameMusic = NULL;

GameMusic* GameMusic::instance() {
    return gGameMusic;
}

GameMusic::GameMusic() {
    isOpen = 0;
    musicBank = 0;
    song = 0;
    gGameMusic = this;
}

GameMusic::~GameMusic() {
    gGameMusic = NULL;
}

void GameMusic::open(s32 channels) {
    this->isOpen = 1;
    this->init(channels);
    this->musicBank = this->createMusicBank();
    GolStream::setCurrentDir("GAMEDATA\\AUDIO\\AUDION64");
    this->musicBank->load("GAMEMSC");
    GolStream::setCurrentDir("GAMEDATA");
}

void GameMusic::close() {
    this->isOpen = 0;
    this->stopSong();
    this->destroyMusicBank(this->musicBank);
    this->musicBank = 0;
    this->shutdown();
}

MusSong* GameMusic::playSong(s32 track) {
    this->stopSong();
    GolStream::setCurrentDir("GAMEDATA\\AUDIO\\AUDION64");
    return this->song = this->musicBank->createSong(track);
}

void GameMusic::stopSong() {
    if (this->song != NULL) {
        this->song->stop();
        this->musicBank->destroySong(this->song);
        this->song = NULL;
    }
}
