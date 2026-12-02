#include "common.h"
#include "types/unk_800BAE30.h"

Unk_800BAE30::~Unk_800BAE30() {
}

Unk_800BAE30::Unk_800BAE30() {
}

void Unk_800BAE30::vfunc24() {
    Unk_800B9300::vfunc24();
}

void Unk_800BAE30::vfunc26(u32 dt) {
    Unk_800B9300::vfunc26(dt);
}

void Unk_800BAE30::vfunc57() {
    Unk_800B9300::vfunc57();
}

// The destructor's atlas name; the base destructor's asm name.
asm(".globl func_80108010\n.set func_80108010, _._12Unk_800BAE30\n"
    ".set _._12Unk_800B9300, func_80101DDC\n");
