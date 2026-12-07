#include "common.h"
#include "types/unk_800BB930.h"

INCLUDE_ASM("src/seg2/tu_D7A70", func_8010F690);

INCLUDE_RODATA("src/seg2/tu_D7A70", D_800BB8EC);

INCLUDE_ASM("src/seg2/tu_D7A70", func_8010F880);

// The vtable stays asm while its key function (vfunc3) is.
INCLUDE_RODATA("src/seg2/tu_D7A70", D_800BB930);
asm(".set _vt.12Unk_800BB930, D_800BB930\n");

Unk_800BB930::~Unk_800BB930() {
}

Unk_800BB930::Unk_800BB930() {
    kind = 0x30;
    obj = NULL;
}

// The destructor's atlas name.
asm(".globl func_80110154\n.set func_80110154, _._12Unk_800BB930\n");
