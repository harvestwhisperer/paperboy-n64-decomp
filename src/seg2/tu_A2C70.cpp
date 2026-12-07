#include "common.h"
#include "types/game.h"
#include "types/unk_800B6950.h"
#include "types/unk_800B7570.h"
#include "types/unk_800B4860.h"
#include "types/unk_800CC5A0.h"
#include "types/unk_800D5E54.h"
#include "types/unk_800DC554.h"
#include "types/unk_800E4044.h"
#include "types/unk_800F79A8.h"
#include "types/unk_800BC3F0.h"
#include "types/unk_800C87D8.h"
#include "types/unk_8012C2B0.h"
#include "types/unk_8012AF28.h"
#include "types/unk_8012B5E8.h"
#include "types/unk_8012B938.h"
#include "src/main/tu_8660.h"
#include "src/seg2/tu_94390.h"
#include "src/seg2/tu_94AA0.h"
#include "src/seg2/tu_967F0.h"
#include "src/seg2/tu_9D0B0.h"
#include "src/seg2/tu_A2C70.h"
#include "src/seg2/tu_A80B0.h"
#include "src/seg2/tu_AC370.h"
#include "src/seg2/tu_BCAA0.h"
#include "src/seg2/tu_CA860.h"
#include "src/seg3/tu_102110.h"
#include "types/unk_8012A510.h"
#include "types/unk_8012A208.h"
#include "types/unk_800BC3F0.h"
#include "types/unk_800F1B78.h"
#include "types/unk_8012A7B8.h"
#include "types/unk_8012C538.h"
#include "types/unk_8012AC58.h"

INCLUDE_RODATA("src/seg2/tu_A2C70", D_800B6190);

INCLUDE_RODATA("src/seg2/tu_A2C70", D_800B6198);

INCLUDE_RODATA("src/seg2/tu_A2C70", D_800B61A0);

INCLUDE_RODATA("src/seg2/tu_A2C70", D_800B61A4);

INCLUDE_RODATA("src/seg2/tu_A2C70", D_800B61AC);

INCLUDE_RODATA("src/seg2/tu_A2C70", D_800B61B4);

INCLUDE_RODATA("src/seg2/tu_A2C70", D_800B61B8);

INCLUDE_RODATA("src/seg2/tu_A2C70", D_800B61C0);

INCLUDE_RODATA("src/seg2/tu_A2C70", D_800B61C8);

INCLUDE_ASM("src/seg2/tu_A2C70", func_800DA890);

INCLUDE_ASM("src/seg2/tu_A2C70", func_800DAC04);

INCLUDE_ASM("src/seg2/tu_A2C70", func_800DACD0);

INCLUDE_RODATA("src/seg2/tu_A2C70", D_800B6240);

INCLUDE_RODATA("src/seg2/tu_A2C70", D_800B6318);

INCLUDE_ASM("src/seg2/tu_A2C70", func_800DAEC8);

INCLUDE_RODATA("src/seg2/tu_A2C70", D_800B6330);

INCLUDE_ASM("src/seg2/tu_A2C70", func_800DB02C);

INCLUDE_RODATA("src/seg2/tu_A2C70", D_800B63DC);

INCLUDE_ASM("src/seg2/tu_A2C70", func_800DB6E0);

INCLUDE_ASM("src/seg2/tu_A2C70", func_800DB87C);

INCLUDE_ASM("src/seg2/tu_A2C70", func_800DBCCC);

INCLUDE_ASM("src/seg2/tu_A2C70", func_800DBE1C);

void Unk_800DC554::func_800DBFD0() {
    unk0 = 15;
}

INCLUDE_ASM("src/seg2/tu_A2C70", func_800DBFDC);

INCLUDE_ASM("src/seg2/tu_A2C70", func_800DC024);

void Unk_800DC554::func_800DC160() {
}

// Writes `n` as tally marks: n % 10 '+', then n / 10 '*'.
void Unk_800DC554::func_800DC168(u8 n, char* out) {
    if (n != 0) {
        u8 tens = n / 10;
        u8 ones = n % 10;
        s32 i;
        for (i = 0; i < ones; i++) {
            *out++ = '+';
        }
        for (i = 0; i < tens; i++) {
            *out++ = '*';
        }
        *out = '\0';
    }
}

void Unk_800DC554::func_800DC1EC() {
}

void Unk_800DC554::func_800DC1F4() {
}

