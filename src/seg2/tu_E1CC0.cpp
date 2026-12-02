#include "common.h"
#include "types/unk_800BC810.h"
#include "types/unk_800CAA20.h"
#include "types/unk_8011AFC4.h"
#include "types/unk_801282B0.h"
#include "types/gol_model_entity.h"
#include "types/render/gol_render_device.h"
#include "types/game.h"
#include "types/app.h"
#include "src/main/tu_7FE0.h"
#include "src/seg2/tu_A80B0.h"
#include "src/seg2/tu_CA860.h"

INCLUDE_RODATA("src/seg2/tu_E1CC0", D_800BC7D0);

INCLUDE_ASM("src/seg2/tu_E1CC0", func_801198E0);

INCLUDE_RODATA("src/seg2/tu_E1CC0", D_800BC810);

s32 Unk_800BC810::vfunc4() {
    Unk_800BC6D0::vfunc4();
    if (unk1C != 0 && unk0 != 0) {
        if (record->unk0 == 0x28) {
            if (enabled != 0) {
                ((Unk_800CAA20*)unk0)->model->vfunc8((GolRenderDevice*)D_8006AB04->unk48->unk78);
            }
        } else {
            s32 show = FALSE;
            // Unk_80128FD8 0x94, bit 4
            if (D_801282B0->unk60 != 0 && enabled != 0) {
                s32 bit = (*(u32*)((u8*)D_80128FD8 + 0x94) >> 4) & 1;
                show = bit == 0;
            }
            if (show) {
                ((Unk_800CAA20*)unk0)->model->vfunc8((GolRenderDevice*)D_8006AB04->unk48->unk78);
            }
        }
    }
    return 0;
}

void Unk_800BC810::vfunc8() {
    enabled = 0;
}

void Unk_800BC810::vfunc7() {
    enabled = 1;
    switch (record->unk0) {
        case 0x27:
            break;
        case 0x28:
            if (unk1C != 0 && unk0 != 0) {
                GolModelEntity* model = ((Unk_800CAA20*)unk0)->model;
                model->halfExtent = -1.0f;
                model->scale = 1.0f;
            }
            break;
    }
}

void Unk_800BC810::vfunc12() {
    Unk_800BC6D0::vfunc12();
}

void Unk_800BC810::vfunc11(Unk_800CAA20* handle) {
    Unk_800BC6D0::vfunc11(handle);
}

void Unk_800BC810::vfunc10() {
    Unk_800BC6D0::vfunc10();
}

void Unk_800BC810::vfunc9() {
    Unk_800BC6D0::vfunc9();
}

void Unk_800BC810::vfunc2() {
    Unk_800BC6D0::vfunc2();
}

void Unk_800BC810::vfunc6(s32 type, Unk_800BC6D0_Owner* owner, Unk_8011AFC4* record) {
    Unk_800BC6D0::vfunc6(type, owner, record);
    enabled = 0;
}

#ifdef NON_MATCHING
// differs: rename pending (_._12Unk_800BC810, _vt.12Unk_800BC810)
Unk_800BC810::~Unk_800BC810() {
}
#else
INCLUDE_ASM("src/seg2/tu_E1CC0", func_80119FF0);
#endif

#ifdef NON_MATCHING
// differs: rename pending (_vt.12Unk_800BC810)
Unk_800BC810::Unk_800BC810() {
}
#else
INCLUDE_ASM("src/seg2/tu_E1CC0", func_8011A014);
#endif
