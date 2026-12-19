#include "common.h"
#include "types/ground_table.h"
#include "src/seg2/ground_table.h"
#include "src/seg2/pgb_scb_reader.h"

GroundTable* gGroundTable = NULL;

GroundTable::GroundTable() {
    count = 0;
    entries = NULL;
    gGroundTable = this;
}

GroundTable::~GroundTable() {
    gGroundTable = NULL;
}

// Reads the table from the file `path`.
void GroundTable::load(const char* path) {
    Pgb_Read(path);
}

void GroundTable::allocEntries(u32 n) {
    entries = new GroundType[n];
    count = n;
}

void GroundTable::freeEntries() {
    if (entries != NULL) {
        delete[] entries;
    }
    entries = NULL;
    count = 0;
}

// The entry named `name` (8 characters, case ignored), or NULL.
GroundType* GroundTable::findByName(const char* name) {
    u32 i;

    for (i = 0; i < count; i++) {
        if (strnicmp(name, entries[i].name, 8) == 0) {
            return &entries[i];
        }
    }
    return NULL;
}

GroundType* GroundTable::getEntry(u32 index) {
    if (index < count) {
        return &entries[index];
    }
    return NULL;
}

GroundType::GroundType() {
    unk4 = 0;
    unk8 = 0;
    unk20 = 0;
    name[0] = '\0';
    effect[0] = '\0';
    unkC = 1.0f;
    unk24 = 10.0f;
    unk28 = 30.0f;
}
