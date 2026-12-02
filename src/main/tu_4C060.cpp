#include "common.h"
#include "types/unk_8004b74c.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_4C060.h"

// Starts the sound front end: the sound effect banks ("General", the level's from D_80076B54 /
// D_80076C34, or "ui" outside a level) and the music player. Asm: needs tu_4D370's
// Unk_8004D350 and seg2's D_801258D0 declared.
INCLUDE_ASM("src/main/tu_4C060", func_8004B460);

#if defined(VERSION_US)
INCLUDE_RODATA("src/main/tu_4C060", D_8000542C);

#endif
INCLUDE_ASM("src/main/tu_4C060", func_8004B594);

s32 Unk_8004B74C::func_8004B5B4() {
    return this->unk4;
}

INCLUDE_ASM("src/main/tu_4C060", func_8004B5C0);

INCLUDE_ASM("src/main/tu_4C060", func_8004B5FC);

INCLUDE_ASM("src/main/tu_4C060", func_8004B63C);

// Stops and deletes the music player and the sound banks.
INCLUDE_ASM("src/main/tu_4C060", func_8004B69C);

INCLUDE_ASM("src/main/tu_4C060", func_8004B700);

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
