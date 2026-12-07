#include "common.h"
#include "types/unk_8012A7B8.h"
#include "types/unk_800BC580.h"
#include "types/unk_800C87D8.h"
#include "types/unk_800CC5A0.h"
#include "types/unk_800D991C.h"
#include "types/unk_801158A8.h"
#include "types/unk_80002C58.h"
#include "types/gol_model_entity.h"
#include "types/sfx.h"
#include "src/main/tu_4D370.h"
#include "src/seg2/tu_94390.h"
#include "src/seg2/tu_9FDA0.h"
#include "src/seg2/tu_DBE20.h"

INCLUDE_RODATA("src/seg3/tu_FF430", D_8012A780);

// The "SDSE" and "SDM" sliders stand on the skeleton root of "SDRD" ("SDM" also draws "BACK"
// there); then the slider's own drawing.
#ifdef NON_MATCHING
// differs: s0/s1 swapped (the properties pointer, the flag)
s32 Unk_8012A7B8::vfunc27() {
    Vec3f pos;
    Mat3f rot;
    Vec3f offset;
    Vec3f root;

    memset(&pos, 0, sizeof(pos));
    memset(&offset, 0, sizeof(offset));
    s32 sound = FALSE;
    Unk_800F1B78_Props* desc = props;
    if (strcmp(desc->names[0], "SDSE") == 0) {
        sound = TRUE;
    } else if (strcmp(desc->names[0], "SDM") == 0) {
        sound = TRUE;
    }
    if (sound) {
        Unk_800B8BC8* anchor = D_80127310->func_800CC3B8("SDRD");
        if (strcmp(desc->names[0], "SDM") == 0) {
            Unk_801158A8* text = D_80129060;
            text->scale = 1.2f;
            text->unk14 = 1;
            text->func_801156B4("BACK", anchor, -1.0f, -5.3f, 4.0f);
        }
        anchor->obj->obj->getSkeletonPos(&root);
        anchor->obj->obj->getRotation(&rot);
        pos.x = offset.x * rot.m[0][0];
        pos.y = offset.x * rot.m[0][1];
        pos.z = offset.x * rot.m[0][2];
        pos.x += offset.y * rot.m[1][0];
        pos.y += offset.y * rot.m[1][1];
        pos.z += offset.y * rot.m[1][2];
        pos.x += offset.z * rot.m[2][0];
        pos.y += offset.z * rot.m[2][1];
        pos.z += offset.z * rot.m[2][2];
        f32 scale = anchor->obj->obj->model->unk40;
        pos.x += root.x * scale;
        pos.y += root.y * scale;
        pos.z = pos.z + root.z * scale + 0.1f;
        vfunc32(&pos, 0);
        obj->obj->entity->vfunc19(&rot);
    }
    Unk_80129F60::vfunc27();
    return 0;
}
#else
INCLUDE_ASM("src/seg3/tu_FF430", func_80137100);
INCLUDE_RODATA("src/seg3/tu_FF430", D_8012A790);
INCLUDE_RODATA("src/seg3/tu_FF430", D_8012A794);
INCLUDE_RODATA("src/seg3/tu_FF430", D_8012A79C);
INCLUDE_RODATA("src/seg3/tu_FF430", D_8012A7A4);
INCLUDE_RODATA("src/seg3/tu_FF430", D_8012A7A8);
INCLUDE_RODATA("src/seg3/tu_FF430", D_8012A7AC);
INCLUDE_RODATA("src/seg3/tu_FF430", D_8012A7B0);
#endif

void Unk_8012A7B8::vfunc61() {
    Unk_800D991C* events = D_80127970;
    focused = 0;
    events->func_800D8A64(func_800E79BC()->names[0], 0x7B, 0);
    step = 0;
}

void Unk_8012A7B8::vfunc60() {
    Unk_80129F60::vfunc60();
    Unk_800D991C* events = D_80127970;
    events->func_800D8A64(func_800E79BC()->names[0], 0x7A, 0);
}

void Unk_8012A7B8::vfunc64() {
    step = 0;
    D_80076D50->func_8004CE60();
}

s32 Unk_8012A7B8::vfunc63() {
    step = 1;
    return 1;
}

void Unk_8012A7B8::vfunc66() {
    step = 0;
    D_80076D50->func_8004CE60();
}

s32 Unk_8012A7B8::vfunc69() {
    step = 0;
    D_80076D50->func_8004CE60();
    return 1;
}

s32 Unk_8012A7B8::vfunc67() {
    step = 0;
    D_80076D50->func_8004CE60();
    return 1;
}

s32 Unk_8012A7B8::vfunc65() {
    step = -1;
    return 1;
}

INCLUDE_RODATA("src/seg3/tu_FF430", D_8012A7B8);

#ifdef NON_MATCHING
// differs: matches; needs the base's and its own atlas names (_._12Unk_80129F60, _._12Unk_8012A7B8)
Unk_8012A7B8::~Unk_8012A7B8() {
}
#else
INCLUDE_ASM("src/seg3/tu_FF430", func_801374B0);
#endif

#ifdef NON_MATCHING
// differs: matches; needs the vtable's atlas name (_vt.12Unk_8012A7B8)
Unk_8012A7B8::Unk_8012A7B8() {
}
#else
INCLUDE_ASM("src/seg3/tu_FF430", func_801374D4);
#endif

void Unk_8012A7B8::vfunc24() {
    Unk_80129F60::vfunc24();
}

// Reports the value while it moves (event 0x5E down, 0x5D up).
void Unk_8012A7B8::vfunc26(s32 dt) {
    Unk_80129F60::vfunc26(dt);
    if (step == -1) {
        Unk_800D991C* events = D_80127970;
        events->func_800D8A64(func_800E79BC()->names[0], 0x5E, func_80135E84());
    } else if (step == 1) {
        Unk_800D991C* events = D_80127970;
        events->func_800D8A64(func_800E79BC()->names[0], 0x5D, func_80135E84());
    }
}

void Unk_8012A7B8::vfunc57() {
    Unk_80129F60::vfunc57();
}
