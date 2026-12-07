#include "common.h"
#include "types/game.h"
#include "types/unk_800B4860.h"
#include "src/main/tu_7FE0.h"
#include "src/main/tu_DD50.h"
#include "src/seg2/tu_94AA0.h"
#include "types/unk_800B8730.h"
#include "src/seg2/tu_BA380.h"
#include "types/unk_800B1B40.h"
#include "types/unk_800CFBA0.h"
#include "types/unk_800EADD0.h"
#include "types/unk_800F79A8.h"
#include "src/main/tu_8660.h"
#include "src/seg2/tu_885D0.h"
#include "src/seg2/tu_8BA90.h"
#include "src/seg2/tu_8F7D0.h"
#include "src/seg2/tu_967F0.h"
#include "src/seg2/tu_97030.h"
#include "src/seg2/tu_A2C70.h"
#include "src/seg2/tu_A80B0.h"
#include "src/seg2/tu_B00E0.h"
#include "src/seg2/tu_B2220.h"
#include "src/seg2/tu_CA860.h"

// The level's measure for its grade, kept in unk58: what is left of D_80128720's count (kind 0)
// or unk84 (kind 1).
static inline s32 calc58(Unk_800B4860* t) {
    switch (t->levels[D_8006AB10->unkE4]->unk24) {
        case 0: {
            Unk_800F79A8* o = D_80128720;
            s32 n;
            o->func_800F6A30();
            n = o->subscribers;
            o->func_800F6A30();
            t->unk58 = n - o->deliveredSubs;
            break;
        }
        case 1:
            t->unk58 = t->unk84;
            break;
    }
    return t->unk58;
}

#ifdef NON_MATCHING
#else
INCLUDE_RODATA("src/seg2/tu_94AA0", D_800B4800);
#endif

#ifdef NON_MATCHING
// Loads the levels of `path` (a LEVELS\*.UDB) and the current level's database
// (levels\<name>.LDB, or .LDF from text), then resets the score.
void Unk_800B4860::func_800CC6C0(const char* path) {  // differs: the frame is 0x18 bytes larger and saved registers differ
    GameSubContext* sub = D_8006AB10;
    Unk_800CDEF0* level;
    char* name;
    char a[8];
    char b[8];
    char c[8];
    char file[0x20];

    sub->func_80008C74();
    unk0 = (s32)D_80128710;
    unk48 = (s32)D_801286E0;
    unk60 = new Unk_800F79A8;
    func_800C73F0(path, 1);
    level = levels[sub->unkE4];
    if (sub->unk5EC != -1) {
        level->func_800CDE10(sub->unk5EC);
    }
    name = level->name;
    func_8000D2FC(a, name);
    if (D_801258D0->vfunc7() == 0) {
        func_8000D270(a, "Empty");
    }
    unk60->func_800F785C(a);
    unk60->func_800F727C((s32*)&sub->unk98[sub->unkE4].slots);
    func_8000D2FC(b, name);
    func_8000D2C0(c, b);
    if (D_801258D0->vfunc7() == 0) {
        strcpy(c, "Empty");
    }
    {
        char path2[0x20] = "levels\\";
        strcat(path2, c);
        if (D_8006AB04->unk10 != 0) {
            strcat(path2, ".LDB");
        } else {
            strcat(path2, ".LDF");
        }
        func_800C4D2C(path2, this, 0, 1);
    }
    unk60->func_800F7800();
    ((Unk_800B8730*)unk48)->func_800F3484();
    unk58 = unk5C = ((Unk_800B8730*)unk48)->func_800F33E4();
    unk68 = 0;
    unk6C = 0;
    unk70 = 0;
    unk74 = 0;
    unk78 = 0;
    unk7C = 0;
    unk80 = 0;
    unk84 = 0;
    unk88 = 0;
}
#else
INCLUDE_ASM("src/seg2/tu_94AA0", func_800CC6C0);
#endif

