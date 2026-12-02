#include "common.h"
#include "types/unk_8004b74c.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_4C370.h"

INCLUDE_RODATA("src/main/tu_4C370", D_80005440);

// Applies a pending volume change: the more 0x01..0x08 flags are set, the louder (10 + 2n
// percent of 0x500). Asm until Unk_80004028's vfunc5(s32) -> s32 and vfunc9(u16) are declared.
INCLUDE_ASM("src/main/tu_4C370", func_8004B770);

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

// Sets the music volume (0..150). Asm until Unk_80004028's vfunc6(f32) is declared.
INCLUDE_ASM("src/main/tu_4C370", func_8004B898);

// Stops the music.
void Unk_8004BA10::func_8004B8E4() {
    if (this->music != NULL) {
        this->music->vfunc2();
        this->music = NULL;
    }
}

// Starts a track at the settings' music volume, then returns to GAMEDATA. Asm until
// Unk_80000830::func_80009270 returns the track's Unk_80004028 and Unk_80004028::vfunc1 takes
// its argument.
INCLUDE_ASM("src/main/tu_4C370", func_8004B928);

void Unk_8004BA10::func_8004B9CC() {
    this->active = 0;
    this->music = NULL;
}

void Unk_8004BA10::func_8004B9D8() {
    this->active = 1;
}

#ifdef NON_MATCHING
Unk_8004BA10::~Unk_8004BA10() {  // differs: matches, but under the compiler's name _._12Unk_8004BA10
    D_80076D20 = NULL;
}
#else
INCLUDE_ASM("src/main/tu_4C370", func_8004B9E4);
#endif

Unk_8004BA10::Unk_8004BA10() {
    this->active = 0;
    this->music = NULL;
    this->flags = 0;
    D_80076D20 = this;
}
