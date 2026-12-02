#include "common.h"
#pragma implementation "unk_800CB588.h"
#include "src/seg2/tu_93480.h"

Unk_800CB588* D_801272E0 = NULL;

// The elements' members, inlined below and emitted at the end of the TU in reverse order.

inline Unk_800CB768::Unk_800CB768() {
    unk0 = -1;
    unk4 = 0;
}

inline Unk_800CB768::~Unk_800CB768() {
}

inline Unk_800CB710::Unk_800CB710() {
    count = 0;
    items = NULL;
    cursor = 0;
    unkC = 0;
    for (s32 i = 1; i >= 0; i--) {
        unk10[i] = 0;
    }
}

inline Unk_800CB710::~Unk_800CB710() {
}

inline void Unk_800CB710::func_800CB6E4() {
}

inline void Unk_800CB710::func_800CB6A0() {
    D_801272E0->func_800CB434(items, count);
    cursor = 0;
    items = NULL;
    count = 0;
}

inline void Unk_800CB710::func_800CB698() {
    cursor = 0;
}

inline Unk_800CB768* Unk_800CB710::func_800CB664() {
    if (count - 2 < cursor) {
        return NULL;
    }
    cursor++;
    return &items[cursor];
}

inline void Unk_800CB710::func_800CB5CC(s32 a, s32 b) {
    Unk_800CB768* item;
    if (items == NULL) {
        item = D_801272E0->func_800CB43C(1);
        items = item;
        count = 1;
    } else {
        item = D_801272E0->func_800CB43C(1);
        count++;
    }
    item->unk0 = a;
    item->unk4 = b;
    cursor = count - 1;
}

void Unk_800CB588::func_800CB0A0() {
    for (s32 i = 0; i < count; i++) {
        entries[i].func_800CB6A0();
    }
    delete[] entries;
    delete[] pool;
    cur = 0;
    entries = NULL;
    count = 0;
    unk0 = 0;
}

void Unk_800CB588::func_800CB1AC(s32 a, s32 b) {
    entries[cur].func_800CB5CC(a, b);
}

void Unk_800CB588::func_800CB258(f32* v) {
    for (s32 i = 0; i < 2; i++) {
        entries[cur].unk10[i] = v[i];
    }
}

void Unk_800CB588::func_800CB2A0() {
}

void Unk_800CB588::func_800CB2A8(s32 a, s32 b) {
    unk28 = a;
    unk2C = b;
}

Unk_800CB710* Unk_800CB588::func_800CB2B4() {
    if (sub >= entries[cur].unkC) {
        if (count - 3 < cur) {
            done = 1;
        }
        sub = 0;
        cur++;
        return &entries[cur];
    }
    sub++;
    return &entries[cur];
}

Unk_800CB710* Unk_800CB588::func_800CB344() {
    if (cur < count) {
        return &entries[cur];
    }
    return NULL;
}

void Unk_800CB588::func_800CB374() {
    done = 1;
}

s32 Unk_800CB588::func_800CB380() {
    return done;
}

s32 Unk_800CB588::func_800CB38C(s32 a, s32 b) {
    if (a < 0) {
        return 1;
    }
    Unk_800CB710* eb = (Unk_800CB710*)(b * sizeof(Unk_800CB710) + (u32)entries);
    if (eb->count > 0) {
        return 1;
    }
    Unk_800CB710* ea = (Unk_800CB710*)(a * sizeof(Unk_800CB710) + (u32)entries);
    if (ea->count > 0) {
        return 1;
    }
    for (s32 i = 0; i < 2; i++) {
        if (eb->unk10[i] != ea->unk10[i]) {
            return 1;
        }
    }
    return 0;
}

void Unk_800CB588::func_800CB400() {
    for (s32 i = 0; i < count; i++) {
        entries[i].func_800CB698();
    }
    cur = 0;
}

void Unk_800CB588::func_800CB434(Unk_800CB768* items, s32 count) {
}

Unk_800CB768* Unk_800CB588::func_800CB43C(s32 n) {
    poolUsed += n;
    return &pool[poolUsed - n];
}

void Unk_800CB588::func_800CB45C(s32 count, s32 poolSize) {
    entries = new Unk_800CB710[count];
    this->count = count;
    cur = 0;
    pool = new Unk_800CB768[poolSize];
    this->poolSize = poolSize;
    poolUsed = 0;
}

void Unk_800CB588::func_800CB554() {
    done = 0;
}

Unk_800CB588::~Unk_800CB588() {
    D_801272E0 = NULL;
}

Unk_800CB588::Unk_800CB588() {
    unk2C = 1;
    unk0 = 0;
    count = 0;
    entries = NULL;
    cur = 0;
    sub = 0;
    unk14 = 0;
    done = 0;
    poolSize = 0;
    pool = NULL;
    poolUsed = 0;
    unk28 = 0;
    D_801272E0 = this;
}

// The atlas names of the three destructors until the atlas has the compiler's.
asm(".globl func_800CB55C\n.set func_800CB55C, _._12Unk_800CB588\n"
    ".globl func_800CB6EC\n.set func_800CB6EC, _._12Unk_800CB710\n"
    ".globl func_800CB744\n.set func_800CB744, _._12Unk_800CB768");
