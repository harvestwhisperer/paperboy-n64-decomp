#include "common.h"
#include "types/audio.h"
#include "types/gol_stream.h"
#include "src/main/tu_9E10.h"
#include "src/main/tu_43DD0.h"

Unk_80000830* D_8006AB20 = NULL;

void Unk_80000830::func_80009210() {
    if (this->unk80 != NULL) {
        this->unk80->vfunc2();
        this->unk7C->vfunc5(this->unk80);
        this->unk80 = NULL;
    }
}

Unk_80004028* Unk_80000830::func_80009270(s32 track) {
    this->func_80009210();
    GolStream::setCurrentDir("GAMEDATA\\AUDIO\\AUDION64");
    return this->unk80 = this->unk7C->vfunc4(track);
}

void Unk_80000830::func_800092F8() {
    this->unk78 = 0;
    this->func_80009210();
    this->vfunc6(this->unk7C);
    this->unk7C = 0;
    this->vfunc2();
}

void Unk_80000830::func_80009350(s32 channels) {
    this->unk78 = 1;
    this->vfunc1(channels);
    this->unk7C = this->vfunc5();
    GolStream::setCurrentDir("GAMEDATA\\AUDIO\\AUDION64");
    this->unk7C->vfunc1("GAMEMSC");
    GolStream::setCurrentDir("GAMEDATA");
}

Unk_80000830::~Unk_80000830() {
    D_8006AB20 = NULL;
}

Unk_80000830::Unk_80000830() {
    unk78 = 0;
    unk7C = 0;
    unk80 = 0;
    D_8006AB20 = this;
}

Unk_80000830* Unk_80000830::func_800094A0() {
    return D_8006AB20;
}
