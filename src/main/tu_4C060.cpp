#include "common.h"
#include "types/game.h"
#include "types/sfx.h"
#include "types/unk_8004b74c.h"
#include "types/unk_800b1b40.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_4C060.h"
#include "src/main/tu_4C370.h"
#include "src/main/tu_9E10.h"
#include "src/main/tu_DD50.h"
#include "src/seg2/tu_885D0.h"

// Starts the sound front end: the sound player with the sets "General", the level's two (or
// "ui" outside a level) and "game", then the music player.
void Unk_8004B74C::func_8004B460() {
    char name[8];
    GameSubContext* game;

    this->active = 1;
    game = D_8006AB10;
    this->sounds = new Unk_8004D350();
    this->sounds->func_8004D24C();
    func_8000D270(name, "General");
    this->sounds->func_8004D22C(name);
    if (D_801258D0->vfunc8() == 0) {
        func_8000D270(name, "ui");
        this->sounds->func_8004D22C(name);
    } else {
        s32 offset = game->unkE4 * sizeof(D_80076B54[0]);
        if (*((char*)D_80076B54 + offset) != '\0') {
            this->sounds->func_8004D22C((char*)D_80076B54 + offset);
        }
        if (*((char*)D_80076C34 + offset) != '\0') {
            this->sounds->func_8004D22C((char*)D_80076C34 + offset);
        }
    }
    func_8000D270(name, "game");
    this->sounds->func_8004CED4(name);
    this->music = new Unk_8004BA10();
    this->music->func_8004B9D8();
}

void Unk_8004B74C::func_8004B594() {
    this->sounds->func_8004CE60();
}

s32 Unk_8004B74C::func_8004B5B4() {
    return this->unk4;
}

// Resumes the sound effects.
void Unk_8004B74C::func_8004B5C0() {
    if (this->unk4 != 0) {
        this->sounds->func_8004CC2C();
        this->unk4 = 0;
    }
}

// Pauses the sound effects.
void Unk_8004B74C::func_8004B5FC() {
    if (this->unk4 == 0) {
        this->sounds->func_8004CC90();
        this->unk4 = 1;
    }
}

#ifdef NON_MATCHING
// Per frame: the audio manager, the sound player, the music tempo.
void Unk_8004B74C::func_8004B63C(s32 arg) {  // differs: this/arg in s0/s1 swapped
    D_8006AB20->vfunc13();
    this->sounds->func_8004CF78(arg);
    this->music->func_8004B770();
}
#else
INCLUDE_ASM("src/main/tu_4C060", func_8004B63C);
#endif

// Stops and deletes the music player and the sound player.
void Unk_8004B74C::func_8004B69C() {
    this->active = 0;
    this->music->func_8004B9CC();
    if (this->music != NULL) {
        delete this->music;
    }
    this->music = NULL;
    this->sounds->func_8004C770();
    if (this->sounds != NULL) {
        delete this->sounds;
    }
    this->sounds = NULL;
}

void Unk_8004B74C::func_8004B700() {
    this->sounds->func_8004D1C0();
}

Unk_8004B74C::~Unk_8004B74C() {
    D_80076B50 = NULL;
}

Unk_8004B74C::Unk_8004B74C() {
    this->active = 0;
    this->unk4 = 0;
    this->sounds = NULL;
    this->music = NULL;
    this->unk10 = 0;
    D_80076B50 = this;
}

// The linker filled the rest of the word after the TU's last literal ("game").
RODATA_JUNK("0x00, 0x00, 0x00");
