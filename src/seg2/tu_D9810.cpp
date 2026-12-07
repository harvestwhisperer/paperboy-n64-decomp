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
