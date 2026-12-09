#ifndef LDB_MASK_H
#define LDB_MASK_H

#include "common.h"

// ldb_reader: the reader of a `[mask]` word over a record's list (paths, spheres, data blocks,
// values): bit `next` set skips entry `next`. Laid out as the head of LevelRecord, whose testFlag
// it is read with.
struct LdbMask {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ u32* bits;
    /* 0x8 */ s32 next;
    /* 0xC */ s32 unkC;
};
SIZE_ASSERT(LdbMask, 0x10);

#endif