INCLUDE_ASM("src/seg2/tu_A2C70", func_800DC1FC);

void Unk_800DC554::func_800DC22C() {
    if (D_80128010->unkC4 != 0) {
        D_801282B0->func_800DFE00();
    }
}

INCLUDE_ASM("src/seg2/tu_A2C70", func_800DC260);

void Unk_800DC554::func_800DC324() {
    unk34 = -5.0f;
    unk38 = -8.0f;
}

// Places the "SUB" text by the level's kind.
#ifdef NON_MATCHING
// differs: the else value is loaded before the test instead of in its own branch
void Unk_800DC554::func_800DC340() {
    f32 x;
    if (D_80127330->levels[D_8006AB10->unkE4]->unk24 == 1) {
        x = 12.0f;
    } else {
        x = -1.0f;
    }
    unk2C = x;
    unk30 = -12.0f;
}
#else
INCLUDE_ASM("src/seg2/tu_A2C70", func_800DC340);
#endif

void Unk_800DC554::func_800DC3A0() {
    unk24 = -1.0f;
    unk28 = -12.0f;
}

INCLUDE_ASM("src/seg2/tu_A2C70", func_800DC3BC);

#ifdef NON_MATCHING
// differs: matches; its names are the literals at the head of .rodata (a header inline's), which asm keeps there
void Unk_800DC554::func_800DC418() {
    Unk_800CC5A0* names = D_80127310;
    dumy = names->func_800CC3B8("DUMY");
    puf = names->func_800CC3B8("PUF");
    ihlt = names->func_800CC3B8("IHLT");
    ibos = names->func_800CC3B8("IBOS");
    sub = names->func_800CC3B8("SUB");
    scor = names->func_800CC3B8("SCOR");
    time = names->func_800CC3B8("TIME");
}
#else
INCLUDE_ASM("src/seg2/tu_A2C70", func_800DC418);
#endif

void Unk_800DC554::func_800DC4D4() {
    unk20 = D_80127330->func_800CD8D0();
}

void Unk_800DC554::func_800DC508() {
    unk10 = 1.0f;
}

void Unk_800DC554::func_800DC518() {
    unkC = 1.0f;
}

INCLUDE_RODATA("src/seg2/tu_A2C70", D_800B6530);

INCLUDE_RODATA("src/seg2/tu_A2C70", D_800B6548);

INCLUDE_RODATA("src/seg2/tu_A2C70", D_800B6580);

INCLUDE_RODATA("src/seg2/tu_A2C70", D_800B6588);

INCLUDE_RODATA("src/seg2/tu_A2C70", D_800B6590);

INCLUDE_RODATA("src/seg2/tu_A2C70", D_800B661C);

#if defined(VERSION_PAL)
INCLUDE_RODATA("src/seg2/tu_A2C70", D_pal_800B6890);

#endif
#if defined(VERSION_US)
INCLUDE_RODATA("src/seg2/tu_A2C70", D_800B67C0);

#endif

Unk_800DC554::~Unk_800DC554() {
    D_80127AD0 = NULL;
}

Unk_800DC554::Unk_800DC554() {
    D_80127AD0 = this;
    unk0 = 0;
    unk4 = 0;
    powerUp = 0;
    unkC = 0;
    unk10 = 0;
    unk14 = 0;
    unk18 = 0;
    medal = 0;
    unk20 = 0;
    unk24 = 0;
    unk28 = 0;
    unk2C = 0;
    unk30 = 0;
    unk34 = 0;
    unk38 = 0;
    puIcon = NULL;
    puf = NULL;
    ihlt = NULL;
    ibos = NULL;
    sub = NULL;
    scor = NULL;
    time = NULL;
    dumy = NULL;
}

INCLUDE_ASM("src/seg2/tu_A2C70", func_800DC5C0);

INCLUDE_ASM("src/seg2/tu_A2C70", func_800DC944);

INCLUDE_ASM("src/seg2/tu_A2C70", func_800DCA68);

