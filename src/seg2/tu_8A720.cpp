#include "common.h"
#include "types/game.h"
#include "types/unk_800B1EE8.h"
#include "types/unk_800B46D8.h"
#include "types/unk_800B4860.h"
#include "types/unk_800B4A38.h"
#include "types/unk_800B6950.h"
#include "types/unk_800CC5A0.h"
#include "types/unk_800CEBB4.h"
#include "types/unk_800D991C.h"
#include "types/unk_801158A8.h"
#include "types/unk_801198C8.h"
#include "src/main/tu_7FE0.h"
#include "src/main/tu_DD50.h"
#include "src/seg2/tu_8A720.h"
#include "src/seg2/tu_90C10.h"
#include "src/seg2/tu_94390.h"
#include "src/seg2/tu_94AA0.h"
#include "src/seg2/tu_96EA0.h"
#include "src/seg2/tu_97030.h"
#include "src/seg2/tu_98090.h"
#include "src/seg2/tu_9FDA0.h"
#include "src/seg2/tu_A2C70.h"
#include "src/seg2/tu_DBE20.h"
#include "src/seg2/tu_E1810.h"

// Starts the paper screen: "PAPER.LDB", then the level's `LEVELS\<name>.LDB` ("STBASIC").
#ifdef NON_MATCHING
void Unk_800B1EE8::vfunc3() {  // differs: one more saved register (the stack addresses are kept differently); D_801272D0 loaded early
    char path[0x400];
    char name[16];
    char levelName[8];
    Unk_800B46D8_Color black;

    Unk_800B1B40::vfunc3();
    black.r = 0;
    black.g = 0;
    black.b = 0;
    black.a = 0xFF;
    D_801272D0->func_800CAAAC(black);
    names = new Unk_800CC5A0;
    ui = new Unk_800B6950;
    func_800DED84(ui);
    func_800DF9C8(ui);
    func_8000D2FC(levelName, D_80127330->levels[D_8006AB04->unk54.unkE4]->name);
    func_8000D2C0(name, levelName);
    strcpy(D_8006AB10->unk17C, name);
    unk18 = new Unk_800D991C;
    func_800D9890(unk18);
    ldb = new Unk_800B4A38;
    func_800CFEC4(ldb, "UI", "PAPER.LDB");
    char dbName[8];
    func_8000D270(dbName, "PAPER");
    func_8000D2FC(ldb->name, dbName);
    func_800DEA00(ui);
    ui->vfunc6();
    unk1C = new Unk_801158A8;
    func_80113A40(unk1C, 1, 5);
    unk24 = new Unk_800CEBB4;
    strcpy(path, "LEVELS\\");
    strcat(path, ((Unk_800DA834*)D_80127950)->unkC4);
    strcat(path, ".LDB");
    func_800CEB44(unk24, path, "STBASIC");
    D_80129570->func_801197B8();
    func_800CFAE4(D_801274D0, 1);
    func_800DCED4(D_80128010, "SPNP");
    func_800DF9C8(ui);
}
#else
INCLUDE_ASM("src/seg2/tu_8A720", func_800C2340);
INCLUDE_RODATA("src/seg2/tu_8A720", D_800B1EC8);
INCLUDE_RODATA("src/seg2/tu_8A720", D_800B1ED0);
INCLUDE_RODATA("src/seg2/tu_8A720", D_800B1ED8);
INCLUDE_RODATA("src/seg2/tu_8A720", D_800B1EE0);
#endif

void Unk_800B1EE8::vfunc5() {
}

void Unk_800B1EE8::vfunc6(s32 dt) {
    Unk_800B1B40::vfunc6(dt);
}

void Unk_800B1EE8::vfunc4() {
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
    func_800CEB28(unk24);
    if (unk24 != NULL) {
        func_800CEB88(unk24, 3);
    }
    Unk_800B1B40::vfunc4();
}

INCLUDE_RODATA("src/seg2/tu_8A720", D_800B1EE8);

#ifdef NON_MATCHING
Unk_800B1EE8::~Unk_800B1EE8() {  // differs: waits for its name (_._12Unk_800B1EE8) and the vtable's
}
#else
INCLUDE_ASM("src/seg2/tu_8A720", func_800C26B0);
#endif

#ifdef NON_MATCHING
Unk_800B1EE8::Unk_800B1EE8() {  // differs: waits for the vtable's name (_vt.12Unk_800B1EE8)
    ui = NULL;
    ldb = NULL;
    unk18 = NULL;
    unk1C = NULL;
    names = NULL;
    unk24 = NULL;
    func_800C04E8();
}
#else
INCLUDE_ASM("src/seg2/tu_8A720", func_800C26D4);
#endif
