#include "common.h"
#include "types/unk_80002BC8.h"

void Unk_80002C28::func_8002EB00() {
}

void Unk_80002C28::func_8002EB08() {
    if (flags & 1) {
        func_8002EB00();
    }
    flags |= 1;
}
