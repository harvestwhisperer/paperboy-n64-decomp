#ifndef UNK_800B46D8_H
#define UNK_800B46D8_H

#include "common.h"

class GolRenderDevice;

// Places the vptr of Unk_800B46D8 after its first 8 bytes (its real base is constructed by
// func_800CE388).
class Unk_800B46D8_Base {
  public:
    /* 0x00 */ u8 pad0[0x8];
    /* 0x08 */ // vtable

    virtual ~Unk_800B46D8_Base();
};

// tu_90C10's 0x2378-byte object (constructor func_800CAB0C, one instance D_801272D0; the game
// session's unk18). Owned by S3; only what seg2's game states read is here.
class Unk_800B46D8 : public Unk_800B46D8_Base {
  public:
    /* 0x0C */ u8 padC[0x4];
    /* 0x10 */ GolRenderDevice* device;
    /* 0x14 */ u8 pad14[0x2378 - 0x14];
};
SIZE_ASSERT(Unk_800B46D8, 0x2378);

#endif
