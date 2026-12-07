#include "common.h"
#include "types/unk_8012C538.h"
#include "types/unk_800BC580.h"
#include "types/unk_800D991C.h"
#include "src/seg2/tu_9FDA0.h"

INCLUDE_RODATA("src/seg3/tu_107570", D_8012C530);

void Unk_8012C538::vfunc61() {
    Unk_800D991C* events = D_80127970;
    events->func_800D8A64(func_800E79BC()->names[0], 0x7B, 0);
    step = 0;
}

void Unk_8012C538::vfunc60() {
    Unk_80129F60::vfunc60();
    Unk_800D991C* events = D_80127970;
    events->func_800D8A64(func_800E79BC()->names[0], 0x7A, 0);
}

// Action 6: stops and reports the value (event 0x5B).
void Unk_8012C538::vfunc68() {
    step = 0;
    Unk_800D991C* events = D_80127970;
    events->func_800D8A64(func_800E79BC()->names[0], 0x5B, func_80135E84());
}

s32 Unk_8012C538::vfunc67() {
    step = 1;
    return 1;
}

s32 Unk_8012C538::vfunc27() {
    Unk_80129F60::vfunc27();
    return 0;
}

// Action 8: stops and reports the value (event 0x5C).
void Unk_8012C538::vfunc70() {
    step = 0;
    Unk_800D991C* events = D_80127970;
    events->func_800D8A64(func_800E79BC()->names[0], 0x5C, func_80135E84());
}

s32 Unk_8012C538::vfunc69() {
    step = -1;
    return 1;
}

INCLUDE_RODATA("src/seg3/tu_107570", D_8012C538);

#ifdef NON_MATCHING
// differs: matches; needs the base's and its own atlas names (_._12Unk_80129F60, _._12Unk_8012C538)
Unk_8012C538::~Unk_8012C538() {
}
#else
INCLUDE_ASM("src/seg3/tu_107570", func_8013F3D0);
#endif

#ifdef NON_MATCHING
// differs: matches; needs the vtable's atlas name (_vt.12Unk_8012C538)
Unk_8012C538::Unk_8012C538() {
}
#else
INCLUDE_ASM("src/seg3/tu_107570", func_8013F3F4);
#endif

void Unk_8012C538::vfunc24() {
    Unk_80129F60::vfunc24();
}

void Unk_8012C538::vfunc26(s32 dt) {
    Unk_80129F60::vfunc26(dt);
}

void Unk_8012C538::vfunc57() {
    Unk_80129F60::vfunc57();
}
