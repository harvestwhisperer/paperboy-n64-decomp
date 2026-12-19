#ifndef FLAG_MASK_H
#define FLAG_MASK_H

#include "common.h"

// A flag word seen bit by bit: setFlag/testFlag work on the word at `bits`; readers count up
// `next`. ldb_reader reads a `[mask]` word over a record's list with it (paths, spheres, data
// blocks, values), game_object_manager an object's mask over its holder's entries.
class FlagMask {
  public:
    /* 0x0 */ s32 unk0;
    /* 0x4 */ u32* bits;
    /* 0x8 */ s32 next;
    /* 0xC */ s32 unkC;

    // Reads `word` from bit 0.
    void start(u32* word) {
        next = 0;
        unkC = 0;
        bits = word;
    }
    void setFlag(s32 bit, s32 set);
    s32 testFlag(s32 bit);
    // Tests bit `next` and steps past it.
    s32 testNext() { return testFlag(next++); }
};
SIZE_ASSERT(FlagMask, 0x10);

#endif
