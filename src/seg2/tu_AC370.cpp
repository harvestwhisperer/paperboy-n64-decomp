#include "common.h"
#include "src/seg2/tu_AC370.h"

INCLUDE_RODATA("src/seg2/tu_AC370", D_800B6DA0);

void Unk_800E4044::func_800E3F90() {
}

void Unk_800E4044::func_800E3F98() {
}

// Counts the screen table's entries.
void Unk_800E4044::func_800E3FA0() {
    Unk_800E4044_Entry* e = D_80128484;
    s32 n = 0;
    while (e->id != 0x39) {
        e++;
        n++;
    }
    count = n;
}

// The name of screen `id`, or NULL.
const char* Unk_800E4044::func_800E3FD4(s32 id) {
    Unk_800E4044_Entry* e = D_80128484;
    while (e->id != 0x39) {
        if (e->id == id) {
            return e->name;
        }
        e++;
    }
    return NULL;
}

Unk_800E4044::~Unk_800E4044() {
    D_80128480 = NULL;
}

Unk_800E4044::Unk_800E4044() {
    count = 0;
    D_80128480 = this;
}
