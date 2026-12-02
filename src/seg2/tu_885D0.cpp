#include "common.h"
#include "PR/os.h"
#include "segment_symbols.h"
#include "types/app.h"
#include "types/game.h"
#include "types/heap.h"
#include "types/unk_800B1B40.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_7FE0.h"
#include "src/seg2/tu_885D0.h"
#include "src/seg3/tu_F5430.h"
#include "src/seg3/tu_F5C80.h"
#include "src/seg3/tu_FC500.h"
#include "src/seg3/tu_108B60.h"
#include "src/seg3/tu_10A650.h"
#include "src/seg3/tu_10B520.h"
#include "src/seg3/tu_10FA40.h"

// Loads seg3 (cleared, then read from the ROM) and starts its subsystems.
void Unk_800B1B40::func_800C01F0() {
    u32 size = seg3_VRAM_END - D_80129690;
    memset(D_80129690, 0, size);
    osInvalDCache(D_80129690, size);
    osInvalICache(D_80129690, size);
    OSMesgQueue* mq = &D_8006AB04->unk14;
    osPiStartDma(&D_8006AB04->unk30, OS_MESG_PRI_NORMAL, OS_READ, (u32)seg3_ROM_START, D_80129690,
                 jam_ROM_START - seg3_ROM_START, mq);
    osRecvMesg(mq, NULL, OS_MESG_BLOCK);
    func_801468DC(D_8006AAE8);
    func_80147C64(D_8006AAE8);
    func_801427DC(D_8006AAE8);
    func_801417CC(D_8006AAE8);
    func_8013084C(D_8006AAE8);
    func_8013432C(D_8006AAE8);
    D_801258D4 = 1;
}

// Polls the controllers three times, 0.1 s apart; then whether controller 0 holds button
// 0x3000000C.
s32 func_800C02F4(void) {
    s32 i = 0;
    N64ControllerSystem* controllers = D_8006AB04->unk48->vfunc13();
    while (i < 3) {
        u32 start = OS_CYCLES_TO_USEC(osGetTime());
        while ((u32)OS_CYCLES_TO_USEC(osGetTime()) - start <= 99999) {
        }
        controllers->poll(100000);
        i++;
    }
    ControllerDevice* pad = controllers->entries[0];
    s32 held;
    if (pad != NULL) {
        controllers->poll(0);
        held = pad->getButtonState(0x3000000C) != 0;
    } else {
        held = 0;
    }
    return held;
}

void Unk_800B1B40::vfunc6(s32 dt) {
}

void Unk_800B1B40::vfunc5() {
}

// Makes seg3's memory a heap (D_801258DC) while seg3 is not loaded.
void Unk_800B1B40::func_800C0444() {
    D_801258DC = D_800768F0.bind((jam_ROM_START - seg3_ROM_START) & ~3, (u8*)D_80129690, 3);
    D_801258D8 = 1;
}

void Unk_800B1B40::func_800C04A0() {
    D_800768F0.free(D_801258DC);
    D_801258DC = 0;
    D_801258D8 = 0;
}

void Unk_800B1B40::func_800C04DC() {
    D_801258D4 = 0;
}

// Gives seg3's memory to the overlay or to the heap, as the state needs.
void Unk_800B1B40::func_800C04E8() {
    if (D_801258D8 != 0 && vfunc1()) {
        func_800C04A0();
    }
    if (D_801258D4 != 0 && !vfunc1()) {
        func_800C04DC();
    }
    if (D_801258D4 == 0 && vfunc1()) {
        func_800C01F0();
    }
    if (D_801258D8 == 0 && !vfunc1()) {
        func_800C0444();
    }
}

void Unk_800B1B40::vfunc4() {
    unk4 = 1;
}

void Unk_800B1B40::vfunc3() {
    unk0 = 1;
}

INCLUDE_RODATA("src/seg2/tu_885D0", D_800B1B40);

#ifdef NON_MATCHING
Unk_800B1B40::~Unk_800B1B40() {  // differs: waits for the vtable's name (_vt.12Unk_800B1B40)
    D_801258D0 = NULL;
}
#else
INCLUDE_ASM("src/seg2/tu_885D0", func_800C05F0);
#endif

#ifdef NON_MATCHING
Unk_800B1B40::Unk_800B1B40() {  // differs: waits for the vtable's name
    unk0 = 0;
    unk4 = 0;
    D_801258D0 = this;
}
#else
INCLUDE_ASM("src/seg2/tu_885D0", func_800C0628);
#endif

s32 Unk_800B1B40::vfunc8() {
    return 0;
}

s32 Unk_800B1B40::vfunc7() {
    return 0;
}

Unk_800B1B40* func_800C065C(void) {
    return D_801258D0;
}

s32 func_800C066C(void) {
    return D_801258D4;
}

s32 func_800C067C(void) {
    return D_801258D4;
}

s32 Unk_800B1B40::vfunc1() {
    return 1;
}
