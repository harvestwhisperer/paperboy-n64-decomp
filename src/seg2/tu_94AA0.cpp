#include "common.h"
#include "types/game.h"
#include "types/unk_800B4860.h"
#include "src/main/tu_7FE0.h"
#include "src/main/tu_DD50.h"
#include "src/seg2/tu_94AA0.h"
#include "src/seg2/tu_BA380.h"

INCLUDE_RODATA("src/seg2/tu_94AA0", D_800B4800);

INCLUDE_ASM("src/seg2/tu_94AA0", func_800CC6C0);

INCLUDE_ASM("src/seg2/tu_94AA0", func_800CC924);

INCLUDE_ASM("src/seg2/tu_94AA0", func_800CCAAC);

INCLUDE_ASM("src/seg2/tu_94AA0", func_800CCC0C);

INCLUDE_ASM("src/seg2/tu_94AA0", func_800CCD18);

INCLUDE_ASM("src/seg2/tu_94AA0", func_800CCE40);

INCLUDE_ASM("src/seg2/tu_94AA0", func_800CCF0C);

INCLUDE_ASM("src/seg2/tu_94AA0", func_800CD03C);

INCLUDE_ASM("src/seg2/tu_94AA0", func_800CD188);

INCLUDE_ASM("src/seg2/tu_94AA0", func_800CD278);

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
INCLUDE_RODATA("src/seg2/tu_94AA0", D_800B4860);

INCLUDE_ASM("src/seg2/tu_94AA0", func_800CD424);

INCLUDE_ASM("src/seg2/tu_94AA0", func_800CD4AC);

s32 Unk_800B4860::func_800CD56C(u8 level) {
    return D_80127414[level];
}

INCLUDE_ASM("src/seg2/tu_94AA0", func_800CD58C);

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

INCLUDE_ASM("src/seg2/tu_94AA0", func_800CD6B0);

INCLUDE_ASM("src/seg2/tu_94AA0", func_800CD6E8);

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

INCLUDE_ASM("src/seg2/tu_94AA0", func_800CD74C);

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

void Unk_800B4860::func_800CD8A8() {
    unk64 = func_800CCE40();
}

INCLUDE_ASM("src/seg2/tu_94AA0", func_800CD8D0);

INCLUDE_ASM("src/seg2/tu_94AA0", func_800CD970);

INCLUDE_ASM("src/seg2/tu_94AA0", func_800CD9C8);

INCLUDE_ASM("src/seg2/tu_94AA0", func_800CDA14);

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

#ifdef NON_MATCHING
Unk_800B4860::~Unk_800B4860() {  // differs: waits for its name (_._12Unk_800B4860) and the vtable's
    D_80127330 = NULL;
}
#else
INCLUDE_ASM("src/seg2/tu_94AA0", func_800CDB20);
#endif

#ifdef NON_MATCHING
Unk_800B4860::Unk_800B4860() {  // differs: waits for the vtable's name (_vt.12Unk_800B4860)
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
#else
INCLUDE_ASM("src/seg2/tu_94AA0", func_800CDB4C);
#endif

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

#ifdef NON_MATCHING
Unk_800CDEF0::~Unk_800CDEF0() {  // differs: waits for its name (_._12Unk_800CDEF0)
    if (unk0 != NULL) {
        delete[] unk0;
    }
    if (unk40 != NULL) {
        delete[] unk40;
    }
}
#else
INCLUDE_ASM("src/seg2/tu_94AA0", func_800CDE8C);
#endif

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
