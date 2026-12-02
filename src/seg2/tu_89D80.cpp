#include "common.h"
#include "types/game.h"
#include "types/unk_800B1DD0.h"
#include "types/unk_800B4860.h"
#include "types/unk_800B4A38.h"
#include "types/unk_800B6950.h"
#include "types/unk_800CC5A0.h"
#include "types/unk_800D991C.h"
#include "types/unk_800E4044.h"
#include "types/unk_801158A8.h"
#include "src/main/tu_7FE0.h"
#include "src/main/tu_DD50.h"
#include "src/seg2/tu_89D80.h"
#include "src/seg2/tu_90C10.h"
#include "src/seg2/tu_94390.h"
#include "src/seg2/tu_94AA0.h"
#include "src/seg2/tu_97030.h"
#include "src/seg2/tu_98090.h"
#include "src/seg2/tu_9D0B0.h"
#include "src/seg2/tu_9FDA0.h"
#include "src/seg2/tu_A2C70.h"
#include "src/seg2/tu_A80B0.h"
#include "src/seg2/tu_AC370.h"
#include "src/seg2/tu_DBE20.h"

INCLUDE_RODATA("src/seg2/tu_89D80", D_800B1D70);

// Starts the front end: black background, the UI, "UI.LDB" (".LDF" from the development
// build's files), then the screen GameSubContext::unk178 names.
#ifdef NON_MATCHING
void Unk_800B1DD0::vfunc3() {  // differs: levelName's address kept in a saved register; ldb reloaded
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
    GameSubContext* sub = &D_8006AB04->unk54;
    func_8000D2FC(levelName, D_80127330->levels[sub->unkE4]->name);
    func_8000D2C0(name, levelName);
    D_80128010->unkB4 = 0;
    unk18 = new Unk_800D991C;
    func_800D9890(unk18);
    ldb = new Unk_800B4A38;
    func_800CFEC4(ldb, "UI", D_8006AB04->unk10 ? "UI.LDB" : "UI.LDF");
    char dbName[8];
    func_8000D270(dbName, "UI");
    func_8000D2FC(ldb->name, dbName);
    func_800D5884(D_80127700, 2.0f);
    func_800DECF0(ui);
    ui->vfunc6();
    unk24 = new Unk_800E4044;
    func_800E3F98(unk24);
    unk1C = new Unk_801158A8;
    func_80113A40(unk1C, 1, 3);
    func_800CFAE4(D_801274D0, 1);
    switch (sub->unk178) {
        case 2:
        case 3:
            D_801282B0->func_800E29B8();
            D_801282B0->func_800E207C();
            func_800DCED4(ui, "SBTY");
            break;
        case 6:
            func_800DCED4(ui, "LIC0");
            break;
        case 1:
            func_800DCED4(ui, "TOP");
            func_800D9700(0);
            break;
        case 7:
            func_800DCED4(ui, "GMWM");
            func_800D9700(0);
            break;
        case 5:
            func_800DCED4(ui, "LV1");
            func_800DE81C(ui, func_800CC3B8(D_80127310, D_8006AB10->unk110));
            func_800D9700(0);
            break;
        case 4:
            func_800DCED4(ui, "CRED");
            break;
#if defined(VERSION_PAL)
        case 8:
#endif
        default:
            D_80127954->func_800E5BB8();
            break;
    }
    func_800DF9C8(ui);
    if (D_8006AB10->unk5D8 == 0) {
        func_800D8890(sub->unk130);
        sub->unk5D8 = 1;
    } else {
        func_800D8890(sub->unk130);
    }
    func_800D962C(0);
    sub->func_80008938();
}
#else
INCLUDE_ASM("src/seg2/tu_89D80", func_800C19A0);
#endif

void Unk_800B1DD0::vfunc5() {
}

void Unk_800B1DD0::vfunc6(s32 dt) {
    Unk_800B1B40::vfunc6(dt);
}

void Unk_800B1DD0::vfunc4() {
    func_800D5884(D_80127700, 1.0f);
    func_800CFE9C(ldb);
    if (ldb != NULL) {
        func_800CFF94(ldb, 3);
    }
    if (unk18 != NULL) {
        func_800D9898(unk18, 3);
    }
    func_800E3F90(unk24);
    if (unk24 != NULL) {
        func_800E4018(unk24, 3);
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

// The stub lacks the vtable's 8-byte alignment.
__asm__(".pushsection .rodata\n    .align 3\n.popsection\n");
INCLUDE_RODATA("src/seg2/tu_89D80", D_800B1DD0);

#ifdef NON_MATCHING
Unk_800B1DD0::~Unk_800B1DD0() {  // differs: waits for its name (_._12Unk_800B1DD0) and the vtable's
}
#else
INCLUDE_ASM("src/seg2/tu_89D80", func_800C1E3C);
#endif

#ifdef NON_MATCHING
Unk_800B1DD0::Unk_800B1DD0() {  // differs: waits for the vtable's name (_vt.12Unk_800B1DD0)
    ui = NULL;
    ldb = NULL;
    unk18 = NULL;
    unk1C = NULL;
    names = NULL;
    unk24 = NULL;
    func_800C04E8();
}
#else
INCLUDE_ASM("src/seg2/tu_89D80", func_800C1E60);
#endif
