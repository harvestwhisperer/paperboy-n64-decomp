#include "common.h"
#include "types/unk_800CFBA0.h"
#include "types/game.h"
#include "types/unk_8004b74c.h"
#include "types/unk_800B1938.h"
#include "types/unk_800B4860.h"
#include "src/main/tu_4C370.h"
#include "src/main/tu_7FE0.h"
#include "src/main/tu_DD50.h"
#include "src/seg2/tu_85BC0.h"
#include "src/seg2/tu_86D20.h"
#include "src/seg2/tu_94AA0.h"
#include "src/seg2/tu_97030.h"
#include "src/seg2/tu_A80B0.h"

INCLUDE_RODATA("src/seg2/tu_85BC0", D_800B1700);

INCLUDE_RODATA("src/seg2/tu_85BC0", D_800B1708);

INCLUDE_RODATA("src/seg2/tu_85BC0", D_800B1710);

INCLUDE_RODATA("src/seg2/tu_85BC0", D_800B1718);

INCLUDE_ASM("src/seg2/tu_85BC0", func_800BD7E0);

INCLUDE_ASM("src/seg2/tu_85BC0", func_800BDC7C);

#if defined(VERSION_US)
INCLUDE_RODATA("src/seg2/tu_85BC0", D_800B1930);
#endif

// Starts the current level: its name into GameSubContext::unk17C, then state 6 (with the
// level's name as the cinema to play) for a kind-7 level before GameSubContext::unk5B4 is set,
// else state 5 with a random track (0x26..0x30) of music.
#ifdef NON_MATCHING
void Unk_800B1938::func_800BE768() {  // differs: unverified
    char name[16];
    char levelName[8];
    char cinema[0x80];
    GameSubContext* sub = D_8006AB10;

    sub->unk100 = 1;
    D_801274D0->func_800CFAE4(1);
    Unk_800CDEF0* level = D_80127330->levels[sub->unkE4];
    func_8000D2FC(levelName, level->name);
    func_8000D2C0(name, levelName);
    strcpy(sub->unk17C, name);
    if (sub->unk5B4 == 0 && level->unk24 == 7) {
        sub->func_80008C80(6);
        sub->unk5B0 = 5;
        strcpy(cinema, sub->unk17C);
        strcpy(sub->unk1B0, cinema);
    } else {
        sub->func_80008C80(5);
        D_8006B5E0 = (D_8006B5E0 + 1) & 0x3FF;
        sub->unkF0 = (u16)(D_8006ADE0[D_8006B5E0] % 11) + 0x26;
        D_80076D20->func_8004B928(sub->unkF0, 0);
    }
    if (sub->unkE4 == 0) {
        D_801282B0->func_800E2AC0();
    }
}
#else
INCLUDE_ASM("src/seg2/tu_85BC0", func_800BE768);
#endif

void func_800BE8D8(void) {
    D_8006AB10->unk100 = 1;
}

void Unk_800B1938::vfunc18() {
    vfunc13();
}

void Unk_800B1938::func_800BE914(s32 v) {
    unk88 = v;
}

s32 Unk_800B1938::func_800BE91C() {
    return unk90;
}

Unk_800B1938* func_800BE928(void) {
    return D_80125894;
}