// Shows the screen whose first element is named `name` and focuses it.
void Unk_800B6950::func_800DCED4(const char* name) {
    Unk_800B7570* e;
    D_801295F0 = D_8006AB10->unk178;
    strcpy(D_80128030, name);
    e = (Unk_800B7570*)names->func_800CC3B8(name);
    focus = e;
    screen = e;
    for (; e != NULL; e = e->func_800E7650(UI_LINK_NEXT)) {
        e->vfunc61();
        if (e->props->hidden != 0) {
            e->func_800FA530();
        } else {
            e->func_800FA544();
        }
        Unk_800B7570* child = e->func_800E7650(UI_LINK_CHILD);
        if (child != NULL) {
            func_800DF020(child);
        }
        if (e->func_800E7A04()) {
            func_8013ACDC(e);
        }
    }
    screen->vfunc60();
    unk40->func_800D5914(0);
    unk70 = 1;
}

INCLUDE_ASM("src/seg2/tu_A2C70", func_800DCFF0);

INCLUDE_RODATA("src/seg2/tu_A2C70", D_800B68C8);

INCLUDE_RODATA("src/seg2/tu_A2C70", D_800B68D0);

INCLUDE_ASM("src/seg2/tu_A2C70", func_800DD2C0);

// vfunc4: updates the shown elements, the timer, the result screen and the round's intro.
void Unk_800B6950::vfunc4(s32 dt) {
    u32 i;
    for (i = 0; i < count; i++) {
        Unk_800B8BC8* e = items[i];
        if (e->flags & 1) {
            e->vfunc26(dt);
        }
    }
    if (dt < timer) {
        timer -= dt;
    } else {
        timer = 0;
    }
    s32 round = FALSE;
    if (D_8006AB10->func_80008C74() == 4) {
        round = TRUE;
    } else if (D_8006AB10->func_80008C74() == 5) {
        round = TRUE;
    }
    if (round) {
        D_801282B0->func_800E2F54(dt);
    }
    if (unk70 == 0) {
        func_800DD2C0(dt);
    }
}

// The result code of the action whose element is `e` (0: none).
s32 Unk_800B6950::func_800DD7BC(Unk_800B7570* e) {
    Unk_800B6950_Action* a;
    s32 i;
    for (i = 0, a = D_80128014; i < actionCounts[0]; i++, a++) {
        if (e == a->element) {
            return a->result;
        }
    }
    for (i = 0, a = D_80128018; i < actionCounts[1]; i++, a++) {
        if (e == a->element) {
            return a->result;
        }
    }
    for (i = 0, a = D_80128020; i < actionCounts[2]; i++, a++) {
        if (e == a->element) {
            return a->result;
        }
    }
    for (i = 0, a = D_8012801C; i < actionCounts[3]; i++, a++) {
        if (e == a->element) {
            return a->result;
        }
    }
    for (i = 0, a = D_80128024; i < actionCounts[4]; i++, a++) {
        if (e == a->element) {
            return a->result;
        }
    }
    for (i = 0, a = D_80128028; i < actionCounts[5]; i++, a++) {
        if (e == a->element) {
            return a->result;
        }
    }
    return 0;
}

INCLUDE_ASM("src/seg2/tu_A2C70", func_800DD8D8);

// Leaves the shown screen for `next`, remembering the way back.
void Unk_800B6950::func_800DDCA4(Unk_800B7570* next) {
    Unk_800B7570* e;
    next->func_800E787C(screen->props->names[0]);
    prevFocus = focus;
    prevScreen = screen;
    if (next->desc->unk64 == 3) {
        ((Unk_8012A510*)next)->func_80136DA0("");
    }
    for (e = screen; e != NULL; e = e->func_800E7650(UI_LINK_NEXT)) {
        e->func_800FA530();
        Unk_800B7570* child = e->func_800E7650(UI_LINK_CHILD);
        if (child != NULL) {
            func_800DEEC8(child);
        }
    }
    e = next;
    focus = e;
    screen = e;
    for (; e != NULL; e = e->func_800E7650(UI_LINK_NEXT)) {
        e->vfunc61();
        if (e->props->hidden != 0) {
            e->func_800FA530();
        } else {
            e->func_800FA544();
        }
        Unk_800B7570* child = e->func_800E7650(UI_LINK_CHILD);
        if (child != NULL) {
            func_800DF020(child);
        }
        if (e->func_800E7A04()) {
            func_8013ACDC(e);
        }
    }
    screen->vfunc60();
}

INCLUDE_ASM("src/seg2/tu_A2C70", func_800DDE08);

INCLUDE_ASM("src/seg2/tu_A2C70", func_800DDF90);

INCLUDE_ASM("src/seg2/tu_A2C70", func_800DE3FC);

