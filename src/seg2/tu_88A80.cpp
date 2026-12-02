#include "common.h"
#include "types/app.h"
#include "types/game.h"
#include "types/unk_800B1C40.h"
#include "types/unk_800B4A38.h"
#include "types/unk_800B6950.h"
#include "types/unk_800CC5A0.h"
#include "types/unk_800D991C.h"
#include "types/unk_801158A8.h"
#include "src/main/tu_7FE0.h"
#include "src/seg2/tu_88A80.h"
#include "src/seg2/tu_94390.h"
#include "src/seg2/tu_98090.h"
#include "src/seg2/tu_9FDA0.h"
#include "src/seg2/tu_A2C70.h"
#include "src/seg2/tu_DBE20.h"
#include "src/seg3/tu_108B60.h"
#include "src/seg3/tu_F5C80.h"

INCLUDE_ASM("src/seg2/tu_88A80", func_800C06A0);

INCLUDE_RODATA("src/seg2/tu_88A80", D_800B1BC0);

INCLUDE_RODATA("src/seg2/tu_88A80", D_800B1BC4);

INCLUDE_RODATA("src/seg2/tu_88A80", D_800B1BCC);

INCLUDE_RODATA("src/seg2/tu_88A80", D_800B1BD0);

INCLUDE_RODATA("src/seg2/tu_88A80", D_800B1BDC);

INCLUDE_RODATA("src/seg2/tu_88A80", D_800B1BE8);

INCLUDE_RODATA("src/seg2/tu_88A80", D_800B1BF0);

INCLUDE_ASM("src/seg2/tu_88A80", func_800C0AAC);

// Draws a frame of the movie.
void Unk_800B1C40::vfunc5() {
    s32 ctx = D_8006AB04->unk48->unk78;
    func_80141484(movie, ctx, unk230);
    func_80130A4C(player, ctx);
    func_801309D4(player, ctx);
    func_801308E8(player, ctx);
}

void Unk_800B1C40::vfunc4() {
    func_800CFE9C(ldb);
    if (ldb != NULL) {
        func_800CFF94(ldb, 3);
    }
    if (unk18 != NULL) {
        func_800D9898(unk18, 3);
    }
    func_800DE930(ui);
    delete ui;
    func_80113FE0(unk1C);
    if (unk1C != NULL) {
        func_8011587C(unk1C, 3);
    }
    if (names != NULL) {
        func_800CC500(names, 3);
    }
    Unk_800B1B40::vfunc4();
}

INCLUDE_RODATA("src/seg2/tu_88A80", D_800B1BF8);

INCLUDE_RODATA("src/seg2/tu_88A80", D_800B1C00);

INCLUDE_RODATA("src/seg2/tu_88A80", D_800B1C08);

INCLUDE_RODATA("src/seg2/tu_88A80", D_800B1C10);

INCLUDE_RODATA("src/seg2/tu_88A80", D_800B1C18);

INCLUDE_ASM("src/seg2/tu_88A80", func_800C0F40);

INCLUDE_RODATA("src/seg2/tu_88A80", D_800B1C40);

INCLUDE_ASM("src/seg2/tu_88A80", func_800C1010);

INCLUDE_ASM("src/seg2/tu_88A80", func_800C1094);

s32 func_800C1110(void) {
    return D_801258E0;
}
