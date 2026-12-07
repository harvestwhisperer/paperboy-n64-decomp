#include "common.h"
#include "types/palette_cycle_record.h"


PaletteCycleRecord::~PaletteCycleRecord() {
}

PaletteCycleRecord::PaletteCycleRecord() {
    unk20 = 0;
    unk24 = 0;
    unk28 = 0;
    unk2C = 0;
    unk1C = 0x60000;
}
