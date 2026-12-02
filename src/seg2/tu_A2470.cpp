#include "common.h"
#include "types/game.h"
#include "types/unk_800DA834.h"
#include "src/main/tu_4ACE0.h"
#include "src/main/tu_4B090.h"
#include "src/main/tu_DD50.h"
#include "src/seg2/tu_93B60.h"
#include "src/seg2/tu_9FDA0.h"
#include "src/seg2/tu_A2470.h"

INCLUDE_RODATA("src/seg2/tu_A2470", D_800B6130);

// Enters the UI directory.
static inline void enterUI(Unk_800CB930* dir) {
    dir->func_800CB804("UI");
}

static inline void readHeadlineDb() {
    func_8004A0E0("headline.hdb");
}

// The list whose name is the given one, upper-cased (NULL: none).
static inline Unk_800DA074* findList(Unk_800DA834* h, char* name) {
    u32 i;
    for (i = 0; i < UNK_800DA834_LISTS; i++) {
        char buf[0x10];
        char* upper = strupr(name);
        func_8000D2C0(buf, h->lists[i]->name);
        if (strcmp(buf, upper) == 0) {
            return h->lists[i];
        }
    }
    return NULL;
}

// The next headline of the named level's list: entries of the list's kind and the kinds after
// it, in turn (0x101..0x107); a kind-0x107 pick is a general headline (*general = 1).
#ifdef NON_MATCHING
s32 Unk_800DA834::func_800DA090(char* name, s32* general) {  // differs: the ROM reloads list->kind after each failed pick
    Unk_800DA074* list = findList(this, name);
    s32 r;

    switch (list->kind) {
        case 0x101:
            r = list->func_800D9B94(0x101);
            if (r != 0) {
                return r;
            }
        case 0x102:
            r = list->func_800D9B94(0x102);
            if (r != 0) {
                return r;
            }
        case 0x103:
            r = list->func_800D9B94(0x103);
            if (r != 0) {
                return r;
            }
        case 0x104:
            r = list->func_800D9B94(0x104);
            if (r != 0) {
                return r;
            }
        case 0x105:
            r = list->func_800D9B94(0x105);
            if (r != 0) {
                return r;
            }
        case 0x106:
            r = list->func_800D9B94(0x106);
            if (r != 0) {
                return r;
            }
        case 0x107:
            r = list->func_800D9B94(0x107);
            *general = 1;
            return r;
    }
    return 0;
}
#else
INCLUDE_ASM("src/seg2/tu_A2470", func_800DA090);
#endif

// Picks the headline page of the current level (GameSubContext::unk17C) and loads it from
// "GENERAL.HLB" or "HEADLINE.HLB" in the UI directory.
void Unk_800DA834::func_800DA210() {
    GameSubContext* sub = D_8006AB10;
    s32 general = FALSE;
    Unk_800DA074* list = findList(this, sub->unk17C);
    u32 page;

    if (sub->unk18 != 0) {
        page = sub->unk5D0;
        page++;
        if (list->kind == 0x107 || D_80127AC0 != 0) {
            general = TRUE;
            if (page >= 81 || D_80127AC0 != 0) {
                list->kind = 0x101;
                sub->unk5D0 = 0;
                sub->unk18 = 0;
                sub->func_80008C80(4);
            }
        } else if (page >= unk100) {
            page = 0;
            list->kind = 0x107;
            general = TRUE;
        }
    } else if (sub->unk5D4 != 0) {
        page = sub->unk5D0;
    } else {
        page = D_80127950->func_800DA090(sub->unk17C, &general);
    }
    sub->unk5D0 = page;
    sub->func_80008F48(page);
    enterUI(D_801272F0);
    if (general) {
        func_8004A490("GENERAL.HLB");
    } else {
        func_8004A490("HEADLINE.HLB");
    }
    D_801272F0->func_800CB780();
}
// Linker junk after "HEADLINE.HLB".
#if defined(VERSION_PAL)
RODATA_JUNK("0x4C, 0x42, 0x00, 0x48, 0x45, 0x41, 0x44, 0x4C, 0x49, 0x4E, 0x45");
#else
RODATA_JUNK("0x53, 0x5F, 0x41, 0x54, 0x54, 0x41, 0x43, 0x4B, 0x00, 0x00, 0x00");
#endif

// Clears the used flag of every entry of every list.
void Unk_800DA834::func_800DA3E8() {
    u8 i;

    for (i = 0; i < UNK_800DA834_LISTS; i++) {
        Unk_800DA074* list = lists[i];
        for (u8 j = 0; j < list->count; j++) {
            Unk_800D9EF4* e = list->func_800D9F18(j);
            e->used = 0;
        }
    }
}

// Makes the current level's unused kind-0x102 headline with this value the next one, unless
// one is already set.
void Unk_800DA834::func_800DA468(s32 value) {
    if (unk84 == 0) {
        Unk_800DA074* list = findList(this, D_8006AB10->unk17C);
        u32 i;
        for (i = 0; i < list->count; i++) {
            Unk_800D9EF4* e = list->func_800D9F18(i);
            s32 match = FALSE;
            if (e->kind == 0x102 && e->value == value) {
                match = e->used == 0;
            }
            if (match && unk84 == 0) {
                unk84 = value;
            }
        }
    }
}

void Unk_800DA834::func_800DA580() {
}

void Unk_800DA834::func_800DA588(const char* name) {
    strcpy(unkC4, name);
}

void Unk_800DA834::func_800DA5A4(const char* name) {
    strcpy(unk88, name);
}

// A random general headline, 0..80.
s32 Unk_800DA834::func_800DA5C0() {
    D_8006B5E0 = (D_8006B5E0 + 1) & 0x3FF;
    return (u16)(D_8006ADE0[D_8006B5E0] % 81);
}

Unk_800DA074* Unk_800DA834::func_800DA618(char* name) {
    return findList(this, name);
}

void Unk_800DA834::func_800DA6A8() {
    u8 i;

    loaded = FALSE;
    for (i = 0; i < UNK_800DA834_LISTS; i++) {
        lists[i]->func_800D9F34();
        delete lists[i];
        lists[i] = NULL;
    }
}

// Reads headline.hdb from the UI directory.
void Unk_800DA834::func_800DA720() {
    Unk_800CB930* dir = D_801272F0;
    loaded = TRUE;
    enterUI(dir);
    readHeadlineDb();
    dir->func_800CB780();
}

// Adds a list of count entries with this name.
Unk_800DA074* Unk_800DA834::func_800DA770(const char* name, u8 count) {
    Unk_800DA074* list;
    lists[this->count] = new Unk_800DA074;
    list = lists[this->count];
    func_8000D2FC(list->name, name);
    list->func_800D9FB4(count);
    this->count++;
    return list;
}

Unk_800DA834::~Unk_800DA834() {
    D_80127950 = NULL;
}

Unk_800DA834::Unk_800DA834() {
    u8 i;

    loaded = FALSE;
    D_80127950 = this;
    count = 0;
    unk84 = 0;
    for (i = 0; i < UNK_800DA834_LISTS; i++) {
        lists[i] = NULL;
    }
    unk100 = 189;
    unk88[0] = '\0';
}
