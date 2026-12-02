#include "common.h"
#include "types/game.h"
#include "types/unk_800B1938.h"
#include "types/unk_800B1CB0.h"
#include "types/unk_800B46D8.h"
#include "types/unk_800B4860.h"
#include "types/unk_800B4A38.h"
#include "types/unk_800B6950.h"
#include "types/unk_800CC5A0.h"
#include "types/unk_800D991C.h"
#include "types/unk_800EADD0.h"
#include "types/unk_801158A8.h"
#include "src/main/tu_7FE0.h"
#include "src/main/tu_DD50.h"
#include "src/seg2/tu_86D20.h"
#include "src/seg2/tu_89500.h"
#include "src/seg2/tu_90C10.h"
#include "src/seg2/tu_94390.h"
#include "src/seg2/tu_94AA0.h"
#include "src/seg2/tu_98090.h"
#include "src/seg2/tu_9D0B0.h"
#include "src/seg2/tu_9FDA0.h"
#include "src/seg2/tu_A2C70.h"
#include "src/seg2/tu_A80B0.h"
#include "src/seg2/tu_B2220.h"
#include "src/seg2/tu_BFF50.h"
#include "src/seg2/tu_DBE20.h"

INCLUDE_RODATA("src/seg2/tu_89500", D_800B1C90);

// Starts a level: the UI, "MT.LDB" (".LDF" from the development build's files), the level's
// background colour.
#ifdef NON_MATCHING
void Unk_800B1CB0::vfunc3() {  // differs: levelName's address not kept in a saved register (the ROM keeps it)
    char levelName[8];
    char name[16];

    Unk_800B1B40::vfunc3();
    names = new Unk_800CC5A0;
    ui = new Unk_800B6950;
    func_800DED84(ui);
    GameContext* game = D_8006AB04;
    Unk_800B4860* table = D_80127330;
    GameSubContext* sub = &game->unk54;
    Unk_800CDEF0* level = table->levels[sub->unkE4];
    func_8000D2FC(levelName, level->name);
    func_8000D2C0(name, levelName);
    strcpy(game->unk54.unk17C, name);
    func_800D5884(D_80127700, 1.0f);
    unk18 = new Unk_800D991C;
    func_800D9890(unk18);
    ldb = new Unk_800B4A38;
    func_800CFEC4(ldb, "UI", D_8006AB04->unk10 ? "MT.LDB" : "MT.LDF");
    char dbName[8];
    func_8000D270(dbName, "MT");
    func_8000D2FC(ldb->name, dbName);
    func_800DEC5C(ui);
    ui->vfunc6();
    unk1C = new Unk_801158A8;
    func_80113A40(unk1C, 0, 1);
    func_800DE6AC(ui, 0);
    ((Unk_800DA834*)D_80127950)->unk84 = 0;
    if (sub->pad12C != 0) {
        strcpy(sub->unk110, "LV1");
        sub->pad12C = 0;
    }
    s32 kind = level->unk24;
    s32 index = sub->unkE4;
    if (kind == 2 || kind == 4) {
        D_801282B0->func_800E3BCC(kind);
    } else if (index == 0x18) {
        D_801282B0->func_800E3824(kind);
    }
    ui->unk74 = 1;
    D_801282B0->func_800E1BDC();
    if (sub->unk168 == 0 && sub->unk164 == 0 && index == 0) {
        unk24 = new Unk_800EADD0;
        func_800EAD84(unk24, 0);
    }
    sub->unk5DC = (u32)level;
    func_800F95D4(func_800CC3B8(D_80127310, "BG"), &level->unk44, 4);
    D_801272D0->func_800CAAAC(*(Unk_800B46D8_Color*)&level->unk44);
    table->func_800CD188();
    sub->unk5F0 = 0;
    D_80125894->unk88 = 1;
}
#else
INCLUDE_ASM("src/seg2/tu_89500", func_800C1120);
#endif

void Unk_800B1CB0::vfunc4() {
    func_800D5884(D_80127700, 1.0f);
    if (D_8006AB10->unk5F0 == 0) {
        Unk_800B4860* table = D_80127330;
        table->func_800CD03C();
        table->func_800CCF0C(table->unk68 + table->func_800CD780());
        table->func_800CD58C();
        table->func_800CD278();
    }
    if (unk24 != NULL) {
        func_800EAD7C(unk24);
        if (unk24 != NULL) {
            func_800EADA4(unk24, 3);
        }
    }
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

void Unk_800B1CB0::vfunc5() {
}

void Unk_800B1CB0::vfunc6(s32 dt) {
    Unk_800B1B40::vfunc6(dt);
    if (unk24 != NULL) {
        func_800E9E40(unk24, dt);
    }
}

INCLUDE_RODATA("src/seg2/tu_89500", D_800B1CB0);

#ifdef NON_MATCHING
Unk_800B1CB0::~Unk_800B1CB0() {  // differs: waits for its name (_._12Unk_800B1CB0) and the vtable's
}
#else
INCLUDE_ASM("src/seg2/tu_89500", func_800C15D4);
#endif

#ifdef NON_MATCHING
Unk_800B1CB0::Unk_800B1CB0() {  // differs: waits for the vtable's name (_vt.12Unk_800B1CB0)
    ui = NULL;
    ldb = NULL;
    unk18 = NULL;
    unk1C = NULL;
    names = NULL;
    unk24 = NULL;
    func_800C04E8();
}
#else
INCLUDE_ASM("src/seg2/tu_89500", func_800C15F8);
#endif

s32 Unk_800B1CB0::vfunc8() {
    return 1;
}

s32 Unk_800B1CB0::vfunc7() {
    return 1;
}

s32 Unk_800B1CB0::vfunc1() {
    return 0;
}

#if defined(VERSION_PAL)
INCLUDE_ASM("src/seg2/tu_89500", func_pal_800C1794);
#endif