// Unloads: in game mode 5 (unless unk168/unk164/unk5F0) keeps the level's slots, then frees the
// level objects and the table.
#ifdef NON_MATCHING
void Unk_800B4860::func_800CC924() {  // differs: the ROM passes 0 in $a1 to func_800F6D74 (declared without arguments)
    GameSubContext* sub = D_8006AB10;
    u32 i;

    if (sub->func_80008C74() == 5 && sub->unk168 == 0 && sub->unk164 == 0 && sub->unk5F0 == 0) {
        unk60->func_800F6D74();
        unk60->func_800F71BC((s32*)&sub->unk98[sub->unkE4].slots);
        if (levels[sub->unkE4]->unk24 == 0) {
            D_801282B0->func_800E334C();
            D_801282B0->func_800E32B0();
            Unk_800F79A8* o = D_80128720;
            Unk_800E3F40* t = D_801282B0;
            o->func_800F6A30();
            s32 v = o->subPct;
            t->pad0[0x2D] = v;
        }
    }
    unk60->func_800F77AC();
    delete unk60;
    func_800CABF0();
    for (i = 0; i < count; i++) {
        if (levels[i] != NULL) {
            delete levels[i];
        }
    }
    if (capacity != 0 && levels != NULL) {
        delete[] levels;
    }
    unk48 = 0;
}
#else
INCLUDE_ASM("src/seg2/tu_94AA0", func_800CC924);
#endif

#ifdef NON_MATCHING
// Whether level `level` is open: the first two and level 3 always; one with a prerequisite
// (D_80127334) once that one is open and finished; else by its kind.
s32 Unk_800B4860::func_800CCAAC(u8 level) {  // differs: the kind tests are laid out differently
    GameSubContext* sub = D_8006AB10;
    s32 kind;

    if (sub->unk120 == 1) {
        return 1;
    }
    if (level < 2) {
        return 1;
    }
    if (level == 3) {
        return 1;
    }
    if (D_80127334[level] != -1) {
        s32 r = func_800CCAAC((u8)D_80127334[level]) != 0;
        if (D_801274A0->unk20[(u8)D_80127334[level]] == 0) {
            r = 0;
        }
        if (sub->unk5EC != -1) {
            r = 1;
        }
        return r;
    }
    kind = levels[level]->unk24;
    if ((u32)kind >= 7) {
        if (kind != 7) {
            return 1;
        }
    } else if (kind != 0) {
        return (s8)sub->func_80008F50(level - 1) > 2;
    }
    return sub->func_8000872C(level) >= levels[level]->func_800CDE24();
}
#else
INCLUDE_ASM("src/seg2/tu_94AA0", func_800CCAAC);
#endif

// Adds the bonus of the level's kind to the score.
void Unk_800B4860::func_800CCC0C() {
    switch (levels[D_8006AB10->unkE4]->unk24) {
        case 2:
            unk68 += 250;
            unk70 += 250;
            break;
        case 4:
            unk68 += 250;
            unk74 += 250;
            break;
        case 7:
            unk68 += 2500;
            unk80 += 2500;
            break;
        case 3:
            unk68 += 1000;
            unk7C += 1000;
            break;
        case 5:
            unk68 += 500;
            unk78 += 500;
            break;
    }
    unk58 = ((Unk_800B8730*)unk48)->func_800F33E4();
    D_80127AD0->func_800DBFD0();
}

// Whether the level's goal is met (unk58 down to 0), or, on level 0, the tutorial's hidden flag.
s32 Unk_800B4860::func_800CCD18() {
    u8 index = D_8006AB10->unkE4;

    switch ((u32)levels[index]->unk24) {
        case 0:
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
            if (calc58(this) == 0) {
                return 1;
            }
            break;
    }
    if (index == 0) {
        if (D_80128630->hidden != 0) {
            return 1;
        }
    }
    return 0;
}

// The level's grade 0..3: its measure against the level's three thresholds.
s32 Unk_800B4860::func_800CCE40() {
    Unk_800CDEF0* level = levels[D_8006AB10->unkE4];
    s32 v = 0;

    switch (level->unk24) {
        case 2:
        case 4:
        case 5:
            v = unk5C - unk58;
            break;
        case 3:
        case 6:
            if (func_800CCD18() != 0) {
                v = D_801274D0->left;
                break;
            }
        case 0:
        case 7:
            return 0;
        case 1:
            v = unk84;
            break;
    }
    if (v >= level->unk30) {
        return 3;
    }
    if (v >= level->unk34) {
        return 2;
    }
    return v >= level->unk38;
}

