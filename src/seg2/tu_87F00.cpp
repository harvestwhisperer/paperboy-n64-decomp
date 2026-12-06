#include "common.h"
#include "types/unk_800CFBA0.h"
#include "types/game.h"
#include "types/unk_800B1938.h"
#include "types/unk_800B4860.h"
#include "src/main/tu_7FE0.h"
#include "src/seg2/tu_97030.h"

// Calls func_800CF644 when GameSubContext::unkD4 is set and the current level's unk54 too.
void Unk_800B1938::func_800BFB20() {
    GameSubContext* sub = D_8006AB10;
    Unk_800CDEF0* level = unk48->levels[sub->unkE4];
    if (sub->unkD4 != 0 && level->unk54 != 0) {
        unk28->func_800CF644(this);
    }
}
