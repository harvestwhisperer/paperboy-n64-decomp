#include "common.h"
#include "types/audio.h"
#include "types/gol_stream.h"
#include "src/main/mus_audio_driver.h"
#include "src/main/mus_music_bank.h"
#include "src/main/mus_song.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

inline MusMusicBank* MusMusicBank::getNext() {
    return this->next;
}

inline void MusMusicBank::setNext(MusMusicBank* arg) {
    this->next = arg;
}

inline void MusMusicBank::setOwner(MusAudioDriver* arg) {
    this->owner = arg;
}

inline MusAudioDriver* MusMusicBank::getOwner() {
    return this->owner;
}

inline MusMusicBank::MusMusicBank() {
    this->owner = NULL;
    this->next = NULL;
    this->unk10 = 0;
    this->unk14 = 0;
}

inline MusMusicBank::~MusMusicBank() {
    this->unload();
}

inline void MusMusicBank::load(const char* arg1) {
    GolFile sp10;
    char sp40[0x40];

    if (this->isLoaded()) {
        this->unload();
    }
    strcpy(sp40, arg1);
    strcat(sp40, ".mbk");
    if (sp10.open(sp40, 0xA, 0x1000)) {
        __assert("", 0, 0, 0);
    }
    this->readSongNames(&sp10);
    sp10.close();
}

inline void MusMusicBank::unload() {
    MusSong* p = this->unk14;
    while (p != NULL) {
        MusSong* next = p->next;
        delete p;
        p = next;
    }
    this->unk14 = NULL;
    if (this->unk10 != NULL) {
        delete[] this->unk10;
        this->unk10 = NULL;
    }
    this->unk0 = 0;
}

inline MusSong* MusMusicBank::createSong(s32 arg) {
    MusSong* node;
    Heap_PushId(gMusicBankHeapId);
    node = new MusSong();
    Heap_PopId();
    if (node == NULL) {
        __assert("", 0, 0, 0);
    }
    node->owner = this;
    node->next = this->unk14;
    this->unk14 = node;
    node->load((const char*)(this->unk10 + arg * 8));
    return node;
}

inline void MusMusicBank::destroySong(MusSong* arg) {
    MusSong* prev;
    MusSong* cur;
    if (arg != NULL) {
        prev = NULL;
        cur = this->unk14;
        while (TRUE) {
            if (cur == NULL) {
                break;
            }
            if (cur == arg) {
                if (prev == NULL) {
                    this->unk14 = cur->next;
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

inline s32 MusMusicBank::isLoaded() {
    return this->unk10 != NULL;
}

inline void MusMusicBank::pauseSongs() {
    MusSong* node = this->unk14;
    if (node != NULL) {
        do {
            node->pause();
            node = node->next;
        } while (node != NULL);
    }
}

inline void MusMusicBank::resumeSongs() {
    MusSong* node = this->unk14;
    if (node != NULL) {
        do {
            node->resume();
            node = node->next;
        } while (node != NULL);
    }
}

void MusMusicBank::readSongNames(RomFile* arg1) {
    u8 sp10[0x10];
    u32 i;

    if (arg1->read(sp10, 0x10) != 0) {
        __assert("", 0, 0, 0);
    }
    this->unk0 = atoi((char*)sp10);
    if (this->unk0 == 0) {
        __assert("", 0, 0, 0);
    }

    Heap_PushId(gMusicBankHeapId);
    this->unk10 = new u8[this->unk0 * 8];
    Heap_PopId();
    if (this->unk10 == NULL) {
        __assert("", 0, 0, 0);
    }
    i = 0;
    while (i < this->unk0) {
        if (arg1->read(sp10, 0x10) != 0) {
            __assert("", 0, 0, 0);
        }
        strncpy((char*)this->unk10 + i * 8, (char*)sp10, 8);
        i += 1;
    }
}

MusAudioDriver* MusMusicBank::getDriver() {
    return this->owner;
}

void MusMusicBank_SetHeapId(s32 arg0) {
    gMusicBankHeapId = arg0;
}
