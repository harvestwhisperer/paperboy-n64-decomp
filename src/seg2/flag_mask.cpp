#include "common.h"
#include "types/flag_mask.h"

void FlagMask::setFlag(s32 bit, s32 set) {
    if (set) {
        *bits |= 1 << bit;
    } else {
        *bits &= ~(1 << bit);
    }
}

s32 FlagMask::testFlag(s32 bit) {
    return ((1 << bit) & *bits) != 0;
}
