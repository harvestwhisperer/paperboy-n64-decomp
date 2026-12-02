#include "common.h"
#pragma implementation "unk_800CC5A0.h"
#include "src/seg2/tu_94390.h"

Unk_800CC5A0* D_80127310 = NULL;
Unk_800CC5A0* D_80127314 = NULL;

// The class's inline members, inlined below and emitted at the end of the TU in reverse order.

inline Unk_800CC5A0::Unk_800CC5A0() {
    D_80127310 = this;
    D_80127314 = this;
    count = 0;
    capacity = 200;
    pairs = new Unk_800CC5A0_Pair*[200];
    func_800CBFB0("NULL", 0);
}

inline Unk_800CC5A0::~Unk_800CC5A0() {
    for (s32 i = 0; i < count; i++) {
        delete pairs[i];
    }
    delete[] pairs;
    D_80127310 = NULL;
    D_80127314 = NULL;
}

inline s32 Unk_800CC5A0::func_800CC4AC(const char* name) {
    s32 len = strlen(name);
    s32 hash = 0;
    for (s32 i = len - 1; i != -1; i--) {
        hash <<= 8;
        hash += (u8)name[i];
    }
    return hash;
}

inline void Unk_800CC5A0::func_800CC440() {
    s32 n = capacity;
    Unk_800CC5A0_Pair** old = pairs;
    capacity = n + 20;
    pairs = new Unk_800CC5A0_Pair*[n + 20];
    memcpy(pairs, old, n * sizeof(Unk_800CC5A0_Pair*));
    delete[] old;
}

static inline s32 Unk_800CC5A0_compare(Unk_800CC5A0_Pair** a, Unk_800CC5A0_Pair** b) {
    return (*a)->hash - (*b)->hash;
}

// Inserts pair into the sorted array of count pairs (which has room for one more): the body of
// func_800CC224, which the ROM has inlined into func_800CBFB0 and func_800CC104 but emitted in
// place, not at the end with the class's inline members.
static inline void Unk_800CC5A0_insert(Unk_800CC5A0_Pair** pairs, Unk_800CC5A0_Pair* pair, s32 count) {
    Unk_800CC5A0_Pair** p = pairs;
    s32 i = 0;
    while (i < count) {
        if (Unk_800CC5A0_compare(p, &pair) > 0) {
            break;
        }
        p++;
        i++;
    }
    Unk_800CC5A0_Pair* cur = pair;
    Unk_800CC5A0_Pair* next;
    for (; i <= count; i++) {
        next = pairs[i];
        pairs[i] = cur;
        cur = next;
    }
}

void Unk_800CC5A0::func_800CBFB0(const char* name, s32 value) {
    s32 hash = func_800CC4AC(name);
    if (count == capacity) {
        func_800CC440();
    }
    Unk_800CC5A0_Pair* pair = new Unk_800CC5A0_Pair;
    pair->hash = hash;
    pair->value = value;
    Unk_800CC5A0_insert(pairs, pair, count);
    count++;
}

void Unk_800CC5A0::func_800CC104(s32 hash, s32 value) {
    if (count == capacity) {
        func_800CC440();
    }
    Unk_800CC5A0_Pair* pair = new Unk_800CC5A0_Pair;
    pair->hash = hash;
    pair->value = value;
    Unk_800CC5A0_insert(pairs, pair, count);
    count++;
}

// Inserts pair into the sorted array of count pairs (which has room for one more).
void Unk_800CC5A0::func_800CC224(Unk_800CC5A0_Pair** pairs, Unk_800CC5A0_Pair* pair, s32 count) {
    s32 i = 0;
    Unk_800CC5A0_Pair** item = &pair;
    Unk_800CC5A0_Pair** p = pairs;
    while (i < count) {
        if (Unk_800CC5A0_compare(p, item) > 0) {
            break;
        }
        p++;
        i++;
    }
    Unk_800CC5A0_Pair* cur = pair;
    Unk_800CC5A0_Pair* next;
    for (; i <= count; i++) {
        next = pairs[i];
        pairs[i] = cur;
        cur = next;
    }
}

// The pair whose hash is hash, else the last one the bisection looked at.
static inline Unk_800CC5A0_Pair* Unk_800CC5A0_find(Unk_800CC5A0* self, s32 hash) {
    s32 lo = 0;
    s32 hi = self->count;
    s32 mid = hi >> 1;
    Unk_800CC5A0_Pair* pair = self->pairs[mid];
    while (lo < hi) {
        s32 d = pair->hash - hash;
        if (d > 0) {
            hi = mid - 1;
        } else {
            if (d == 0) {
                break;
            }
            lo = mid + 1;
        }
        mid = (lo + hi) >> 1;
        pair = self->pairs[mid];
    }
    return pair;
}

Unk_800CC5A0_Pair* Unk_800CC5A0::func_800CC29C(const char* name) {
    return Unk_800CC5A0_find(this, func_800CC4AC(name));
}

Unk_800CC5A0_Pair* Unk_800CC5A0::func_800CC358(s32 hash) {
    return Unk_800CC5A0_find(this, hash);
}

s32 Unk_800CC5A0::func_800CC3B8(const char* name) {
    return func_800CC358(func_800CC4AC(name))->value;
}

s32 Unk_800CC5A0::func_800CC420(s32 hash) {
    return func_800CC358(hash)->value;
}

// The atlas name of the destructor until the atlas has the compiler's.
asm(".globl func_800CC500\n.set func_800CC500, _._12Unk_800CC5A0");

// The linker filled the rest of the word after the TU's one literal ("NULL") with junk.
#if defined(VERSION_PAL)
RODATA_JUNK("0x00, 0x00, 0x00");
#else
RODATA_JUNK("0x6E, 0x00, 0x00");
#endif
