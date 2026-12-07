#include "common.h"
#include "types/unk_800BB998.h"

INCLUDE_RODATA("src/seg2/tu_D85A0", D_800BB970);

INCLUDE_ASM("src/seg2/tu_D85A0", func_801101C0);

INCLUDE_ASM("src/seg2/tu_D85A0", func_80110968);

// The vtable stays asm while its key function (vfunc3) is.
INCLUDE_RODATA("src/seg2/tu_D85A0", D_800BB998);
asm(".set _vt.12Unk_800BB998, D_800BB998\n");

Unk_800BB998::~Unk_800BB998() {
}

Unk_800BB998::Unk_800BB998() {
    kind = 0x28;
    obj = NULL;
}

// The destructor's atlas name.
asm(".globl func_80110BCC\n.set func_80110BCC, _._12Unk_800BB998\n");
