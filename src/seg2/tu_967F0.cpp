#include "common.h"
#include "types/unk_800CE964.h"
#include "types/game.h"
#include "types/sfx.h"
#include "types/unk_8004b74c.h"
#include "src/main/tu_4C370.h"
#include "src/main/tu_4D370.h"
#include "src/main/tu_DD50.h"
#include "src/seg2/tu_8F7D0.h"
#include "src/seg2/tu_967F0.h"
#include "src/seg2/tu_B00E0.h"

INCLUDE_RODATA("src/seg2/tu_967F0", D_800B4910);

static inline void setDefaultName(Unk_800CE964* p) {
    p->name[0] = '\0';
    strcpy(p->name, "PLAYER");
}

INCLUDE_RODATA("src/seg2/tu_967F0", D_800B4920);

INCLUDE_RODATA("src/seg2/tu_967F0", D_800B4924);

INCLUDE_ASM("src/seg2/tu_967F0", func_800CE410);

INCLUDE_ASM("src/seg2/tu_967F0", func_800CE538);

// Sets the sound effects' volume.
void Unk_800CE964::func_800CE758(u8 volume) {
    sfxVolume = volume;
    D_80076D50->func_8004CEF4(volume);
}

// Sets the music's volume.
void Unk_800CE964::func_800CE780(u8 volume) {
    musicVolume = volume;
    D_80076D20->func_8004B898(volume);
}

// The per-level byte unk1D, unless one of the cheats sides, fronts, backward, random forces 0x5A, 0, 0xB4
// or a random 0x1C..0x5B.
u8 Unk_800CE964::func_800CE7A8() {
    Unk_800E84B4* c = D_80128620;

    if (c->sides) {
        return 0x5A;
    }
    if (c->fronts) {
        return 0;
    }
    if (c->backward) {
        return 0xB4;
    }
    if (c->random) {
        D_8006B5E0 = (D_8006B5E0 + 1) & 0x3FF;
        return (D_8006ADE0[D_8006B5E0] & 0x3F) + 0x1C;
    }
    return unk1D;
}

// Sets the difficulty and, unless the game is in mode 5, loads its level list.
void Unk_800CE964::func_800CE81C(s32 d) {
    difficulty = d;
    if (D_8006AB10->func_80008C74() != 5) {
        switch (difficulty) {
            case 0:
                func_800C73F0("LEVELS\\EASY.UDB", 0);
                break;
            case 1:
                func_800C73F0("LEVELS\\MEDIUM.UDB", 0);
                break;
            case 2:
                func_800C73F0("LEVELS\\HARD.UDB", 0);
                break;
        }
    }
}

void Unk_800CE964::func_800CE8AC(s32 v) {
    unk18 = v;
}

Unk_800CE964::~Unk_800CE964() {
    D_801274A0 = NULL;
}

void Unk_800CE964::func_800CE8E0(const char* s) {
    strcpy(name, s);
}

// An empty destructor of a class the ROM shows nothing else of (no constructor, no callers).
Unk_800CE8FC::~Unk_800CE8FC() {
}
asm(".globl func_800CE8FC\n.set func_800CE8FC, _._12Unk_800CE8FC\n");

Unk_800CE920::Unk_800CE920() {
    unk0 = 0;
    unk1 = 0;
    unk2 = 0;
    unk4 = 0;
    unk8 = 0;
    unkC = 0;
    unk10 = 0;
}

void Unk_800CE920::func_800CE944() {
    unk0 = 0;
    unk1 = 0;
    unk2 = 0;
    unk3 = 0;
    unk4 = 0;
    unk8 = 0;
    unkC = 0;
}

Unk_800CE964::Unk_800CE964()
    : sfxVolume(0x55), musicVolume(0x5A), difficulty(0), unk8(0), unk18(0), unk1C(1), unk1D(0x32),
      unk1E(0x2D) {
    u8 i;

    D_801274A0 = this;
    unkA4 = 0;
    unkA8 = 0;
    unkAC = 0;
    unkB0 = 0;
    unkB4 = 0;
    unkB8 = 0;
    unkBC = 0;
    setDefaultName(this);
    for (i = 0; i < 0x1C; i++) {
        unk20[i] = 0;
    }
    unk90.func_800CE944();
}

// Sets the per-level byte: level `index`'s override when it has one, else the default.
void Unk_800CE964::func_800CEA3C(u8 v, s8 index) {
    if (index == -1) {
        unk1C = v;
        return;
    }
    if (D_801274A4[index] == -1) {
        unk1C = v;
        return;
    }
    D_801274A4[index] = v;
}

// The per-level byte of level `index` (-1: the default).
s32 Unk_800CE964::func_800CEA74(s8 index) {
    s32 v;

    if (index == -1) {
        return unk1C;
    }
    v = D_801274A4[index];
    if (v == -1) {
        v = unk1C;
    }
    return v;
}