void Unk_800B6950::func_800DE498(const char* text) {
    if (text == NULL) {
        unk9E[0] = '\0';
        return;
    }
    D_80127AD0->func_800DC340();
    strcpy(unk9E, text);
    timer = 3000;
}

void Unk_800B6950::func_800DE4F4(const char* text) {
    if (text == NULL) {
        unk80[0] = '\0';
        return;
    }
    strcpy(unk80, text);
    timer = 3000;
}

// Whether level `level` can be played (unlocked, reached and available).
static inline Unk_800B4860* levelTable() {
    return D_80127330;
}

s32 Unk_800B6950::func_800DE530(u8 level) {
    Unk_800B4860* levels = levelTable();
    GameSubContext* sub = D_8006AB10;
    s32 ok = levels->func_800CDA14(level) != 0;
    if (sub->unk24[level] == 0) {
        ok = FALSE;
    }
    if (!levels->func_800CCAAC(level)) {
        ok = FALSE;
    }
    return ok;
}

// Goes back to the level select, focusing the element the manager kept (unk5C).
void Unk_800B6950::func_800DE5AC() {
    Unk_800B7570* e;
    Unk_800B7570* keep = D_80128010->unk5C;
    for (e = screen; e != NULL; e = e->func_800E7650(UI_LINK_NEXT)) {
        e->func_800FA530();
        Unk_800B7570* child = e->func_800E7650(UI_LINK_CHILD);
        if (child != NULL) {
            func_800DEEC8(child);
        }
    }
    screen = NULL;
    unk70 = 0;
    unk40->func_800D5914(1);
    func_800DCED4(D_800B6590);
    focus->vfunc61();
    keep->vfunc60();
    focus = keep;
}

#ifdef NON_MATCHING
// differs: matches; its "TIME" is func_800DD2C0's literal, which asm keeps
// TIME's block type is not known: a word at 0x54 (types 3, 5 and 6 have one; read as 3).
s32 Unk_800B6950::func_800DE67C() {
    return ((Unk_800F1B78_Props3*)D_80127310->func_800CC3B8("TIME")->props)->unk54;
}
#else
INCLUDE_ASM("src/seg2/tu_A2C70", func_800DE67C);
#endif

#ifdef NON_MATCHING
// differs: matches; its "TIME" is func_800DD2C0's literal, which asm keeps
// TIME's block type is not known: a word at 0x54 (types 3, 5 and 6 have one; read as 3).
void Unk_800B6950::func_800DE6AC(s32 value) {
    ((Unk_800F1B78_Props3*)D_80127310->func_800CC3B8("TIME")->props)->unk54 = value;
}
#else
INCLUDE_ASM("src/seg2/tu_A2C70", func_800DE6AC);
#endif

// vfunc6.
void Unk_800B6950::vfunc6() {
    u32 i = 0;
    while (i < count) {
        Unk_800B8BC8* e = items[i];
        i++;
        e->vfunc28();
    }
    if (D_8006AB10->func_80008C74() == 5) {
        hud->func_800DC418();
    }
}

u32 Unk_800B6950::func_800DE778(const char* level) {
    return D_80128720->func_800F77A0();
}

Unk_800B7570* Unk_800B6950::func_800DE7A0(Unk_800B7570* e) {
    return e->func_800E7650(UI_LINK_CHILD);
}

Unk_800B7570* Unk_800B6950::func_800DE7C0(Unk_800B7570* e) {
    return e->func_800E7650(8);
}

void Unk_800B6950::func_800DE7E0(const char* name) {
    func_800DDCA4((Unk_800B7570*)D_80127310->func_800CC3B8(name));
}

// Moves the focus to `e`.
void Unk_800B6950::func_800DE81C(Unk_800B7570* e) {
    focus->vfunc61();
    e->vfunc60();
    focus = e;
}

// Hides the shown screen.
void Unk_800B6950::func_800DE878() {
    Unk_800B7570* e;
    for (e = screen; e != NULL; e = e->func_800E7650(UI_LINK_NEXT)) {
        e->func_800FA530();
        Unk_800B7570* child = e->func_800E7650(UI_LINK_CHILD);
        if (child != NULL) {
            func_800DEEC8(child);
        }
    }
    screen = NULL;
    unk70 = 0;
    unk40->func_800D5914(1);
}

// Shows screen `id` of tu_AC370's table.
void Unk_800B6950::func_800DE8F4(s32 id) {
    func_800DCED4(D_80128480->func_800E3FD4(id));
}

