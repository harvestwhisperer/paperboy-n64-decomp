#include "common.h"
#include "types/unk_800B78B0.h"
#include "types/unk_800B6950.h"
#include "types/unk_800BC580.h"
#include "types/game.h"
#include "src/seg2/tu_967F0.h"
#include "src/seg2/tu_9FDA0.h"
#include "src/seg2/tu_A2C70.h"
#include "src/seg2/tu_DBE20.h"

INCLUDE_RODATA("src/seg2/tu_B13E0", D_800B7890);

// Selects the player's character (0 Paperboy, 1 Papergirl).
static inline void setCharacter(Unk_800CE964* game, s32 girl) {
    game->func_800CE8AC(girl);
    game->func_800CE538();
}

#ifdef NON_MATCHING
// differs: the ROM keeps D_801274A0 in two registers (s0, s3), so the arms' calls are not shared
// Steps to the next option; "Paperboy" and "Papergirl" also pick the player's character.
void Unk_800B78B0::vfunc62() {
    Unk_800B5BF0::vfunc62();
    Unk_800B78B0_Desc* desc = (Unk_800B78B0_Desc*)props;
    ((Unk_800B7570*)desc)->func_800E7A18();
    Unk_800D991C* events = D_80127970;
    events->func_800D8A64((const char*)func_800E79BC(), 0x58, desc->index);
    Unk_800CE964* game = D_801274A0;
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
    Unk_800B78B0_Desc* desc = (Unk_800B78B0_Desc*)props;
    text->scale = 1.0f;
    if (desc != NULL) {
        char* option = desc->options[desc->index];
        text->unk14 = this == D_80128010->focus ? 5 : 1;
        text->func_801142A0(option, this, 0.0f, 0.0f, 0.5f);
    }
    return 0;
}
#else
INCLUDE_ASM("src/seg2/tu_B13E0", func_800E91AC);
#endif

void Unk_800B78B0::vfunc26(s32 dt) {
    obj->vfunc3(dt);
}

void Unk_800B78B0::vfunc24() {
    Unk_800B5BF0::vfunc24();
}
