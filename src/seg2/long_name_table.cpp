#include "common.h"
#pragma implementation "long_name_table.h"
#include "src/main/pak_note_name.h"
#include "src/seg2/long_name_table.h"

// An unused "" of a header's inline function.
static inline const char* emptyName() {
    return "";
}

// The capacities a table rounds its size up to.
static const u32 sPrimeCapacities[16] = {
    11, 23, 47, 89, 127, 167, 251, 331, 467, 659, 1289, 2579, 5393, 10939, 50159, 100237,
};

// The class's inline members, inlined below and emitted after the vtable in reverse order.

inline u32 LongNameTable::hash(const char* name) {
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

inline s32 LongNameTable::hasEntries() {
    return entries != NULL;
}

inline LongNameTable::LongNameTable() {
    entries = NULL;
    capacity = 0;
}

inline LongNameTable::~LongNameTable() {
    clear();
}

// The name of the entry holding value, "" if none.
void LongNameTable::findByValue(void* value, char* out) {
    for (u32 i = 0; i < capacity; i++) {
        if (entries[i].value == value) {
            strncpy(out, entries[i].name, 12);
            return;
        }
    }
    *out = 0;
}

void* LongNameTable::findByName(const char* name) {
    u32 slot = hash(name);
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

void LongNameTable::addName(const char* name, void* value) {
    u32 slot = hash(name);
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
            __assert("", 0, 0, 0);
        }
        slot++;
        if (slot >= capacity) {
            slot = 0;
        }
        if (slot == start) {
            __assert("", 0, 0, 0);
        }
    }

    strncpy(entries[slot].name, name, 12);
    entries[slot].value = value;
}

void LongNameTable::clear() {
    if (entries != NULL) {
        delete[] entries;
        entries = NULL;
    }
}

void LongNameTable::init(u32 size) {
    capacity = size;
    for (u32 i = 0; i < 16; i++) {
        if (size < sPrimeCapacities[i]) {
            capacity = sPrimeCapacities[i];
            break;
        }
    }
    entries = new LongNameTable_Entry[capacity];
    if (entries == NULL) {
        __assert("", 0, 0, 0);
    }
    memset(entries, 0, capacity * sizeof(LongNameTable_Entry));
}

