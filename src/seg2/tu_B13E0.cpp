#include "common.h"
#include "types/unk_800B78B0.h"
#include "types/unk_800B6950.h"
#include "types/unk_800BBAA0.h"
#include "types/game.h"
#include "src/seg2/tu_967F0.h"
#include "src/seg2/tu_9FDA0.h"
#include "src/seg2/tu_A2C70.h"
#include "src/seg2/tu_AFA30.h"
#include "src/seg2/tu_DBE20.h"

INCLUDE_RODATA("src/seg2/tu_B13E0", D_800B7890);

// Selects the player's character (0 Paperboy, 1 Papergirl).
static inline void setCharacter(Unk_801274A0* game, s32 girl) {
    func_800CE8AC(game, girl);
    func_800CE538(game);
}

#ifdef NON_MATCHING
// differs: the ROM keeps D_801274A0 in two registers (s0, s3), so the arms' calls are not shared
// Steps to the next option; "Paperboy" and "Papergirl" also pick the player's character.
void Unk_800B78B0::vfunc62() {
    Unk_800B5BF0::vfunc62();
    Unk_800B78B0_Desc* desc = (Unk_800B78B0_Desc*)unk6C;
    func_800E7A18(desc);
    s32 events = D_80127970;
    func_800D8A64(events, func_800E79BC(), 0x58, desc->index);
    Unk_801274A0* game = D_801274A0;
    char* option = desc->options[desc->index];
    if (strstr(option, "Paperboy") != NULL) {
        vfunc44(0xEB);
        setCharacter(game, 0);
    } else if (strstr(option, "Papergirl") != NULL) {
        vfunc44(0xEB);
        setCharacter(game, 1);
    } else {
        vfunc44(0xED);
    }
}
#else
INCLUDE_ASM("src/seg2/tu_B13E0", func_800E9000);
#endif

INCLUDE_RODATA("src/seg2/tu_B13E0", D_800B78B0);

#ifdef NON_MATCHING
// differs: matches; needs its atlas name (_._12Unk_800B78B0)
Unk_800B78B0::~Unk_800B78B0() {
}
#else
INCLUDE_ASM("src/seg2/tu_B13E0", func_800E9138);
#endif

#ifdef NON_MATCHING
// differs: matches; needs its atlas name (__12Unk_800B78B0, _vt.12Unk_800B78B0)
Unk_800B78B0::Unk_800B78B0() {
}
#else
INCLUDE_ASM("src/seg2/tu_B13E0", func_800E915C);
#endif

void Unk_800B78B0::vfunc57() {
    Unk_800B7570::vfunc57();
}

#ifdef NON_MATCHING
// differs: the colour (5 or 1) is chosen by a branch and a jump, not set before the branch
// Draws the item, then its current option (in colour 5 when selected).
s32 Unk_800B78B0::vfunc27() {
    Unk_800B7570::vfunc27();
    Unk_801158A8* text = D_80129060;
    Unk_800B78B0_Desc* desc = (Unk_800B78B0_Desc*)unk6C;
    text->unk8 = 1.0f;
    if (desc != NULL) {
        char* option = desc->options[desc->index];
        text->unk14 = this == D_80128010->unk4C ? 5 : 1;
        text->func_801142A0(option, this, 0.0f, 0.0f, 0.5f);
    }
    return 0;
}
#else
INCLUDE_ASM("src/seg2/tu_B13E0", func_800E91AC);
#endif

void Unk_800B78B0::vfunc26(s32 dt) {
    unk5C->vfunc3(dt);
}

void Unk_800B78B0::vfunc24() {
    Unk_800B5BF0::vfunc24();
}
