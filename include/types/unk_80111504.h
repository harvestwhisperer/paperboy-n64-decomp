#ifndef UNK_80111504_H
#define UNK_80111504_H

#include "common.h"
#include "types/unk_800EFF10.h"
#include "types/unk_800EF238.h"

// tu_D9810: the game session's collision manager (Unk_800B1938::unk2C, one instance at
// D_80129040): ground queries (Unk_800EFF10) and the grid of the game objects. Only its
// layout is here.
class Unk_80111504 : public Unk_800EFF10 {
  public:
    /* 0x004 */ Unk_800EF238 grid;
};
SIZE_ASSERT(Unk_80111504, 0x37C);

#endif
