#include "common.h"
#include "types/unk_80000680.h"

Unk_80000680::~Unk_80000680() {
}

void Unk_80000680::func_80008260() {
    unk8 = 0;
    unkC = 0;
}

void Unk_80000680::func_8000826C() {
    unk8 = 1;
    unkC = 0;
}

Unk_80000680::Unk_80000680() {
    unk8 = 0;
}

void Unk_80000680::func_80008294() {
    unkC = 0;
}

u32 Unk_80000680::func_8000829C() {
    return unk8;
}
