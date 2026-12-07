#ifndef PALETTE_CYCLE_RECORD_H
#define PALETTE_CYCLE_RECORD_H

#include "common.h"
#include "types/effect_record.h"

// palette_cycle_record: a record of type 0x60000 (effect PaletteCycleEffect); nothing to load.
struct PaletteCycleRecord : EffectRecord {
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;

    PaletteCycleRecord();
    ~PaletteCycleRecord();
};
SIZE_ASSERT(PaletteCycleRecord, 0x30);

#endif
