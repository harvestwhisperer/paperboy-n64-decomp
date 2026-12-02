#ifndef UNK_800CAA20_H
#define UNK_800CAA20_H

#include "common.h"

class Unk_80003278;

// What tu_90C10's func_800CAA20 makes from a loaded resource (S3's TU; only the field the
// effects use is known): the Master.EDB effects keep these in their resource lists.
struct Unk_800CAA20 {
    /* 0x00 */ u8 pad0[0x3C];
    /* 0x3C */ Unk_80003278** unk3C;
};

#endif
