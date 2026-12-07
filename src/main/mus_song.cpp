#include "common.h"
#include "types/audio.h"
#include "types/gol_stream.h"
#include "src/main/mus_song.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

s32 gSongHeapId = -1;

// Loads the song `<name>.bin` (name: up to 8 characters) in 0x1000-byte reads.
void MusSong::load(const char* name) {
    char path[16];
    GolFile file;
    s32 nread;
    u32 size;
    u32 offset;
    u32 chunk;

    strncpy(path, name, 8);
    path[8] = '\0';
    strcat(path, ".bin");
    if (file.open(path, 2, 0x1000)) {
        __assert("", 0, 0, 0);
    }
    size = file.fileSize;
    this->size = size;
    size += size & 1;
    Heap_PushId(gSongHeapId);
    this->data = new u8[size];
    Heap_PopId();
    if (this->data == NULL) {
        __assert("", 0, 0, 0);
    }
    for (offset = 0; offset < this->size; offset += nread) {
        chunk = 0x1000;
        if (this->size < offset + chunk) {
            chunk = this->size - offset;
        }
        if (file.readAt(offset, this->data + offset, chunk, &nread) || (u32)nread < chunk) {
            __assert("", 0, 0, 0);
        }
    }
    file.close();
    this->flags = 1;
    this->setVolume(1.0f);
    this->pan = 0x80;
}

void MusSong::setTempo(u16 tempo) {
    MusHandleSetTempo(this->handle, tempo);
}

void MusSong_SetHeapId(s32 heapId) {
    gSongHeapId = heapId;
}

void MusSong::vfunc8() {
}

inline MusSong::MusSong() {
    this->owner = NULL;
    this->next = NULL;
    this->size = 0;
    this->data = NULL;
    this->flags = 0;
    this->volume = 0x80;
    this->pan = 0x80;
    this->handle = 0;
}

inline MusSong::~MusSong() {
    this->unload();
}

// Stops the song and frees its data.
inline void MusSong::unload() {
    if (this->handle != 0) {
        while (MusHandleAsk(this->handle) != 0) {
            MusHandleStop(this->handle, 0);
        }
    }
    this->handle = 0;
    if (this->data != NULL) {
        delete[] this->data;
        this->data = NULL;
    }
    this->size = 0;
    this->flags = 0;
}

inline s32 MusSong::play(s32 loop) {
    s32 flags;
    if (this->flags & 2) {
        return 0;
    }
    this->handle = MusStartSong(this->data);
    MusHandleSetVolume(this->handle, (s32)(this->volume * this->owner->getDriver()->unk10));
    flags = this->flags;
    this->flags = flags | 2;
    if (loop) {
        this->flags = flags | 6;
    }
    return 1;
}

inline void MusSong::stop() {
    if (this->flags & 2) {
        MusHandleStop(this->handle, 0);
        this->flags &= ~0xE;
    }
}

// Pauses: fades the volume out by 0x20 a frame, then pauses the handle.
inline void MusSong::pause() {
    if ((this->flags & 0xA) == 2) {
        MusAudioDriver* player;
        s32 volume;
        this->flags |= 8;
        player = this->owner->getDriver();
        volume = (s32)(this->volume * this->owner->getDriver()->unk10) - 0x20;
        while (volume > 0) {
            player->syncAudioThread();
            MusHandleSetVolume(this->handle, volume);
            volume -= 0x20;
        }
        player->syncAudioThread();
        MusHandleSetVolume(this->handle, 0);
        do {
            player->syncAudioThread();
        } while (MusHandlePause(this->handle) == 0);
    }
}

inline void MusSong::resume() {
    if ((this->flags & 0xA) == 0xA) {
        MusAudioDriver* player = this->owner->getDriver();
        this->flags &= ~8;
        while (MusHandleUnPause(this->handle) == 0) {
            player->syncAudioThread();
        }
        MusHandleSetVolume(this->handle, (s32)(this->volume * this->owner->getDriver()->unk10));
    }
}

inline s32 MusSong::isPlaying() {
    return this->flags & 2;
}

inline void MusSong::setVolume(f32 volume) {
    this->volume = (s32)(volume * 128.0f);
    if (this->volume < 0) {
        this->volume = 0;
    }
    if (this->volume > 0x100) {
        this->volume = 0x100;
    }
    if (this->isPlaying()) {
        MusHandleSetVolume(this->handle, (s32)(this->volume * this->owner->getDriver()->unk10));
    }
}

inline void MusSong::setPan(f32 pan) {
    this->pan = (s32)(pan * 128.0f) + 0x80;
    if (this->pan < 0) {
        this->pan = 0;
    }
    if (this->pan > 0x100) {
        this->pan = 0x100;
    }
    if (this->isPlaying()) {
        MusHandleSetPan(this->handle, this->pan);
    }
}
