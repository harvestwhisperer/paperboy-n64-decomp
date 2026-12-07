#include "common.h"
#include "types/unk_800CFBA0.h"
#include "types/game.h"
#include "types/unk_800B1D20.h"
#include "types/unk_800B4860.h"
#include "types/unk_800B4A38.h"
#include "types/unk_800B6950.h"
#include "types/unk_800CC5A0.h"
#include "types/unk_800D991C.h"
#include "types/unk_801158A8.h"
#include "src/main/tu_7FE0.h"
#include "src/main/tu_DD50.h"
#include "src/seg2/tu_89A50.h"
#include "src/seg2/tu_94390.h"
#include "src/seg2/tu_94AA0.h"
#include "src/seg2/tu_97030.h"
#include "src/seg2/tu_98090.h"
#include "src/seg2/tu_9FDA0.h"
#include "src/seg2/tu_A2C70.h"
#include "src/seg2/tu_A80B0.h"
#include "src/seg2/tu_DBE20.h"

// Starts the pre-game screen: the UI, the level's name, "PREGAME.LDB", screen "NEIG".
#ifdef NON_MATCHING
void Unk_800B1D20::vfunc3() {  // differs: keeps levelName's address in $s0 (the ROM recomputes it)
    char name[16];
    char levelName[8];
    char dbName[8];

    Unk_800B1B40::vfunc3();
    names = new Unk_800CC5A0;
    ui = new Unk_800B6950;
    ui->func_800DED84();
    ui->func_800DF9C8();
    Unk_800CDEF0* level = D_80127330->levels[D_8006AB04->unk54.unkE4];
    func_8000D2FC(levelName, level->name);
    func_8000D2C0(name, levelName);
    strcpy(D_8006AB10->unk17C, name);
    unk18 = new Unk_800D991C;
    unk18->func_800D9890();
    ldb = new Unk_800B4A38;
    ldb->func_800CFEC4("UI", "PREGAME.LDB");
    func_8000D270(dbName, "PREGAME");
    func_8000D2FC(ldb->name, dbName);
    ui->func_800DEA98();
    ui->vfunc6();
    unk1C = new Unk_801158A8;
    func_80113A40(unk1C, 1, 3);
    Unk_800E3F40* obj = D_801282B0;
    if (level->unk24 == 0) {
        obj->func_800E2AC0();
        obj->func_800E207C();
    }
    D_801274D0->func_800CFAE4(1);
    ui->func_800DCED4("NEIG");
    ui->unk70 = 1;
    ui->func_800DF9C8();
}
#else
INCLUDE_ASM("src/seg2/tu_89A50", func_800C1670);
#endif

void Unk_800B1D20::vfunc5() {
}

void Unk_800B1D20::vfunc6(s32 dt) {
    Unk_800B1B40::vfunc6(dt);
}

void Unk_800B1D20::vfunc4() {
    ldb->func_800CFE9C();
    delete ldb;
    if (unk18 != NULL) {
        func_800D9898(unk18, 3);
    }
    ui->func_800DE930();
    delete ui;
    func_80113FE0(unk1C);
    if (unk1C != NULL) {
        func_8011587C(unk1C, 3);
    }
    delete names;
    Unk_800B1B40::vfunc4();
}

INCLUDE_RODATA("src/seg2/tu_89A50", _vt.12Unk_800B1D20);

Unk_800B1D20::~Unk_800B1D20() {
}

Unk_800B1D20::Unk_800B1D20() {
    ui = NULL;
    ldb = NULL;
    unk18 = NULL;
    unk1C = NULL;
    names = NULL;
    func_800C04E8();
}
