#include "common.h"
#include "PR/os.h"
#include "types/app.h"
#include "types/game.h"
#include "types/heap.h"
#include "types/unk_800B1B40.h"
#include "types/unk_800B1C40.h"
#include "types/unk_800B1CB0.h"
#include "types/unk_800B1D20.h"
#include "types/unk_800B1DD0.h"
#include "types/unk_800B1E60.h"
#include "types/unk_800B1EE8.h"
#include "types/unk_800BFF2C.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_7FE0.h"
#include "src/main/tu_8DA0.h"
#include "src/seg2/tu_86D20.h"
#include "src/seg2/tu_881A0.h"
#include "src/seg2/tu_88330.h"
#include "src/seg2/tu_885D0.h"
#include "src/seg2/tu_88A80.h"
#include "src/seg2/tu_89500.h"
#include "src/seg2/tu_89A50.h"
#include "src/seg2/tu_89D80.h"
#include "src/seg2/tu_8A2A0.h"
#include "src/seg2/tu_8A720.h"

static Unk_800BFF2C* D_801295E0;

void func_800BFF50(GameSubContext* self) {
    s32 state;
    s32 var_s0;
    N64ControllerSystem* controllers;
    Unk_800B1B40* child;
    Unk_80000B78* app;

    D_801295E0 = new Unk_800BFF2C;
    if (self->func_80008C68() == 7) {
        app = D_8006AB04->unk48;
        controllers = app->vfunc13();
        if (self->unkC == 0) {
            var_s0 = 0;
            if (func_800C02F4() == 0 && self->unk10 == 0) {
                var_s0 = (u32)controllers->count > 0U;
            }
            if (var_s0 != 0) {
#if defined(VERSION_PAL)
                if (osTvType != 1 && osTvType != 2) {
#else
                if (osTvType != 0) {
#endif
                    self->func_80008C80(1);
                    if (self->unk5B4 == 0) {
                        self->func_80008C80(6);
                    }
                    if (self->unk11C == 0) {
                        self->func_80008C80(5);
                    }
                } else {
                    self->unk8 = 1;
                }
            } else {
                self->unk8 = 1;
            }
        }
    }
    self->func_80008C58();
    D_800768F0.initHeap(D_8006AAE4);
    child = NULL;
    state = self->func_80008C74();
    switch (state) {
        case 5:
            child = new Unk_800B1CB0;
            break;
        case 4:
            child = new Unk_800B1D20;
            break;
        case 3:
            child = new Unk_800B1EE8;
            break;
        case 1:
            child = new Unk_800B1DD0;
            break;
        case 7:
            child = new Unk_800B1E60;
            break;
        case 6:
            child = new Unk_800B1C40;
            break;
    }
    D_8006AB10->func_800090BC();
    if (child != NULL) {
        child->state = state;
    }
    D_801295E0->child = child;
    D_801295E0->func_800BFE5C(self);
    if (child != NULL) {
        child->vfunc3();
    }
    func_800081A0((s32)D_80125894);
#if defined(VERSION_PAL)
    if (osTvType == 0) {
        osViSetYScale(0.833f);
    }
    osViBlack(0);
#endif
    D_801295E0->func_800BFE30();
    if (child != NULL) {
        child->vfunc4();
        delete child;
    }
    D_801295E0->func_800BFDC0();
    if (D_801295E0 != NULL) {
        func_800BFF00(D_801295E0, 3);
    }
}
