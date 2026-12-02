#include "common.h"
#include "types/unk_8004b74c.h"
#include "types/game.h"
#include "types/gol_stream.h"
#include "types/unk_80004028.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_4C370.h"
#include "src/main/tu_9E10.h"
#include "src/seg2/tu_967F0.h"

// "GAMEDATA" comes before func_8004B898's float literal in the ROM; as a literal of
// func_8004B928 it would follow it.
INCLUDE_RODATA("src/main/tu_4C370", D_80005440);

// Applies a pending change: the more of the flags 0x01..0x08 are set, the faster the music
// (tempo 10 + 2n percent of 0x500).
void Unk_8004BA10::func_8004B770() {
    if (this->active != 0) {
        u8 flags = this->flags;
        if (flags & 0x20) {
            this->flags = flags & ~0x20;
            if (this->music != NULL) {
                u32 bits = flags & 0xF;
                s32 n = 0;
                while (bits != 0) {
                    n += bits & 1;
                    bits >>= 1;
                }
                u32 tempo = (u32)((n * 2 + 10) * 0x500) / 100;
                if (tempo != 0 && this->music->vfunc5()) {
                    this->music->vfunc9(tempo);
                }
            }
        }
    }
}

// Clears a volume flag (flag 0x10 never), marking the volume to update. Called as free
// functions on D_80076D20 (tu_8EB0).
void func_8004B848(Unk_8004BA10* self, s32 flag) {
    if (!(flag & 0x10) && (self->flags & flag)) {
        self->flags = (self->flags | 0x20) & ~flag;
    }
}

// Sets a volume flag, marking the volume to update.
void func_8004B878(Unk_8004BA10* self, s32 flag) {
    if (!(self->flags & flag)) {
        self->flags = self->flags | 0x20 | flag;
    }
}

// Sets the music volume (0..150).
void Unk_8004BA10::func_8004B898(u8 volume) {
    if (this->music != NULL) {
        this->music->vfunc6(volume / 150.0f);
    }
}

// Stops the music.
void Unk_8004BA10::func_8004B8E4() {
    if (this->music != NULL) {
        this->music->vfunc2();
        this->music = NULL;
    }
}

// Starts a track at the settings' music volume, then returns to GAMEDATA.
void Unk_8004BA10::func_8004B928(s32 track, s32 loop) {
    this->flags = 0x20;
    this->track = track;
    this->music = D_8006AB20->func_80009270(track);
    this->music->vfunc1(loop);
    this->func_8004B898(D_801274A0->musicVolume);
    GolStream::setCurrentDir(D_80005440);
}

void Unk_8004BA10::func_8004B9CC() {
    this->active = 0;
    this->music = NULL;
}

void Unk_8004BA10::func_8004B9D8() {
    this->active = 1;
}

Unk_8004BA10::~Unk_8004BA10() {
    D_80076D20 = NULL;
}

Unk_8004BA10::Unk_8004BA10() {
    this->active = 0;
    this->music = NULL;
    this->flags = 0;
    D_80076D20 = this;
}
