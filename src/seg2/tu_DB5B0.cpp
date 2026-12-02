#include "common.h"
#include "types/unk_801133E8.h"
#include "src/seg2/tu_DB5B0.h"
#include "src/seg2/tu_8F360.h"

Unk_801133E8* D_80129050 = NULL;

Unk_801131D0::Unk_801131D0() {
    unk4 = 0;
    unk8 = 0;
    unk20 = 0;
    name[0] = '\0';
    name2[0] = '\0';
    unkC = 1.0f;
    unk24 = 10.0f;
    unk28 = 30.0f;
}

Unk_801131D0* Unk_801133E8::func_80113210(u32 index) {
    if (index < count) {
        return &entries[index];
    }
    return NULL;
}

// The entry named `name` (8 characters, case ignored), or NULL.
Unk_801131D0* Unk_801133E8::func_80113244(const char* name) {
    u32 i;

    for (i = 0; i < count; i++) {
        if (strnicmp(name, entries[i].name, 8) == 0) {
            return &entries[i];
        }
    }
    return NULL;
}

void Unk_801133E8::func_801132D0() {
    if (entries != NULL) {
        delete[] entries;
    }
    entries = NULL;
    count = 0;
}

void Unk_801133E8::func_8011330C(u32 n) {
    entries = new Unk_801131D0[n];
    count = n;
}

// Reads the table from the file `path`.
void Unk_801133E8::func_801133A0(const char* path) {
    func_800C6F80(path);
}

Unk_801133E8::~Unk_801133E8() {
    D_80129050 = NULL;
}

Unk_801133E8::Unk_801133E8() {
    count = 0;
    entries = NULL;
    D_80129050 = this;
}

// The constructor's and destructor's atlas names until the atlas has the compiler's.
asm(".globl func_801133E8\n.set func_801133E8, __12Unk_801133E8\n"
    ".globl func_801133BC\n.set func_801133BC, _._12Unk_801133E8");
