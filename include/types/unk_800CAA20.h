#ifndef UNK_800CAA20_H
#define UNK_800CAA20_H

#include "common.h"

class Unk_80003278;
class Unk_800023D0;
struct GolModelEntity;

// What tu_90C10's func_800CAA20 makes from a loaded resource (S3's TU; only the fields the
// effects use are known): a model instance. The Master.EDB effects keep these in their
// resource lists and hold the current one in Unk_800BBAA0::unk0.
struct Unk_800CAA20 {
    /* 0x00 */ u8 pad0[0x8];
    /* 0x08 */ Unk_800023D0* textures;
    /* 0x0C */ u8 padC[0x8];
    /* 0x14 */ GolModelEntity* model;
    /* 0x18 */ u8 pad18[0x24];
    /* 0x3C */ Unk_80003278** unk3C;
};

#endif
