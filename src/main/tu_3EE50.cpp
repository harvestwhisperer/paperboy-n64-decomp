#include "common.h"
#include "types/audio.h"
#include "types/gol_stream.h"
#include "src/main/tu_3EE50.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_7FE0.h"

s32 D_80074130 = -1;

// Loads the song `<name>.bin` (name: up to 8 characters) in 0x1000-byte reads.
void Unk_80004028::func_8003E250(const char* name) {
    char path[16];
    Unk_80000AE0 file;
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
    func_8004B3BC(D_80074130);
    this->data = new u8[size];
    func_8004B390();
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
    this->vfunc6(1.0f);
    this->pan = 0x80;
}

void Unk_80004028::vfunc9(s32 tempo) {
    MusHandleSetTempo(this->handle, tempo & 0xFFFF);
}

void func_8003E42C(s32 heapId) {
    D_80074130 = heapId;
}

void Unk_80004028::vfunc8() {
}

inline Unk_80004028::Unk_80004028() {
    this->owner = NULL;
    this->next = NULL;
    this->size = 0;
    this->data = NULL;
    this->flags = 0;
    this->volume = 0x80;
    this->pan = 0x80;
    this->handle = 0;
}

inline Unk_80004028::~Unk_80004028() {
    this->func_8003E830();
}

// Stops the song and frees its data.
inline void Unk_80004028::func_8003E830() {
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

inline s32 Unk_80004028::vfunc1(s32 loop) {
    s32 flags;
    if (this->flags & 2) {
        return 0;
    }
    this->handle = MusStartSong(this->data);
    MusHandleSetVolume(this->handle, (s32)(this->volume * this->owner->vfunc6()->unk10));
    flags = this->flags;
    this->flags = flags | 2;
    if (loop) {
        this->flags = flags | 6;
    }
    return 1;
}

inline void Unk_80004028::vfunc2() {
    if (this->flags & 2) {
        MusHandleStop(this->handle, 0);
        this->flags &= ~0xE;
    }
}

// Pauses: fades the volume out by 0x20 a frame, then pauses the handle.
inline void Unk_80004028::vfunc3() {
    if ((this->flags & 0xA) == 2) {
        Unk_80003E38* player;
        s32 volume;
        this->flags |= 8;
        player = this->owner->vfunc6();
        volume = (s32)(this->volume * this->owner->vfunc6()->unk10) - 0x20;
        while (volume > 0) {
            player->func_8003D778();
            MusHandleSetVolume(this->handle, volume);
            volume -= 0x20;
        }
        player->func_8003D778();
        MusHandleSetVolume(this->handle, 0);
        do {
            player->func_8003D778();
        } while (MusHandlePause(this->handle) == 0);
    }
}

inline void Unk_80004028::vfunc4() {
    if ((this->flags & 0xA) == 0xA) {
        Unk_80003E38* player = this->owner->vfunc6();
        this->flags &= ~8;
        while (MusHandleUnPause(this->handle) == 0) {
            player->func_8003D778();
        }
        MusHandleSetVolume(this->handle, (s32)(this->volume * this->owner->vfunc6()->unk10));
    }
}

inline s32 Unk_80004028::vfunc5() {
    return this->flags & 2;
}

inline void Unk_80004028::vfunc6(f32 volume) {
    this->volume = (s32)(volume * 128.0f);
    if (this->volume < 0) {
        this->volume = 0;
    }
    if (this->volume > 0x100) {
        this->volume = 0x100;
    }
    if (this->vfunc5()) {
        MusHandleSetVolume(this->handle, (s32)(this->volume * this->owner->vfunc6()->unk10));
    }
}

inline void Unk_80004028::vfunc7(f32 pan) {
    this->pan = (s32)(pan * 128.0f) + 0x80;
    if (this->pan < 0) {
        this->pan = 0;
    }
    if (this->pan > 0x100) {
        this->pan = 0x100;
    }
    if (this->vfunc5()) {
        MusHandleSetPan(this->handle, this->pan);
    }
}
