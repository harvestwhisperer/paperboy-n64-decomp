#include "common.h"
#pragma implementation "unk_800B48A8.h"
#include "src/main/tu_7FE0.h"
#include "src/seg2/tu_96380.h"

INCLUDE_RODATA("src/seg2/tu_96380", D_800B4880);

// The capacities a table rounds its size up to.
static const u32 D_800B48C8[16] = {
    11, 23, 47, 89, 127, 167, 251, 331, 467, 659, 1289, 2579, 5393, 10939, 50159, 100237,
};

// The class's inline members, inlined below and emitted after the vtable in reverse order.

inline u32 Unk_800B48A8::func_800CE3B0(const char* name) {
    u32 i;
    u32 shift;
    u32 value = 0;
    shift = 0;
    for (i = 0; i < 12 && name[i] != 0; i++) {
        value += name[i] << shift;
        shift = (shift + 7) & 31;
    }
    return value % capacity;
}

inline s32 Unk_800B48A8::func_800CE3A4() {
    return entries != NULL;
}

inline Unk_800B48A8::Unk_800B48A8() {
    entries = NULL;
    capacity = 0;
}

inline Unk_800B48A8::~Unk_800B48A8() {
    vfunc3();
}

// The name of the entry holding value, "" if none.
void Unk_800B48A8::func_800CDFA0(void* value, char* out) {
    for (u32 i = 0; i < capacity; i++) {
        if (entries[i].value == value) {
            strncpy(out, entries[i].name, 12);
            return;
        }
    }
    *out = 0;
}

void* Unk_800B48A8::func_800CE004(const char* name) {
    u32 slot = func_800CE3B0(name);
    u32 start = slot;

    while (entries[slot].value != NULL) {
        if (strncmp(entries[slot].name, name, 12) == 0) {
            return entries[slot].value;
        }
        slot++;
        if (slot >= capacity) {
            slot = 0;
        }
        if (slot == start) {
            return NULL;
        }
    }

    return NULL;
}

void Unk_800B48A8::func_800CE10C(const char* name, void* value) {
    u32 slot = func_800CE3B0(name);
    u32 start = slot;

    char buf[48];
    while (1) {
        if (entries[slot].value == NULL) {
            break;
        }
        if (strncmp(entries[slot].name, name, 12) == 0) {
            strncpy(buf, name, 12);
            buf[12] = 0;
            strcat(buf, ": Duplicate name encountered");
            __assert(D_800B4880, 0, 0, 0);
        }
        slot++;
        if (slot >= capacity) {
            slot = 0;
        }
        if (slot == start) {
            __assert(D_800B4880, 0, 0, 0);
        }
    }

    strncpy(entries[slot].name, name, 12);
    entries[slot].value = value;
}

void Unk_800B48A8::vfunc3() {
    if (entries != NULL) {
        delete[] entries;
        entries = NULL;
    }
}

void Unk_800B48A8::vfunc2(u32 size) {
    capacity = size;
    for (u32 i = 0; i < 16; i++) {
        if (size < D_800B48C8[i]) {
            capacity = D_800B48C8[i];
            break;
        }
    }
    entries = new Unk_800B48A8_Entry[capacity];
    if (entries == NULL) {
        __assert(D_800B4880, 0, 0, 0);
    }
    memset(entries, 0, capacity * sizeof(Unk_800B48A8_Entry));
}

// The atlas names of the destructor and the vtable until the atlas has the compiler's.
asm(".globl func_800CE338\n.set func_800CE338, _._12Unk_800B48A8\n"
    ".set D_800B48A8, _vt.12Unk_800B48A8");
