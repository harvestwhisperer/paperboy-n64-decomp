#ifndef BBB_RECORD_H
#define BBB_RECORD_H

#include "common.h"
#include "types/vector.h"

// One record of a `.BBB` file (Bbb_Read, bbb_reader): six floats, read in order.
struct BbbRecord {
    /* 0x00 */ Vec3f unk0;
    /* 0x0C */ Vec3f unkC;
};
SIZE_ASSERT(BbbRecord, 0x18);

#endif
