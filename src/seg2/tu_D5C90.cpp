#include "common.h"
#include "types/unk_8010D8D4.h"

Unk_8010D8D4::~Unk_8010D8D4() {
}

Unk_8010D8D4::Unk_8010D8D4() {
    kind = 0x31;
    obj = NULL;
}

// The destructor's atlas name; the base's under the asm's names.
asm(".globl func_8010D8B0\n.set func_8010D8B0, _._12Unk_8010D8D4\n");