// Enters `score` with the player's name into the level's five best; whether it beats the best.
s32 Unk_800B4860::func_800CCF0C(u32 score) {
    Unk_800CAFA0* e = &D_8006AB10->unk98[D_8006AB10->unkE4];
    u32 best = e->entries[0].unk0;
    Unk_800CAFA0_Entry tab[6];
    u32 i;

    for (i = 0; i < 5; i++) {
        tab[i].unk0 = e->entries[i].unk0;
        strcpy(tab[i].name, e->entries[i].name);
    }
    tab[5].unk0 = score;
    strcpy(tab[5].name, D_801274A0->name);
    qsort(tab, 6, sizeof(Unk_800CAFA0_Entry), func_800CD720);
    for (i = 0; i < 5; i++) {
        e->entries[i].unk0 = tab[i].unk0;
        strcpy(e->entries[i].name, tab[i].name);
    }
    return best < score;
}

#ifdef NON_MATCHING
// Stores the round's results in the level's record.
void Unk_800B4860::func_800CD03C() {  // differs: D_8006AB10 is reloaded earlier
    GameSubContext* sub = D_8006AB10;
    Unk_800CAFA0* e = &sub->unk98[(u8)sub->unkE4];

    e->unk4 = (u32*)(unk68 + func_800CD780());
    e->unk8 = unk6C;
    e->unkC = unk70;
    e->unk10 = unk74;
    e->unk14 = unk78;
    e->unk18 = unk7C;
    e->unk1C = unk80;
    e->unk20 = unk84;
    e->unk24 = unk88;
    e->unk28 = 0;
    e->unk2C = calc58(this);
    e->unk30 = unk5C;
    e->unk0 = unk64;
    sub->unkF8 = D_801274D0->shown;
}
#else
INCLUDE_ASM("src/seg2/tu_94AA0", func_800CD03C);
#endif

#ifdef NON_MATCHING
// Fills the settings' level record (D_801274A0's unk90) for the current level.
void Unk_800B4860::func_800CD188() {  // differs: the record's stores are ordered differently
    GameSubContext* sub = D_8006AB10;
    Unk_800CE920* r = &D_801274A0->unk90;
    u32 cur = sub->unkE4;
    u8 index = cur;
    Unk_800CAFA0* e;

    r->unk0 = levels[index]->unk24;
    r->unk1 = cur;
    r->unk4 = 0;
    e = &sub->unk98[index];
    r->unk2 = e->unk140;
    r->unk8 = 0;
    r->unkC = 0;
    r->unk3 = e->unk140;
    if ((s8)sub->func_80008F50(index) == 1) {
        r->unk8 = 1;
    }
    if ((s8)sub->func_80008F50(index) == 2) {
        r->unkC = 1;
    }
}
#else
INCLUDE_ASM("src/seg2/tu_94AA0", func_800CD188);
#endif

#ifdef NON_MATCHING
// Updates the settings' level record after a round.
void Unk_800B4860::func_800CD278() {  // differs: the record's flag tests are laid out differently
    GameSubContext* sub = D_8006AB10;
    u32 cur = sub->unkE4;
    u8 index = cur;
    Unk_800CE920* r = &D_801274A0->unk90;
    Unk_800F79A8* o;
    s8 v;

    r->unk0 = levels[index]->unk24;
    r->unk1 = cur;
    o = D_80128720;
    o->func_800F6A30();
    r->unk10 = o->subPct;
    if (r->unk8 == 0) {
        v = sub->func_80008F50(index);
        if (v == 1) {
            r->unk8 = v;
        }
    } else {
        r->unk8 = 0;
    }
    if (r->unkC != 0) {
        r->unkC = 0;
    } else if ((s8)sub->func_80008F50(cur) == 2) {
        r->unkC = 1;
    }
    if (r->unk2 < unk64) {
        r->unk4 = 1;
        r->unk2 = unk64;
    }
}
#else
INCLUDE_ASM("src/seg2/tu_94AA0", func_800CD278);
#endif

