#ifndef UNK_800B4700_H
#define UNK_800B4700_H

#include "common.h"
#include "types/unk_800B4A50.h"

// tu_92F70's Unk_800B4A50 with a word at 0x34 (-1 when built); the player's world entity
// (tu_BFF50) derives from it.
class Unk_800B4700 : public Unk_800B4A50 {
  public:
    /* 0x34 */ s32 unk34; // its slot in the message dispatcher (tu_93D30), -1 if none

    Unk_800B4700() asm("func_800CABB4");
    virtual ~Unk_800B4700();
};

#endif
