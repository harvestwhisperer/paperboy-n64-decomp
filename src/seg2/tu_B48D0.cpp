#include "common.h"
#include "types/unk_800EC514.h"

Unk_800EC514::~Unk_800EC514() {
}

Unk_800EC514::Unk_800EC514() {
    unk4 = 0;
    unk8 = 0x27;
}

void Unk_800EC514::func_800EC528() {
}

void Unk_800EC514::func_800EC530(s32 a, s32 b) {
    unk0 = a;
    unk8 = b;
}
