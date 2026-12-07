#include "common.h"
#include "types/app.h"
#include "types/game.h"
#include "types/unk_800B1C40.h"
#include "types/unk_800B4A38.h"
#include "types/unk_800B6950.h"
#include "types/unk_800CC5A0.h"
#include "types/unk_800D991C.h"
#include "types/unk_801158A8.h"
#include "types/unk_801299F0.h"
#include "src/main/tu_7FE0.h"
#include "src/main/tu_4C370.h"
#include "types/unk_8004b74c.h"
#include "src/seg2/tu_88A80.h"
#include "src/seg2/tu_94390.h"
#include "src/seg2/tu_98090.h"
#include "src/seg2/tu_9FDA0.h"
#include "src/seg2/tu_A2C70.h"
#include "src/seg2/tu_DBE20.h"
#include "src/seg3/tu_108B60.h"
#include "types/unk_8012CB00.h"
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
    movie->func_80141484((GolRenderDevice*)ctx, unk230);
    player->func_80130A4C((GolRenderDevice*)ctx);
    player->func_801309D4((GolRenderDevice*)ctx);
    player->func_801308E8((GolRenderDevice*)ctx);
}

void Unk_800B1C40::vfunc4() {
    ldb->func_800CFE9C();
    delete ldb;
    delete unk18;
    ui->func_800DE930();
    delete ui;
    func_80113FE0(unk1C);
    delete unk1C;
    delete names;
    Unk_800B1B40::vfunc4();
}

// Starts the music of the ending cinemas ("FTONE".."GAMEEND": tracks 0x20..0x23).
void Unk_800B1C40::func_800C0F40() {
    GameSubContext* sub = D_8006AB10;
    s32 found = FALSE;
    char* name = strupr(sub->unk1B0);

    if (strcmp(name, "FTONE") == 0) {
        sub->unkF0 = 0x20;
        found = TRUE;
    } else if (strcmp(name, "FTTWO") == 0) {
        sub->unkF0 = 0x21;
        found = TRUE;
    } else if (strcmp(name, "FTTHREE") == 0) {
        sub->unkF0 = 0x22;
        found = TRUE;
    } else if (strcmp(name, "GAMEEND") == 0) {
        sub->unkF0 = 0x23;
        found = TRUE;
    }
    if (found) {
        D_80076D20->func_8004B928(sub->unkF0, 0);
    }
}

INCLUDE_RODATA("src/seg2/tu_88A80", D_800B1C18);

INCLUDE_RODATA("src/seg2/tu_88A80", _vt.12Unk_800B1C40);

INCLUDE_ASM("src/seg2/tu_88A80", _._12Unk_800B1C40);

INCLUDE_ASM("src/seg2/tu_88A80", __12Unk_800B1C40);

s32 func_800C1110(void) {
    return D_801258E0;
}
