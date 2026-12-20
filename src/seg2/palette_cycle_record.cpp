#include "common.h"
#include "types/palette_cycle_record.h"

PaletteCycleRecord::PaletteCycleRecord() {
    first = 0;
    last = 0;
    rate = 0;
    texture = 0;
    type = EFFECT_PALETTE_CYCLE;
}

PaletteCycleRecord::~PaletteCycleRecord() {
}
