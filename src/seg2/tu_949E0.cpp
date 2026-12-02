#include "common.h"
#include "src/seg2/tu_949E0.h"

Unk_800CC6AC* D_80127320 = NULL;

// The index of id in the list, -1 if it is not there.
s32 Unk_800CC6AC::func_800CC600(s32 id) {
    for (u32 i = 0; i < 3; i++) {
        if (ids[i] == id) {
            return i;
        }
    }
    return -1;
}

void Unk_800CC6AC::func_800CC62C(s32 id) {
    ids[idCount] = id;
    idCount++;
}

void Unk_800CC6AC::func_800CC64C() {
    unk0 = -1;
    unk4 = 0;
    unk8 = 0;
    unkC = -1;
    unk10 = 0;
    unk14 = -1;
    unk18 = 0;
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
    idCount = 0;
}

Unk_800CC6AC::~Unk_800CC6AC() {
    D_80127320 = NULL;
}

Unk_800CC6AC::Unk_800CC6AC() {
    D_80127320 = this;
}

// The atlas name of the destructor until the atlas has the compiler's.
asm(".globl func_800CC680\n.set func_800CC680, _._12Unk_800CC6AC");