// Resets the per-level values of D_801273A4 (levels 11, 18 and 27: 255).
void func_800CD398(void) {
    f32 v = D_8006AB00;
    D_801273A4[0] = v;
    D_801273A4[1] = v;
    D_801273A4[2] = v;
    D_801273A4[3] = v;
    D_801273A4[4] = v;
    D_801273A4[5] = v;
    D_801273A4[6] = v;
    D_801273A4[7] = v;
    D_801273A4[8] = v;
    D_801273A4[9] = v;
    D_801273A4[10] = v;
    D_801273A4[11] = 255.0f;
    D_801273A4[12] = v;
    D_801273A4[13] = v;
    D_801273A4[14] = v;
    D_801273A4[15] = v;
    D_801273A4[16] = v;
    D_801273A4[17] = v;
    D_801273A4[18] = 255.0f;
    D_801273A4[19] = v;
    D_801273A4[20] = v;
    D_801273A4[21] = v;
    D_801273A4[22] = v;
    D_801273A4[23] = v;
    D_801273A4[24] = v;
    D_801273A4[25] = v;
    D_801273A4[26] = v;
    D_801273A4[27] = 255.0f;
}

// The stub lacks the vtable's 8-byte alignment.
__asm__(".pushsection .rodata\n    .align 3\n.popsection\n");
INCLUDE_RODATA("src/seg2/tu_94AA0", _vt.12Unk_800B4860);

#ifdef NON_MATCHING
// Whether level `level`'s count (its slots', else its own) reaches its target.
s32 Unk_800B4860::func_800CD424(u8 level) {  // differs: the two table addresses are summed in the other order
    Unk_800CAFA0* e = (Unk_800CAFA0*)((u32)D_8006AB10->unk98 + level * sizeof(Unk_800CAFA0));
    Unk_800CDEF0* l = D_80127330->levels[level];
    Unk_8004A6AC* s = &e->slots;
    u8 n;

    if (s->unk0 == 0) {
        n = l->unk20;
    } else {
        n = s->func_8004A620();
    }
    return n >= (u8)l->unk2C;
}
#else
INCLUDE_ASM("src/seg2/tu_94AA0", func_800CD424);
#endif

