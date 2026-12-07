#include "common.h"
#include "src/seg2/screen_table.h"

INCLUDE_RODATA("src/seg2/screen_table", D_800B6DA0);

void ScreenTable::release() {
}

void ScreenTable::init() {
}

// Counts the screen table's entries.
void ScreenTable::countScreens() {
    ScreenTable_Entry* e = gScreenEntries;
    s32 n = 0;
    while (e->id != 0x39) {
        e++;
        n++;
    }
    count = n;
}

// The name of screen `id`, or NULL.
const char* ScreenTable::getScreenName(s32 id) {
    ScreenTable_Entry* e = gScreenEntries;
    while (e->id != 0x39) {
        if (e->id == id) {
            return e->name;
        }
        e++;
    }
    return NULL;
}

ScreenTable::~ScreenTable() {
    gScreenTable = NULL;
}

ScreenTable::ScreenTable() {
    count = 0;
    gScreenTable = this;
}
