#include "common.h"
#include "types/unk_800BAA70.h"

Unk_800BAA70::~Unk_800BAA70() {
}

Unk_800BAA70::Unk_800BAA70() {
}

void Unk_800BAA70::vfunc24() {
    Unk_800B9300::vfunc24();
}

void Unk_800BAA70::vfunc26(s32 dt) {
    Unk_800B9300::vfunc26(dt);
}

void Unk_800BAA70::vfunc57() {
    Unk_800B9300::vfunc57();
}

// The destructor's atlas name; the base destructor's asm name.
asm(".globl func_80107DC0\n.set func_80107DC0, _._12Unk_800BAA70\n"
    ".set _._12Unk_800B9300, func_80101DDC\n");