// Deletes the elements and the HUD.
void Unk_800B6950::func_800DE930() {
    u32 i;
    for (i = 0; i < count; i++) {
        Unk_800B8BC8* e = items[i];
        e->desc->func_800F4880(e);
        e->vfunc24();
        delete e;
    }
    delete[] items;
    func_800EB6F0();
    hud->func_800DC1F4();
    delete hud;
}

// Chooses the action table D_80128024.
void Unk_800B6950::func_800DEA00() {
    Unk_800B6950_Action* a = D_80128024;
    s32 n = 0;
    Unk_800B6950_Action* entry = a;
    while (TRUE) {
        s32 result = a->result;
        a++;
        if (result == UI_ACTIONS_END) {
            break;
        }
        n++;
        entry->element = (Unk_800B7570*)names->func_800CC3B8(entry->name);
        entry++;
    }
    actionCounts[4] = n;
    actionCounts[0] = 0;
    actionCounts[1] = 0;
    actionCounts[2] = 0;
    actionCounts[3] = 0;
    actionCounts[5] = 0;
    result = 0;
}

// Chooses the action table D_80128020.
void Unk_800B6950::func_800DEA98() {
    Unk_800B6950_Action* a = D_80128020;
    s32 n = 0;
    Unk_800B6950_Action* entry = a;
    while (TRUE) {
        s32 result = a->result;
        a++;
        if (result == UI_ACTIONS_END) {
            break;
        }
        n++;
        entry->element = (Unk_800B7570*)names->func_800CC3B8(entry->name);
        entry++;
    }
    actionCounts[2] = n;
    actionCounts[0] = 0;
    actionCounts[1] = 0;
    actionCounts[3] = 0;
    actionCounts[4] = 0;
    actionCounts[5] = 0;
    result = 0;
}

// Chooses the action table D_80128028.
void Unk_800B6950::func_800DEB30() {
    Unk_800B6950_Action* a = D_80128028;
    s32 n = 0;
    Unk_800B6950_Action* entry = a;
    while (TRUE) {
        s32 result = a->result;
        a++;
        if (result == UI_ACTIONS_END) {
            break;
        }
        n++;
        entry->element = (Unk_800B7570*)names->func_800CC3B8(entry->name);
        entry++;
    }
    actionCounts[5] = n;
    actionCounts[0] = 0;
    actionCounts[1] = 0;
    actionCounts[2] = 0;
    actionCounts[4] = 0;
    result = 0;
}

// Chooses the action table D_8012801C.
void Unk_800B6950::func_800DEBC4() {
    Unk_800B6950_Action* a = D_8012801C;
    s32 n = 0;
    Unk_800B6950_Action* entry = a;
    while (TRUE) {
        s32 result = a->result;
        a++;
        if (result == UI_ACTIONS_END) {
            break;
        }
        n++;
        entry->element = (Unk_800B7570*)names->func_800CC3B8(entry->name);
        entry++;
    }
    actionCounts[3] = n;
    actionCounts[0] = 0;
    actionCounts[1] = 0;
    actionCounts[2] = 0;
    actionCounts[4] = 0;
    actionCounts[5] = 0;
    result = 0;
}

// Chooses the action table D_80128018.
void Unk_800B6950::func_800DEC5C() {
    Unk_800B6950_Action* a = D_80128018;
    s32 n = 0;
    Unk_800B6950_Action* entry = a;
    while (TRUE) {
        s32 result = a->result;
        a++;
        if (result == UI_ACTIONS_END) {
            break;
        }
        n++;
        entry->element = (Unk_800B7570*)names->func_800CC3B8(entry->name);
        entry++;
    }
    actionCounts[0] = 0;
    actionCounts[1] = n;
    actionCounts[2] = 0;
    actionCounts[3] = 0;
    actionCounts[4] = 0;
    result = 0;
}

// Chooses the action table D_80128014.
void Unk_800B6950::func_800DECF0() {
    Unk_800B6950_Action* a = D_80128014;
    s32 n = 0;
    Unk_800B6950_Action* entry = a;
    while (TRUE) {
        s32 result = a->result;
        a++;
        if (result == UI_ACTIONS_END) {
            break;
        }
        n++;
        entry->element = (Unk_800B7570*)names->func_800CC3B8(entry->name);
        entry++;
    }
    actionCounts[0] = n;
    actionCounts[1] = 0;
    actionCounts[2] = 0;
    actionCounts[3] = 0;
    actionCounts[4] = 0;
    result = 0;
}