#ifdef NON_MATCHING
// Whether the current level of game mode 5 counts (D_801282B0's unk60 set, not the first level).
s32 Unk_800B4860::func_800CD4AC() {  // differs: D_8006AB10 is loaded into s0 directly
    GameSubContext* sub = D_8006AB10;
    Unk_800CE964* s = D_801274A0;
    Unk_800CDEF0* level;
    s32 kind;

    if (sub->func_80008C74() != 5) {
        return 0;
    }
    if (D_801282B0->unk60 == 0) {
        return 0;
    }
    level = levels[sub->unkE4];
    if (sub->unkE4 == 0) {
        return 0;
    }
    kind = level->unk24;
    if (kind == 7 || kind == 3) {
        return 0;
    }
    if (kind == 1) {
        return 0;
    }
    if (kind != 0) {
        return 1;
    }
    if (s->difficulty != 0) {
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("src/seg2/tu_94AA0", func_800CD4AC);
#endif

s32 Unk_800B4860::func_800CD56C(u8 level) {
    return D_80127414[level];
}

void Unk_800B4860::func_800CD58C() {
    Unk_800CE964* s = D_801274A0;
    u8 index = D_8006AB10->unkE4;

    s->unk20[index] = func_800CCD18();
}

// How many of the unk8C ids in unk90 GameSubContext::func_80008D3C accepts.
s32 Unk_800B4860::func_800CD5D8() {
    u32 i = 0;
    GameSubContext* sub = D_8006AB10;
    s32 n = 0;
    while (i < unk8C) {
        if (sub->func_80008D3C(i)) {
            n++;
        }
        i++;
    }
    return n;
}

// The index of v in unk90, or -1.
u32 Unk_800B4860::func_800CD658(s32 v) {
    for (u32 i = 0; i < unk8C; i++) {
        if (unk90[i] == v) {
            return i;
        }
    }
    return (u32)-1;
}

void Unk_800B4860::func_800CD690(s32 v) {
    unk90[unk8C] = v;
    unk8C++;
}

// The sum of every level's best score.
s32 Unk_800B4860::func_800CD6B0() {
    s32 sum = 0;
    u32 i = 0;
    Unk_800CAFA0* e = D_8006AB10->unk98;

    while (1) {
        if (i >= 0x1C) {
            break;
        }
        i++;
        sum += e->entries[0].unk0;
        e++;
    }
    return sum;
}

s32 Unk_800B4860::func_800CD6E8() {
    s32 sum = 0;
    u32 i = 0;
    Unk_800CAFA0* e = D_8006AB10->unk98;

    while (1) {
        if (i >= 0x1C) {
            break;
        }
        i++;
        sum += e->entries[0].unk0;
        e++;
    }
    return sum;
}

// qsort comparator of func_800CCF0C: entries by their first word, largest first.
int func_800CD720(const void* a, const void* b) {
    u32 x = *(const u32*)a;
    u32 y = *(const u32*)b;
    if (x < y) {
        return 1;
    }
    if (x == y) {
        return 0;
    }
    return -1;
}

#ifdef NON_MATCHING
// The current level's best score.
s32 Unk_800B4860::func_800CD74C() {  // differs: base and offset are added in the other order
    GameSubContext* sub = D_8006AB10;
    return ((Unk_800CAFA0*)((u32)sub->unk98 + sub->unkE4 * sizeof(Unk_800CAFA0)))->entries[0].unk0;
}
#else
INCLUDE_ASM("src/seg2/tu_94AA0", func_800CD74C);
#endif

s32 Unk_800B4860::func_800CD780() {
    return 0;
}

// The index of the level called name, or -1.
u32 Unk_800B4860::func_800CD788(const char* name) {
    for (u32 i = 0; i < count; i++) {
        if (func_8000D374(name, levels[i]->name) == 0) {
            return i;
        }
    }
    return (u32)-1;
}

// The level called name, or NULL.
Unk_800CDEF0* Unk_800B4860::func_800CD808(const char* name) {
    Unk_800CDEF0* found = NULL;
    for (u32 i = 0; i < count; i++) {
        if (func_8000D374(name, levels[i]->name) == 0) {
            found = levels[i];
            break;
        }
    }
    return found;
}

s32 Unk_800B4860::func_800CD8A8() {
    return unk64 = func_800CCE40();
}

s32 Unk_800B4860::func_800CD8D0() {
    return calc58(this);
}

// Level `level`'s D_801273A4 value (45 while the cheat magoo is on), else 1023.
f32 Unk_800B4860::func_800CD970(u8 level) {
    if (level < 0x1C) {
        if (D_80128620->magoo != 0) {
            return 45.0f;
        }
        return D_801273A4[level];
    }
    return 1023.0f;
}

// Whether level `level` is unlocked by one of D_80128620's flags (all, 19 or 12 levels).
s32 Unk_800B4860::func_800CD9C8(u8 level) {
    Unk_800E84B4* c = D_80128620;

    if (c->unk234 != 0) {
        return level < 0x1C;
    }
    if (c->unk230 != 0) {
        return level < 0x13;
    }
    if (c->unk22C != 0) {
        return level < 0xC;
    }
    return 0;
}

// Whether level `level` can be played at this difficulty: 0..11 always, 12..18 not on easy.
s32 Unk_800B4860::func_800CDA14(u8 level) {
    if (level < 0xC) {
        return 1;
    }
    if (level < 0x13 && D_801274A0->difficulty == 0) {
        return 0;
    }
    return 1;
}

void* Unk_800B4860::vfunc1(Unk_800CEAC0* arg, s32 a2) {
    return func_800F252C((void*)unk48, arg);
}

// Appends a new level and returns it, growing the table by 32 entries when it is full.
Unk_800CDEF0* Unk_800B4860::func_800CDA70() {
    if (count == capacity) {
        Unk_800CDEF0** old = levels;
        levels = new Unk_800CDEF0*[count + 32];
        if (count != 0) {
            memcpy(levels, old, capacity * sizeof(Unk_800CDEF0*));
            delete[] old;
        }
        capacity += 32;
    }
    Unk_800CDEF0* level = new Unk_800CDEF0;
    levels[count] = level;
    count++;
    return level;
}

Unk_800B4860::~Unk_800B4860() {
    D_80127330 = NULL;
}

Unk_800B4860::Unk_800B4860() {
    unk48 = 0;
    levels = NULL;
    count = 0;
    capacity = 0;
    unk58 = 0;
    unk5C = 0;
    unk64 = 0;
    unk8C = 0;
    unk48 = 0;
    D_80127330 = this;
    for (u32 i = 0; i < 3; i++) {
        unk90[i] = 0;
    }
}

u32 Unk_800B4860::func_800CDBC8() {
    return count;
}

void Unk_800B4860::func_800CDBD4(s32 n) {
    unk68 += n;
    unk88 += n;
}

void Unk_800B4860::func_800CDBF0(s32 n) {
    unk68 += n;
    unk84 += n;
}

void Unk_800B4860::func_800CDC0C(s32 n) {
    unk68 += n;
    unk80 += n;
}

void Unk_800B4860::func_800CDC28(s32 n) {
    unk68 += n;
    unk7C += n;
}

void Unk_800B4860::func_800CDC44(s32 n) {
    unk68 += n;
    unk78 += n;
}

void Unk_800B4860::func_800CDC60(s32 n) {
    unk68 += n;
    unk74 += n;
}

void Unk_800B4860::func_800CDC7C(s32 n) {
    unk68 += n;
    unk70 += n;
}

void Unk_800B4860::func_800CDC98(s32 n) {
    unk68 += n;
    unk6C += n;
}

s32 Unk_800B4860::func_800CDCB4() {
    return unk68 + func_800CD780();
}

s32 Unk_800B4860::func_800CDCE0() {
    return unk88;
}

s32 Unk_800B4860::func_800CDCEC() {
    return unk84;
}

s32 Unk_800B4860::func_800CDCF8() {
    return unk80;
}

s32 Unk_800B4860::func_800CDD04() {
    return unk7C;
}

s32 Unk_800B4860::func_800CDD10() {
    return unk78;
}

s32 Unk_800B4860::func_800CDD1C() {
    return unk74;
}

s32 Unk_800B4860::func_800CDD28() {
    return unk70;
}

s32 Unk_800B4860::func_800CDD34() {
    return unk6C;
}

s32 Unk_800B4860::func_800CDD40() {
    return unk68;
}

s32 Unk_800B4860::func_800CDD4C() {
    return unk64;
}

s32 Unk_800B4860::func_800CDD58() {
    return unk5C;
}

Unk_800CDEF0* Unk_800B4860::func_800CDD64(s32 i) {
    return levels[i];
}

void* Unk_800B4860::vfunc2() {
    return (void*)unk48;
}

s32 Unk_800B4860::func_800CDD88() {
    return unk48;
}

Unk_800B4860* func_800CDD94(void) {
    return D_80127330;
}

s32 Unk_800B4860::func_800CDDA4() {
    return unk64;
}

// One of the unk3C entries of unk40, at random (the D_8006ADE0 table).
u8 Unk_800CDEF0::func_800CDDB0() {
    D_8006B5E0 = (D_8006B5E0 + 1) & 0x3FF;
    return unk40[(u8)D_8006ADE0[D_8006B5E0] % unk3C];
}

s32 Unk_800CDEF0::func_800CDE04() {
    return unk1C;
}

void Unk_800CDEF0::func_800CDE10(s32 v) {
    unk20 = v;
}

s32 Unk_800CDEF0::func_800CDE18() {
    return unk20;
}

u32 Unk_800CDEF0::func_800CDE24() {
    return unk18;
}

// Sets unk0 to a copy of s.
void Unk_800CDEF0::func_800CDE30(const char* s) {
    if (unk0 != NULL) {
        delete[] unk0;
    }
    unk0 = new char[strlen(s) + 1];
    strcpy(unk0, s);
}

Unk_800CDEF0::~Unk_800CDEF0() {
    if (unk0 != NULL) {
        delete[] unk0;
    }
    if (unk40 != NULL) {
        delete[] unk40;
    }
}

Unk_800CDEF0::Unk_800CDEF0() {
    unk28 = 100;
    unk3C = 0;
    unk40 = NULL;
    unk0 = NULL;
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
    unk54 = 0;
    unk58 = 0;
    unk30 = 0;
    unk34 = 0;
    unk38 = 0;
    name[0] = 0;
    unkC[0] = 0;
    unk44.r = 0xC2;
    unk44.g = 0xCF;
    unk44.b = 0xFE;
    unk44.a = 0xFF;
    unk48.r = 0x12;
    unk48.g = 0x88;
    unk48.b = 0xCC;
    unk48.a = 0xFF;
    unk4C.r = 0xC2;
    unk4C.g = 0xCF;
    unk4C.b = 0xFE;
    unk4C.a = 0xFF;
    unk50.r = 0x12;
    unk50.g = 0x88;
    unk50.b = 0xCC;
    unk50.a = 0xFF;
}
