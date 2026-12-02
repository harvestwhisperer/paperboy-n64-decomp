#include "common.h"
#include "types/app.h"
#include "types/game.h"
#include "types/unk_8004b74c.h"
#include "types/unk_800B1E60.h"
#include "types/unk_800B46D8.h"
#include "types/unk_800B4860.h"
#include "types/unk_800B4A38.h"
#include "types/unk_800B6950.h"
#include "types/unk_800CC5A0.h"
#include "types/unk_800D991C.h"
#include "types/unk_801158A8.h"
#include "src/main/tu_4C370.h"
#include "src/main/tu_7FE0.h"
#include "src/main/tu_DD50.h"
#include "src/seg2/tu_8A2A0.h"
#include "src/seg2/tu_90C10.h"
#include "src/seg2/tu_94390.h"
#include "src/seg2/tu_94AA0.h"
#include "src/seg2/tu_97030.h"
#include "src/seg2/tu_98090.h"
#include "src/seg2/tu_9FDA0.h"
#include "src/seg2/tu_A2C70.h"
#include "src/seg2/tu_DBE20.h"

INCLUDE_RODATA("src/seg2/tu_8A2A0", D_800B1E20);

// Starts the start-up Controller Pak check ("MEMCARD.LDB"): the licence screen, "no
// controller", the front end, the game state 6, or the Controller Pak screen.
#ifdef NON_MATCHING
void Unk_800B1E60::vfunc3() {  // differs: levelName's address kept in a saved register
    char name[16];
    char levelName[8];
    GameSubContext* sub = D_8006AB10;

    Unk_800B1B40::vfunc3();
    names = new Unk_800CC5A0;
    ui = new Unk_800B6950;
    func_800DED84(ui);
    func_8000D2FC(levelName, D_80127330->levels[sub->unkE4]->name);
    func_8000D2C0(name, levelName);
    unk18 = new Unk_800D991C;
    func_800D9890(unk18);
    ldb = new Unk_800B4A38;
    func_800CFEC4(ldb, "UI", D_8006AB04->unk10 ? "MEMCARD.LDB" : "MEMCARD.LDF");
    char dbName[8];
    func_8000D270(dbName, "MEMCARD");
    func_8000D2FC(ldb->name, dbName);
    func_800DEB30(ui);
    ui->vfunc6();
    unk1C = new Unk_801158A8;
    func_80113A40(unk1C, 1, 1);
    func_800CFAE4(D_801274D0, 1);
    N64ControllerSystem* controllers = D_8006AB04->unk48->vfunc13();
#if defined(VERSION_PAL)
    if (!D_80127954->func_800E6510()) {
#else
    if (D_80127954->func_800E6510()) {
#endif
        func_800DCED4(D_80128010, "LIC0");
    } else if (controllers->count == 0) {
        func_800DCED4(D_80128010, "NC00");
    } else if (D_80127954->func_800E47AC()) {
        GameSubContext* s = D_8006AB10;
        s->func_80008C80(1);
        s->unk100 = 1;
    } else if (!D_80127954->func_800E6750()) {
        GameSubContext* s = D_8006AB10;
        s->func_80008C80(6);
        s->unk100 = 1;
    } else {
        func_800DCED4(D_80128010, "MCB0");
    }
    Unk_800B46D8_Color black;
    memset(&black, 0, 4);
    black.a = 0xFF;
    D_801272D0->func_800CAAAC(black);
    D_80076D20->func_8004B8E4();
}
#else
INCLUDE_ASM("src/seg2/tu_8A2A0", func_800C1EC0);
#endif

void Unk_800B1E60::vfunc6(s32 dt) {
    Unk_800B1B40::vfunc6(dt);
}

// Leaves for the front end (state 1), or state 6 / 5 when GameSubContext::unk5B4 / unk11C are
// clear.
void func_800C2194(Unk_800B1E60*) {
    GameSubContext* sub = D_8006AB10;
    GameSubContext* s = sub;
    sub->func_80008C80(1);
    if (sub->unk5B4 == 0) {
        sub->func_80008C80(6);
    }
    if (sub->unk11C == 0) {
        sub->func_80008C80(5);
    }
    s->unk100 = 1;
}

void Unk_800B1E60::vfunc5() {
}

void Unk_800B1E60::vfunc4() {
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

INCLUDE_RODATA("src/seg2/tu_8A2A0", D_800B1E60);

#ifdef NON_MATCHING
Unk_800B1E60::~Unk_800B1E60() {  // differs: waits for its name (_._12Unk_800B1E60) and the vtable's
}
#else
INCLUDE_ASM("src/seg2/tu_8A2A0", func_800C22C8);
#endif

#ifdef NON_MATCHING
Unk_800B1E60::Unk_800B1E60() {  // differs: waits for the vtable's name (_vt.12Unk_800B1E60)
    ui = NULL;
    ldb = NULL;
    unk18 = NULL;
    unk1C = NULL;
    names = NULL;
    func_800C04E8();
}
#else
INCLUDE_ASM("src/seg2/tu_8A2A0", func_800C22EC);
#endif
