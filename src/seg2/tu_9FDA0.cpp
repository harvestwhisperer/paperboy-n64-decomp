#include "common.h"
#include "types/game.h"
#include "types/unk_8004b74c.h"
#include "types/unk_800D991C.h"
#include "src/main/tu_4C370.h"
#include "src/seg2/tu_967F0.h"
#include "src/seg2/tu_9FDA0.h"

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5E60);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5E68);

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D79C0);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5E98);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5E9C);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5EA4);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5EAC);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5EB4);

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D7AD8);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5ED0);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5ED8);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5EE0);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5EE8);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5EF0);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5EF8);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5F0C);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5F14);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5F1C);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5F24);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5F2C);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5F34);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5F48);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5F50);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5F58);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5F60);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5F68);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5F70);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5F78);

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D7BE0);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5F80);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5F94);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5F9C);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5FA4);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5FAC);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5FB4);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5FBC);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5FD0);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5FD8);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5FE0);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5FE8);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5FF0);

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D7F3C);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B5FF8);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B600C);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B6014);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B601C);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B6024);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B602C);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B6034);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B6048);

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D80EC);

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D8284);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B6058);

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D839C);

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D8454);

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D85AC);

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D86AC);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B6084);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B608C);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B6090);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B6094);

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D87A0);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B60A4);

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D8890);

#ifdef NON_MATCHING
Unk_800D8A54::~Unk_800D8A54() {  // differs: matches; needs its atlas name (_._12Unk_800D8A54)
}
#else
INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D8A30);
#endif

Unk_800D8A54::Unk_800D8A54() {
    name[0] = '\0';
    handler = NULL;
}

static inline Unk_800D8A54* commandAt(Unk_800D991C* list, u8 i) {
    return &list->entries[i];
}

// The command with this name and kind (NULL: none).
static inline Unk_800D8A54* findCommand(Unk_800D991C* list, const char* name, s32 kind) {
    s32 i;
    for (i = 0; i < UNK_800D991C_ENTRIES; i++) {
        Unk_800D8A54* e = commandAt(list, i);
        s32 match = FALSE;
        if (strcmp(name, e->name) == 0) {
            match = e->kind == kind;
        }
        if (match) {
            return e;
        }
    }
    return NULL;
}

// Runs the named command's handler with arg (0: no such command).
s32 Unk_800D991C::func_800D8A64(const char* name, s32 kind, s32 arg) {
    Unk_800D8A54* e = findCommand(this, name, kind);
    if (e != NULL) {
        e->handler(arg);
        return 1;
    }
    return 0;
}

Unk_800D8A54* Unk_800D991C::func_800D8B50(const char* name, s32 kind) {
    s32 i;
    for (i = 0; i < UNK_800D991C_ENTRIES; i++) {
        Unk_800D8A54* e = commandAt(this, i);
        s32 match = FALSE;
        if (strcmp(name, e->name) == 0) {
            match = e->kind == kind;
        }
        if (match) {
            return e;
        }
    }
    return NULL;
}

// The next command slot (the count, up to 0x6F).
u8 Unk_800D991C::func_800D8C08() {
    if (count < 0x6F) {
        count++;
    }
    return count;
}

// Sets the key and the handler it selects.
void Unk_800D8A54::func_800D8C28(s32 key) {
    u8 i;
    this->key = key;
    for (i = 0; i < 41; i++) {
        if (D_80127974[i].key == key) {
            handler = D_80127974[i].handler;
        }
    }
}

void Unk_800D8A54::func_800D8C70(s32 kind) {
    this->kind = kind;
}

void Unk_800D8A54::func_800D8C78(const char* name) {
    strcpy(this->name, name);
}

// Handler 0x6B.
#ifdef NON_MATCHING
void func_800D8C94(u32 arg) {  // differs: v0/v1 swapped in the modulo
    func_800CE81C(D_801274A0, arg % 3);
    D_8006AB10->func_80008938();
}
#else
INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D8C94);
#endif

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D8CE8);

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D8D7C);

