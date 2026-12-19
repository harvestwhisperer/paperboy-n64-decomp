#include "common.h"
#include "types/gol_name_table.h"
#include "src/main/gol_name_table.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

// Built -O3 (Makefile O3_SRCS): the functions small enough to inline are deferred to the end of the
// TU and emitted in reverse order of definition; only addName comes out in place. So the source order
// of the others is the reverse of the ROM's.

s32 gNameTableHeapId = -1;

// A name's slot: its first eight characters, each shifted 7 bits further, modulo the capacity.
u32 GolNameTable::hash(const char* name) {
    u32 i;
    u32 shift;
    u32 value = 0;
    shift = 0;
    for (i = 0; i < 8 && name[i] != 0; i++) {
        value += name[i] << shift;
        shift = (shift + 7) & 31;
    }
    return value % capacity;
}

s32 GolNameTable::hasEntries() {
    return entries != 0;
}

GolNameTable::GolNameTable() {
    entries = NULL;
    capacity = 0;
}

GolNameTable::~GolNameTable() {
    clear();
}

void GolNameTable::init(u32 size) {
    capacity = size;
    Heap_PushId(gNameTableHeapId);
    entries = new GolNameTable_Entry[capacity];
    Heap_PopId();

    if (entries == NULL) {
        __assert("", 0, 0, 0);
    }

    memset(entries, 0, capacity * sizeof(GolNameTable_Entry));
}

void GolNameTable::clear() {
    if (entries != NULL) {
        delete[] entries;
        entries = NULL;
    }
}

void* GolNameTable::findByName(const char* name) {
    u32 slot = hash(name);
    u32 start = slot;

    while (entries[slot].value != NULL) {
        if (strncmp(entries[slot].name, name, 8) == 0) {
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

void GolNameTable::findByValue(void* value, char* out) {
    for (u32 i = 0; i < capacity; i++) {
        if (entries[i].value == value) {
            strncpy(out, entries[i].name, 8);
            return;
        }
    }
    *out = 0;
}

void GolNameTable::setHeapId(s32 val) {
    gNameTableHeapId = val;
}

void GolNameTable::addName(const char* name, void* value) {
    u32 slot = hash(name);
    u32 start = slot;

    char buf[40];
    while (1) {
        if (entries[slot].value == NULL) {
            break;
        }
        if (strncmp(entries[slot].name, name, 8) == 0) {
            strncpy(buf, name, 8);
            buf[8] = 0;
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

    strncpy(entries[slot].name, name, 8);
    entries[slot].value = value;
}
