#include "common.h"
#include "types/unk_800BB5E0.h"

Unk_800BB5E0::~Unk_800BB5E0() {
}

Unk_800BB5E0::Unk_800BB5E0() {
    kind = 0x38;
    obj = NULL;
}

void Unk_800BB5E0::vfunc4(s32 dt) {
}

// The destructor's atlas name.
asm(".globl func_8010D920\n.set func_8010D920, _._12Unk_800BB5E0\n");
