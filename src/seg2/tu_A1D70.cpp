#include "common.h"
#include "types/unk_800da074.h"
#include "types/unk_800DA834.h"
#include "src/main/tu_DD50.h"
#include "src/seg2/tu_9FDA0.h"
#include "src/seg2/tu_A1D70.h"

INCLUDE_ASM("src/seg2/tu_A1D70", func_800D9990);

// The next entry of the shared random table (tu_DD50).
static inline u16 random() {
    D_8006B5E0 = (D_8006B5E0 + 1) & 0x3FF;
    return D_8006ADE0[D_8006B5E0];
}

static inline Unk_800D9EF4* entryAt(Unk_800DA074* list, u8 i) {
    return &list->entries[i];
}

// Whether entry i is of the given kind, unused, and its condition holds.
static inline s32 isAvailable(Unk_800DA074* list, u8 i, s32 kind) {
    s32 ok = FALSE;
    if (list->entries[i].kind == kind && list->entries[i].used == 0) {
        ok = list->func_800D9990(i) != 0;
    }
    return ok;
}

// Picks the first available entry of the kind, marks it used and returns its value (0: none).
// Kinds 0x105 and 0x106 are taken only one time in four; kind 0x102 only the entry whose value
// is the headlines' unk84; kind 0x107 is a random general headline (0..80).
#ifdef NON_MATCHING
s32 Unk_800DA074::func_800D9B94(s32 kind) {  // differs: the 1 of the used-flag stores is not kept in a saved register
    Unk_800DA834* h = D_80127950;
    u8 i;
    s32 chance;

    switch (kind) {
        case 0x103:
            for (i = 0; i < count; i++) {
                if (isAvailable(this, i, kind)) {
                    entries[i].used = 1;
                    return entries[i].value;
                }
            }
            break;
        case 0x102:
            chance = kind == 0x105 || kind == 0x106;
            for (i = 0; i < count; i++) {
                if (isAvailable(this, i, kind) && entries[i].value == h->unk84) {
                    if (chance) {
                        if ((random() & 3) == 0) {
                            entries[i].used = 1;
                            return entries[i].value;
                        }
                        return 0;
                    }
                    entries[i].used = 1;
                    return entries[i].value;
                }
            }
            break;
        case 0x101:
        case 0x104:
        case 0x105:
        case 0x106:
            chance = kind == 0x105 || kind == 0x106;
            for (i = 0; i < count; i++) {
                if (isAvailable(this, i, kind)) {
                    if (chance) {
                        if ((random() & 3) == 0) {
                            entries[i].used = 1;
                            return entries[i].value;
                        }
                        return 0;
                    }
                    entries[i].used = 1;
                    return entries[i].value;
                }
            }
            break;
        case 0x107:
            for (i = 0; i < count; i++) {
                if (entryAt(this, i)->kind == kind) {
                    return h->func_800DA5C0();
                }
            }
            break;
    }
    return 0;
}
#else
INCLUDE_ASM("src/seg2/tu_A1D70", func_800D9B94);
#endif

#if defined(VERSION_US)
INCLUDE_RODATA("src/seg2/tu_A1D70", D_800B612C);

#endif
#ifdef NON_MATCHING
Unk_800D9EF4::~Unk_800D9EF4() {  // differs: matches; needs its atlas name (_._12Unk_800D9EF4)
}

Unk_800D9EF4::Unk_800D9EF4() {  // differs: matches; needs its atlas name (__12Unk_800D9EF4)
    kind = 0x100;
    value = 0;
    used = 0;
    key = 0;
    value2 = -1;
}
#else
INCLUDE_ASM("src/seg2/tu_A1D70", func_800D9ED0);

INCLUDE_ASM("src/seg2/tu_A1D70", func_800D9EF4);
// The compiler's names for the constructor and destructor until the atlas has them.
asm(".globl _._12Unk_800D9EF4\n.set _._12Unk_800D9EF4, func_800D9ED0\n"
    ".globl __12Unk_800D9EF4\n.set __12Unk_800D9EF4, func_800D9EF4\n");
#endif

Unk_800D9EF4* Unk_800DA074::func_800D9F18(u8 index) {
    return &entries[index];
}

void Unk_800DA074::func_800D9F34() {
    delete[] entries;
    entries = NULL;
}

void Unk_800DA074::func_800D9FAC() {
}

void Unk_800DA074::func_800D9FB4(u8 count) {
    entries = new Unk_800D9EF4[count];
    this->count = count;
}

#ifdef NON_MATCHING
Unk_800DA074::~Unk_800DA074() {  // differs: matches; needs its atlas name (_._12Unk_800DA074)
}

Unk_800DA074::Unk_800DA074() {  // differs: matches; needs its atlas name (__12Unk_800DA074)
    entries = NULL;
    count = 0;
    kind = 0x101;
}
#else
INCLUDE_ASM("src/seg2/tu_A1D70", func_800DA050);

INCLUDE_ASM("src/seg2/tu_A1D70", func_800DA074);
asm(".globl _._12Unk_800DA074\n.set _._12Unk_800DA074, func_800DA050\n"
    ".globl __12Unk_800DA074\n.set __12Unk_800DA074, func_800DA074\n");
#endif
