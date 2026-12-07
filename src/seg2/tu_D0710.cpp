#include "common.h"
#include "types/unk_800BB200.h"

Unk_800BB200::~Unk_800BB200() {
}

Unk_800BB200::Unk_800BB200() {
    kind = 0x27;
    obj = NULL;
}

void Unk_800BB200::vfunc4(s32 dt) {
}

void Unk_800BB200::vfunc3() {
}

void Unk_800BB200::vfunc2(Unk_800BB200_Arg arg) {
}

void Unk_800BB200::func_80108398() {
}

void Unk_800BB200::vfunc1(s32 kind, Unk_800B9300* obj) {
    this->kind = kind;
    this->obj = obj;
}

s32 Unk_800BB200::func_801083AC() {
    return kind;
}

void Unk_800BB200::vfunc6() {
}

void Unk_800BB200::vfunc5() {
}

// The destructor's atlas name.
asm(".globl func_80108330\n.set func_80108330, _._12Unk_800BB200\n");
