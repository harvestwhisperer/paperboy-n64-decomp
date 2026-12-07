#include "common.h"
#include "types/unk_80129F60.h"
#include "types/unk_800BC418.h"
#include "types/unk_800C6CA0.h"
#include "types/unk_800C87D8.h"
#include "types/unk_80001820.h"
#include "types/unk_801158A8.h"
#include "src/seg2/tu_DBE20.h"

INCLUDE_RODATA("src/seg3/tu_FE010", D_80129F40);

// Steps the value; when it moved (or `changed` is set) poses the model at that share of its
// animation 0x4D.
void Unk_80129F60::func_80135CE0() {
    if (step != 0 || changed) {
        func_80135EA0();
        Unk_80000FA0* anims = obj->obj->anims;
        s32 anim = ((Unk_800BC418*)obj)->data->func_800EB424(0x4D);
        s32 first = 0;
        if (anim >= first && anim < anims->func_80011864()) {
            u32 frames = anims->func_8001175C(anim);
            u32 frame = func_80135E84() / 100.0f * (frames - 1) * 33.0f;
            obj->obj->animEntity->flags |= 0x10000;
            obj->obj->animEntity->func_8001FD7C(anim, frame);
            obj->obj->animEntity->vfunc24(0);
            obj->obj->animEntity->flags &= ~0x10000;
        }
        changed = 0;
    }
}

u8 Unk_80129F60::func_80135E84() {
    return value;
}

void Unk_80129F60::func_80135E90(s8 v) {
    value = v;
    changed = 1;
}

void Unk_80129F60::func_80135EA0() {
    value += step;
    if (value < 0) {
        value = 0;
    }
    if (value > 100) {
        value = 100;
    }
}

void Unk_80129F60::vfunc62() {
}

void Unk_80129F60::vfunc61() {
    focused = 0;
}

void Unk_80129F60::vfunc60() {
    focused = 1;
    changed = 0;
    vfunc44(0xEC);
}

INCLUDE_RODATA("src/seg3/tu_FE010", D_80129F60);

#ifdef NON_MATCHING
// differs: matches; needs its atlas name (_._12Unk_80129F60)
Unk_80129F60::~Unk_80129F60() {
}
#else
INCLUDE_ASM("src/seg3/tu_FE010", func_80135F20);
#endif

#ifdef NON_MATCHING
// differs: matches; needs the vtable's atlas name (_vt.12Unk_80129F60)
Unk_80129F60::Unk_80129F60() {
    value = 50;
    step = 0;
    focused = 0;
}
#else
INCLUDE_ASM("src/seg3/tu_FE010", func_80135F44);
#endif

void Unk_80129F60::vfunc24() {
    Unk_800B7570::vfunc24();
}

void Unk_80129F60::vfunc26(s32 dt) {
    func_80135CE0();
    obj->vfunc3(dt);
}

void Unk_80129F60::vfunc57() {
    Unk_800B7570::vfunc57();
    obj->obj->animEntity->flags &= ~0x10000;
}

// Draws the item, then its caption: colour 5 and larger while focused.
s32 Unk_80129F60::vfunc27() {
    Unk_800B7570::vfunc27();
    Unk_800F1B78_Props* desc = props;
    Unk_801158A8* text = D_80129060;
    if (desc != NULL) {
        if (focused) {
            text->unkC = 1;
            text->unk14 = 5;
            text->scale = 1.1f;
        } else {
            text->unkC = 1;
            text->unk14 = 1;
            text->scale = 1.0f;
        }
        text->func_801156B4(desc->text, this, 3.0f, 1.5f, 1.5f);
    }
    return 0;
}

s8 Unk_80129F60::func_801360C4() {
    return step;
}

void Unk_80129F60::vfunc74() {
}

void Unk_80129F60::vfunc73() {
}

void Unk_80129F60::vfunc72() {
}

void Unk_80129F60::vfunc71() {
}

void Unk_80129F60::vfunc68() {
}

s32 Unk_80129F60::vfunc67() {
    return 1;
}

void Unk_80129F60::vfunc70() {
}

s32 Unk_80129F60::vfunc69() {
    return 1;
}

void Unk_80129F60::vfunc66() {
}

void Unk_80129F60::vfunc64() {
}

s32 Unk_80129F60::vfunc65() {
    return 1;
}

s32 Unk_80129F60::vfunc63() {
    return 1;
}

void Unk_80129F60::func_80136130(s8 s) {
    step = s;
}
