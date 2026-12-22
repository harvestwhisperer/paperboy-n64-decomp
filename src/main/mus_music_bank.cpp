#include "common.h"
#include "types/audio.h"
#include "types/gol_stream.h"
#include "src/main/mus_audio_driver.h"
#include "src/main/mus_music_bank.h"
#include "src/main/mus_song.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

s32 gMusicBankHeapId = -1;

MusMusicBank* MusMusicBank::getNext() {
    return this->next;
}

void MusMusicBank::setNext(MusMusicBank* arg) {
    this->next = arg;
}

void MusMusicBank::setOwner(MusAudioDriver* arg) {
    this->owner = arg;
}

MusAudioDriver* MusMusicBank::getOwner() {
    return this->owner;
}

MusMusicBank::MusMusicBank() {
    this->owner = NULL;
    this->next = NULL;
    this->songNames = 0;
    this->songs = 0;
}

MusMusicBank::~MusMusicBank() {
    this->unload();
}

void MusMusicBank::load(const char* arg1) {
    GolFile sp10;
    char sp40[64];

    if (this->isLoaded()) {
        this->unload();
    }
    strcpy(sp40, arg1);
    strcat(sp40, ".mbk");
    if (sp10.open(sp40, OPEN_READ | OPEN_SEQUENTIAL, 0x1000)) {
        __assert("", 0, 0, 0);
    }
    this->readSongNames(&sp10);
    sp10.close();
}

void MusMusicBank::unload() {
    MusSong* p = this->songs;
    while (p != NULL) {
        MusSong* next = p->next;
        delete p;
        p = next;
    }
    this->songs = NULL;
    if (this->songNames != NULL) {
        delete[] this->songNames;
        this->songNames = NULL;
    }
    this->songCount = 0;
}

MusSong* MusMusicBank::createSong(s32 arg) {
    MusSong* node;
    Heap_PushId(gMusicBankHeapId);
    node = new MusSong();
    Heap_PopId();
    if (node == NULL) {
        __assert("", 0, 0, 0);
    }
    node->owner = this;
    node->next = this->songs;
    this->songs = node;
    node->load((const char*)(this->songNames + arg * 8));
    return node;
}

void MusMusicBank::destroySong(MusSong* arg) {
    MusSong* prev;
    MusSong* cur;
    if (arg != NULL) {
        prev = NULL;
        cur = this->songs;
        while (TRUE) {
            if (cur == NULL) {
                break;
            }
            if (cur == arg) {
                if (prev == NULL) {
                    this->songs = cur->next;
                } else {
                    prev->next = cur->next;
                }
                cur->unload();
                delete cur;
                return;
            }
            prev = cur;
            cur = cur->next;
        }
    }
}

s32 MusMusicBank::isLoaded() {
    return this->songNames != NULL;
}

void MusMusicBank::pauseSongs() {
    MusSong* node = this->songs;
    if (node != NULL) {
        do {
            node->pause();
            node = node->next;
        } while (node != NULL);
    }
}

void MusMusicBank::resumeSongs() {
    MusSong* node = this->songs;
    if (node != NULL) {
        do {
            node->resume();
            node = node->next;
        } while (node != NULL);
    }
}

void MusMusicBank_SetHeapId(s32 arg0) {
    gMusicBankHeapId = arg0;
}

MusAudioDriver* MusMusicBank::getDriver() {
    return this->owner;
}

void MusMusicBank::readSongNames(RomFile* arg1) {
    u8 sp10[16];
    u32 i;

    if (arg1->read(sp10, 16) != 0) {
        __assert("", 0, 0, 0);
    }
    this->songCount = atoi((char*)sp10);
    if (this->songCount == 0) {
        __assert("", 0, 0, 0);
    }

    Heap_PushId(gMusicBankHeapId);
    this->songNames = new u8[this->songCount * 8];
    Heap_PopId();
    if (this->songNames == NULL) {
        __assert("", 0, 0, 0);
    }
    i = 0;
    while (i < this->songCount) {
        if (arg1->read(sp10, 16) != 0) {
            __assert("", 0, 0, 0);
        }
        strncpy((char*)this->songNames + i * 8, (char*)sp10, 8);
        i += 1;
    }
}
