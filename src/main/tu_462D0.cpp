#include "common.h"
#include "types/unk_800048D0.h"

s32 Unk_800048D0::vfunc6(FileInfo*) {
    return 6;
}

s32 Unk_800048D0::vfunc9(s32, FileInfo*) {
    return 6;
}

s32 Unk_800048D0::vfunc8(s32*) {
    return 6;
}

s32 Unk_800048D0::vfunc7(s32*, s32*) {
    return 6;
}

Unk_800048D0::~Unk_800048D0() {
}

Unk_800048D0::Unk_800048D0() {
    state = 0;
    flag = 0;
}

void Unk_800048D0::clearFlag() {
    flag = 0;
}

s32 Unk_800048D0::getFlag() {
    return flag;
}

s32 Unk_800048D0::getState() {
    return state;
}

s32 Unk_800048D0::isInactive() {
    return state == 0;
}

s32 Unk_800048D0::activate() {
    state = 1;
    return 1;
}

s32 Unk_800048D0::setMode15() {
    state = 0x15;
    return 0x15;
}

s32 Unk_800048D0::setMode19() {
    state = 0x19;
    return 0x19;
}

s32 Unk_800048D0::setMode14() {
    state = 0x14;
    return 0x14;
}

s32 Unk_800048D0::setMode13() {
    flag = 1;
    state = 0x13;
    return 0x13;
}

s32 Unk_800048D0::setMode12() {
    state = 0x12;
    return 0x12;
}

void Unk_800048D0::reset() {
    state = 0;
}