void Unk_800B6950::func_800DED84() {
    unk7C = -750;
    Unk_800D5E54* d = D_80127700;
    func_800EB83C();
    unk6C = -1;
    screen = NULL;
    focus = NULL;
    prevFocus = NULL;
    prevScreen = NULL;
    unk60 = 0;
    unk64 = 0;
    unk68 = 0;
    unk70 = 0;
    unkB0 = 0;
    unkB4 = 0;
    unkBC = 1;
    unkB8 = 0;
    unkC0 = 0;
    unk74 = 0;
    unk78 = 0;
    unkC4 = 0;
    unk40 = d;
    names = D_80127310;
    hud = new Unk_800DC554;
    hud->func_800DC4D4();
}

Unk_800B8BC8* Unk_800B6950::func_800DEE3C(const char* name) {
    return names->func_800CC3B8(name);
}

// Hides the shown screen's elements.
void Unk_800B6950::func_800DEE5C() {
    Unk_800B7570* e;
    for (e = screen; e != NULL; e = e->func_800E7650(UI_LINK_NEXT)) {
        e->func_800FA530();
        Unk_800B7570* child = e->func_800E7650(UI_LINK_CHILD);
        if (child != NULL) {
            func_800DEEC8(child);
        }
    }
}

// Hides `e`, the elements after it and their groups.
void Unk_800B6950::func_800DEEC8(Unk_800B7570* e) {
    for (; e != NULL; e = e->func_800E7650(UI_LINK_NEXT)) {
        e->func_800FA530();
        Unk_800B7570* child = e->func_800E7650(UI_LINK_CHILD);
        if (child != NULL) {
            func_800DEEC8(child);
        }
    }
}

void Unk_800B6950::func_800DEF34(Unk_800B8BC8* e) {
    e->func_800FA530();
}

// Shows the screen's elements again and focuses its first.
void Unk_800B6950::func_800DEF50() {
    Unk_800B7570* e;
    for (e = screen; e != NULL; e = e->func_800E7650(UI_LINK_NEXT)) {
        e->vfunc61();
        if (e->props->hidden != 0) {
            e->func_800FA530();
        } else {
            e->func_800FA544();
        }
        Unk_800B7570* child = e->func_800E7650(UI_LINK_CHILD);
        if (child != NULL) {
            func_800DF020(child);
        }
        if (e->func_800E7A04()) {
            func_8013ACDC(e);
        }
    }
    screen->vfunc60();
}

// Shows `e`, the elements after it and their groups.
void Unk_800B6950::func_800DF020(Unk_800B7570* e) {
    for (; e != NULL; e = e->func_800E7650(UI_LINK_NEXT)) {
        e->vfunc61();
        if (e->props->hidden != 0) {
            e->func_800FA530();
        } else {
            e->func_800FA544();
        }
        Unk_800B7570* child = e->func_800E7650(UI_LINK_CHILD);
        if (child != NULL) {
            func_800DF020(child);
        }
        if (e->func_800E7A04()) {
            func_8013ACDC(e);
        }
    }
}

void Unk_800B6950::func_800DF0D8(Unk_800B7570* e) {
    e->vfunc61();
    if (e->props->hidden != 0) {
        e->func_800FA530();
    } else {
        e->func_800FA544();
    }
}

// Deletes element `e`.
void Unk_800B6950::func_800DF134(Unk_800B8BC8* e) {
    e->desc->func_800F4880(e);
    e->vfunc24();
    delete e;
}

INCLUDE_ASM("src/seg2/tu_A2C70", func_800DF190);

INCLUDE_ASM("src/seg2/tu_A2C70", func_800DF21C);

// Makes a name-entry field or key (Unk_8012A510) for `desc`.
Unk_800B7570* Unk_800B6950::func_800DF25C(Unk_800F1B78* desc) {
    Unk_800BC580* model = unk18->func_80115D88(desc->desc, desc->variant);
    Unk_8012A510* e = new Unk_8012A510;
    e->Unk_800B8BC8::vfunc23(model);
    func_800DF21C(desc, e);
    return e;
}

