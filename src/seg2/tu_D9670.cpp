#include "common.h"
#pragma implementation "unk_801113AC.h"
#include "types/unk_801113AC.h"

s32 Unk_801113AC::func_80111290() {
    return next;
}

// Requests `value`; flags 0x20 while it differs from the current one.
void Unk_801113AC::func_8011129C(s32 value) {
    next = value;
    if (cur != value) {
        flags |= 0x20;
    } else {
        flags &= ~0x20;
    }
}

s32 Unk_801113AC::func_801112CC() {
    return cur;
}

// Sets the current value: flags 0x10 if it is odd, else 0x8; 0x20 while it differs from the
// requested one.
void Unk_801113AC::func_801112D8(s32 value) {
    cur = value;
    if (value & 1) {
        flags = (flags & ~0x8) | 0x10;
    } else {
        flags = (flags & ~0x10) | 0x8;
    }
    if (cur != next) {
        flags |= 0x20;
    } else {
        flags &= ~0x20;
    }
}

void Unk_801113AC::func_8011133C() {
    nodes[0].func_801113EC();
    nodes[1].func_801113EC();
    cur = -1;
    next = -1;
    flags = 0;
    last = 0;
    lastTime = 0;
}

Unk_801113AC::~Unk_801113AC() {
}

Unk_801113AC::Unk_801113AC() {
    cur = -1;
    next = -1;
    flags = 0;
    last = 0;
    lastTime = 0;
}

// The atlas names of the compiler's destructors, which the asm of tu_BFF50 calls.
asm(".globl func_80111368\n.set func_80111368, _._12Unk_801113AC\n"
    ".globl func_801113F8\n.set func_801113F8, _._12Unk_8011141C\n"
    ".globl func_8011141C\n.set func_8011141C, __12Unk_8011141C\n"
    ".globl func_801113EC\n.set func_801113EC, func_801113EC__12Unk_8011141C\n");
