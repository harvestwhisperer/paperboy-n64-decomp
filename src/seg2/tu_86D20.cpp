#include "common.h"
#include "types/app.h"
#include "types/game.h"
#include "types/unk_800B1938.h"
#include "src/main/tu_7FE0.h"
#include "src/seg2/tu_86D20.h"

#if defined(VERSION_US)
INCLUDE_RODATA("src/seg2/tu_86D20", D_800B1930);

#endif
INCLUDE_RODATA("src/seg2/tu_86D20", D_800B1938);

INCLUDE_RODATA("src/seg2/tu_86D20", D_800B19D8);

INCLUDE_RODATA("src/seg2/tu_86D20", D_800B19E4);

// Whether controller 0 holds button 0x3000000F or 0x3000000C.
#ifdef NON_MATCHING
s32 func_800BE940(void) {  // differs: the last test becomes sltu (the ROM branches, v0 = 1 in the delay slot)
    ControllerDevice* pad = D_8006AB04->unk48->vfunc13()->entries[0];
    if (pad == NULL) {
        return 0;
    }
    pad->vfunc6(0);
    if (pad->getButtonState(0x3000000F)) {
        return 1;
    }
    if (pad->getButtonState(0x3000000C)) {
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("src/seg2/tu_86D20", func_800BE940);
#endif

INCLUDE_ASM("src/seg2/tu_86D20", func_800BE9EC);

INCLUDE_RODATA("src/seg2/tu_86D20", D_800B1A1C);

INCLUDE_RODATA("src/seg2/tu_86D20", D_800B1A24);

INCLUDE_RODATA("src/seg2/tu_86D20", D_800B1A2C);

INCLUDE_RODATA("src/seg2/tu_86D20", D_800B1A34);

INCLUDE_RODATA("src/seg2/tu_86D20", D_800B1A44);

INCLUDE_RODATA("src/seg2/tu_86D20", D_800B1A48);

INCLUDE_RODATA("src/seg2/tu_86D20", D_800B1A5C);

INCLUDE_RODATA("src/seg2/tu_86D20", D_800B1A6C);

INCLUDE_RODATA("src/seg2/tu_86D20", D_800B1A80);

INCLUDE_RODATA("src/seg2/tu_86D20", D_800B1A90);

INCLUDE_RODATA("src/seg2/tu_86D20", D_800B1A98);

INCLUDE_RODATA("src/seg2/tu_86D20", D_800B1AA0);

INCLUDE_RODATA("src/seg2/tu_86D20", D_800B1AB4);

INCLUDE_RODATA("src/seg2/tu_86D20", D_800B1ABC);

INCLUDE_RODATA("src/seg2/tu_86D20", jtbl_800B1AC0);

INCLUDE_ASM("src/seg2/tu_86D20", func_800BF568);

void Unk_800B1938::func_800BFA74(s32, s32) {
}

void Unk_800B1938::func_800BFA7C() {
}

void Unk_800B1938::func_800BFA84() {
}

void Unk_800B1938::func_800BFA8C() {
}

#ifdef NON_MATCHING
Unk_800B1938::~Unk_800B1938() {  // differs: waits for its name (_._12Unk_800B1938) and the vtable's
    D_80125894 = NULL;
}
#else
INCLUDE_ASM("src/seg2/tu_86D20", func_800BFA94);
#endif

#ifdef NON_MATCHING
Unk_800B1938::Unk_800B1938() {  // differs: waits for the vtable's name (_vt.12Unk_800B1938)
    unk50 = NULL;
    unk54 = NULL;
    unk58 = NULL;
    unk5C = NULL;
    unk60 = NULL;
    unk64 = NULL;
    unk68 = NULL;
    unk6C = NULL;
    D_80125894 = this;
}
#else
INCLUDE_ASM("src/seg2/tu_86D20", func_800BFAC0);
#endif