// Makes a slider (Unk_8012C538) for `desc`.
Unk_800B7570* Unk_800B6950::func_800DF2E4(Unk_800F1B78* desc) {
    Unk_800BC580* model = unk18->func_80115D88(desc->desc, desc->variant);
    Unk_8012C538* e = new Unk_8012C538;
    e->Unk_800B8BC8::vfunc23(model);
    func_800DF21C(desc, e);
    return e;
}

// Makes a sound slider (Unk_8012A7B8) for `desc`.
Unk_800B7570* Unk_800B6950::func_800DF36C(Unk_800F1B78* desc) {
    Unk_800BC580* model = unk18->func_80115D88(desc->desc, desc->variant);
    Unk_8012A7B8* e = new Unk_8012A7B8;
    e->Unk_800B8BC8::vfunc23(model);
    func_800DF21C(desc, e);
    return e;
}

INCLUDE_ASM("src/seg2/tu_A2C70", func_800DF3F4);

// Makes a level sign (Unk_8012AC58) for `desc`.
Unk_800B7570* Unk_800B6950::func_800DF47C(Unk_800F1B78* desc) {
    Unk_800BC580* model = unk18->func_80115D88(desc->desc, desc->variant);
    Unk_8012AC58* e = new Unk_8012AC58;
    e->Unk_800B8BC8::vfunc23(model);
    func_800DF21C(desc, e);
    return e;
}

INCLUDE_ASM("src/seg2/tu_A2C70", func_800DF504);

// Makes scrolling lines (Unk_8012A208) for `desc`.
Unk_800B7570* Unk_800B6950::func_800DF58C(Unk_800F1B78* desc) {
    Unk_800BC580* model = unk18->func_80115D88(desc->desc, desc->variant);
    Unk_8012A208* e = new Unk_8012A208;
    e->Unk_800B8BC8::vfunc23(model);
    func_800DF21C(desc, e);
    return e;
}

// Makes the title screen's camera flight (tu_103CB0) for record `desc`.
Unk_800B7570* Unk_800B6950::func_800DF614(Unk_800F1B78* desc) {
    Unk_800BC580* obj = unk18->func_80115D88(desc->desc, desc->variant);
    Unk_8012B938* e = new Unk_8012B938;
    e->Unk_800B8BC8::vfunc23(obj);
    func_800DF21C(desc, e);
    return e;
}

INCLUDE_ASM("src/seg2/tu_A2C70", func_800DF69C);

INCLUDE_ASM("src/seg2/tu_A2C70", func_800DF724);

// Makes the results screen (tu_1049B0) for record `desc`.
Unk_800B7570* Unk_800B6950::func_800DF7AC(Unk_800F1B78* desc) {
    Unk_800BC580* obj = unk18->func_80115D88(desc->desc, desc->variant);
    Unk_8012C2B0* e = new Unk_8012C2B0;
    e->Unk_800B8BC8::vfunc23(obj);
    func_800DF21C(desc, e);
    return e;
}

// Makes the level intro (tu_103130) for record `desc`.
Unk_800B7570* Unk_800B6950::func_800DF834(Unk_800F1B78* desc) {
    Unk_800BC580* obj = unk18->func_80115D88(desc->desc, desc->variant);
    Unk_8012B5E8* e = new Unk_8012B5E8;
    e->Unk_800B8BC8::vfunc23(obj);
    func_800DF21C(desc, e);
    return e;
}

// Makes the scrolling caption list (tu_102110) for record `desc`.
Unk_800B7570* Unk_800B6950::func_800DF8BC(Unk_800F1B78* desc) {
    Unk_800BC580* obj = unk18->func_80115D88(desc->desc, desc->variant);
    Unk_8012AF28* e = new Unk_8012AF28;
    e->Unk_800B8BC8::vfunc23(obj);
    func_800DF21C(desc, e);
    return e;
}

INCLUDE_ASM("src/seg2/tu_A2C70", func_800DF944);

INCLUDE_ASM("src/seg2/tu_A2C70", func_800DF9C8);

INCLUDE_RODATA("src/seg2/tu_A2C70", _vt.12Unk_800B6950);

Unk_800B6950::~Unk_800B6950() {
    D_80128010 = NULL;
}