INCLUDE_RODATA("src/seg2/tu_9FDA0", D_800B60B4);

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D8DE8);

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D8E30);

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D8E6C);

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D8EFC);

void func_800D8F38(s32) {
    D_80127954->func_800E4A34();
}

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D8F5C);

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D8FAC);

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D8FE8);

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D9070);

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D90AC);

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D9110);

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D9190);

// Adds a name to a high-score table of ten unless it is there: into the first empty slot.
void func_800D9214(Unk_800D92D4* table, const char* name) {
    s32 found = FALSE;
    s32 i = 0;
    Unk_800D92D4* e = table;
    do {
        if (strcmp(e->name, name) == 0) {
            found = TRUE;
        }
        i++;
        e++;
    } while (i < 10 && !found);
    i = 0;
    if (!found) {
        s32 done = FALSE;
        while (!done) {
            if (i >= 10) {
                break;
            }
            if (table[i].name[0] == '\0') {
                strcpy(table[i].name, name);
                done = TRUE;
            }
            i++;
        }
    }
}

// qsort order of high-score entries: higher scores first.
int func_800D92D4(const void* a, const void* b) {
    Unk_800D92D4 x = *(Unk_800D92D4*)a;
    Unk_800D92D4 y = *(Unk_800D92D4*)b;
    if (x.score < y.score) {
        return 1;
    }
    if (x.score == y.score) {
        return 0;
    }
    return -1;
}

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D9370);

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D93D4);

// Handler 0x69: the music volume.
void func_800D945C(u8 volume) {
    func_800CE780(D_801274A0, volume);
    D_80076D20->func_8004B898(volume);
}

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D949C);

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D9508);

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D956C);

void func_800D962C(s32) {
    GameSubContext* sub = D_8006AB10;
    sub->unk5BC = 30000;
    sub->unk5B8 = 1;
    sub->unk5C0 = 0;
    sub->unk5C4 = 0;
    sub->unk168 = 0;
    sub->unk164 = 0;
}

void func_800D9658(s32) {
    D_8006AB10->unk5BC = 30000;
}

void func_800D966C(s32) {
    D_8006AB10->unk5C8 = 1;
}

// Plays music track 0x1E (unless it is the current one).
void func_800D9680(s32) {
    GameSubContext* sub = D_8006AB10;
    if (sub->unkF0 != 0x1E) {
        sub->unkF0 = 0x1E;
        D_80076D20->func_8004B928(0x1E, 1);
    }
}

// Plays music track 0x1D (unless it is the current one).
void func_800D96C0(s32) {
    GameSubContext* sub = D_8006AB10;
    if (sub->unkF0 != 0x1D) {
        sub->unkF0 = 0x1D;
        D_80076D20->func_8004B928(0x1D, 1);
    }
}

// Plays music track 0x1C (unless it is the current one).
void func_800D9700(s32) {
    GameSubContext* sub = D_8006AB10;
    if (sub->unkF0 != 0x1C) {
        sub->unkF0 = 0x1C;
        D_80076D20->func_8004B928(0x1C, 1);
    }
}

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D9740);

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D9770);

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D9784);

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D97B4);

INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D97E4);

void func_800D9870(u8 value) {
    D_801274A0->unk1E = value;
}

void func_800D9880(u8 value) {
    D_801274A0->unk1D = value;
}

void Unk_800D991C::func_800D9890() {
    unk8C4 = 0;
}

#ifdef NON_MATCHING
Unk_800D991C::~Unk_800D991C() {  // differs: matches; needs its atlas name (_._12Unk_800D991C)
    D_80127970 = NULL;
}
#else
INCLUDE_ASM("src/seg2/tu_9FDA0", func_800D9898);
#endif

Unk_800D991C::Unk_800D991C() : count(0) {
    D_80127970 = this;
}
