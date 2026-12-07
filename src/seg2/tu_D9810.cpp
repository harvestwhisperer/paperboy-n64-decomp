#include "common.h"
#include "types/unk_80111504.h"
#include "src/seg2/tu_D9810.h"

Unk_80111504* D_80129040 = NULL;

void Unk_80111504::func_80111430(s32 n) {
    table.func_800EF14C(n);
}

void Unk_80111504::func_8011144C() {
    unk0.func_800EFCD4();
    table.func_800EF134();
}

void Unk_80111504::func_80111478() {
    unk0.func_800EFCDC();
    table.func_800EF170();
}

Unk_80111504::~Unk_80111504() {
    D_80129040 = NULL;
}

Unk_80111504::Unk_80111504() {
    D_80129040 = this;
}

// The destructor's atlas name; the compiler's names of the bases' destructors, still asm.
asm(".globl func_801114A4\n.set func_801114A4, _._12Unk_80111504\n"
    ".globl _._12Unk_800EF238\n.set _._12Unk_800EF238, func_800EF1CC\n"
    ".globl _._12Unk_800EFF10\n.set _._12Unk_800EFF10, func_800EFEE4\n");