Unk_800B6950::Unk_800B6950() {
    D_80128010 = this;
    unk20 = 0;
    actionCounts[0] = 0;
    actionCounts[1] = 0;
    actionCounts[2] = 0;
    actionCounts[3] = 0;
    actionCounts[5] = 0;
    unk5C = NULL;
    unkC8 = 0;
    unk80[0] = '\0';
    unk9E[0] = '\0';
    unkAA[0] = '\0';
#if defined(VERSION_PAL)
    timer = 1000;
    unk12C = 0;
#else
    timer = 1000;
#endif
}

#if defined(VERSION_PAL)
s32 Unk_800B6950::func_pal_800DFCAC() {
    return unk12C;
}

void Unk_800B6950::func_pal_800DFCB8(s32 value) {
    unk12C = value;
}

#endif
void Unk_800B6950::func_800DFADC(s32 value) {
    result = value;
}

Unk_800B7570* Unk_800B6950::func_800DFAE4() {
    return unk5C;
}

char* Unk_800B6950::func_800DFAF0() {
    return unkD6;
}

char* Unk_800B6950::func_800DFAF8() {
    return unkCC;
}

s32 Unk_800B6950::func_800DFB00() {
    return unkC8;
}

s32 Unk_800B6950::func_800DFB0C() {
    return unkC4;
}

s32 Unk_800B6950::func_800DFB18() {
    return unk78;
}

char* Unk_800B6950::func_800DFB24() {
    return unkAA;
}

char* Unk_800B6950::func_800DFB2C() {
    return unk9E;
}

char* Unk_800B6950::func_800DFB34() {
    return unk80;
}

s32 Unk_800B6950::func_800DFB3C() {
    return unk74;
}

s32 Unk_800B6950::func_800DFB48() {
    return unk6C;
}

Unk_800B7570* Unk_800B6950::func_800DFB54() {
    return prevScreen;
}

Unk_800B7570* Unk_800B6950::func_800DFB60() {
    return prevFocus;
}

s32 Unk_800B6950::func_800DFB6C() {
    return unkBC;
}

s32 Unk_800B6950::func_800DFB78() {
    return unk60;
}

s32 Unk_800B6950::func_800DFB84() {
    return unkB4;
}

s32 Unk_800B6950::func_800DFB90() {
    return unk70;
}

s32 Unk_800B6950::func_800DFB9C() {
    return timer > 0;
}

f32 Unk_800B6950::func_800DFBA8() {
    return unk68;
}

void Unk_800B6950::func_800DFBB4(Unk_800B7570* e) {
    unk5C = e;
}

void Unk_800B6950::func_800DFBBC() {
    timer = 0;
}

void Unk_800B6950::func_800DFBC4(const char* text) {
    strcpy(unkD6, text);
    unkC8 = 1;
}

void Unk_800B6950::func_800DFBF4(const char* text) {
    strcpy(unkCC, text);
    unkC8 = 1;
}

void Unk_800B6950::func_800DFC24(s32 value) {
    unkC8 = value;
}

void Unk_800B6950::func_800DFC2C(s32 value) {
    unkC4 = value;
}

void Unk_800B6950::func_800DFC34(s32 value) {
    unk78 = value;
}

void Unk_800B6950::func_800DFC3C(s32 value) {
    unk74 = value;
}

void Unk_800B6950::func_800DFC44(Unk_800B7570* e) {
    prevScreen = e;
}

void Unk_800B6950::func_800DFC4C(Unk_800B7570* e) {
    prevFocus = e;
}

void Unk_800B6950::func_800DFC54(s32 value) {
    unkBC = value;
}

void Unk_800B6950::func_800DFC5C(s32 value) {
    unk60 = value;
}

void Unk_800B6950::func_800DFC64(s32 value) {
    unk6C = value;
}

void Unk_800B6950::func_800DFC6C(s32 value) {
    unkB4 = value;
}

void Unk_800B6950::func_800DFC74(s32 value) {
    unk70 = value;
}

void Unk_800B6950::func_800DFC7C(s32 value) {
    unkB0 = value;
}

void Unk_800B6950::func_800DFC84(s32 value) {
    unkB8 = value;
}

void Unk_800B6950::func_800DFC8C(f32 value) {
    unk68 = value;
}

void Unk_800B6950::func_800DFC94(Unk_800B7570* e) {
    focus = e;
}

Unk_800B7570* Unk_800B6950::func_800DFC9C() {
    return focus;
}

Unk_800B7570* Unk_800B6950::func_800DFCA8() {
    return screen;
}

Unk_800B6950* Unk_800B6950::func_800DFCB4() {
    return D_80128010;
}
