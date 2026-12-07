#include "common.h"
#include "types/unk_800B7B50.h"
#include "types/unk_800BC418.h"
#include "types/unk_800C6CA0.h"
#include "types/unk_800C87D8.h"
#include "types/unk_80001820.h"
#include "types/unk_80002C58.h"
#include "types/gol_model_entity.h"
#include "types/game.h"
#include "src/main/tu_DD50.h"
#include "src/seg2/tu_967F0.h"
#include "src/seg2/tu_9FDA0.h"
#include "src/seg2/tu_B3770.h"
#include "src/seg2/tu_DBE20.h"

INCLUDE_RODATA("src/seg2/tu_B1680", D_800B7B20);

#ifdef NON_MATCHING
// differs: s0/s1 swapped (the text drawer, the description)
// Places the item on the skeleton root of its object 9, draws it, then its caption.
s32 Unk_800B7B50::vfunc27() {
    Unk_800B7570* anchor = func_800E7650(9);
    if (anchor != NULL) {
        Vec3f pos;
        Mat3f rot;
        Vec3f offset;
        Vec3f root;
        f32 scale;

        memset(&pos, 0, sizeof(pos));
        memset(&offset, 0, sizeof(offset));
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
        scale = anchor->obj->obj->model->unk40;
        pos.x += root.x * scale;
        pos.y += root.y * scale;
        pos.z = pos.z + root.z * scale + 0.1f;
        vfunc32(&pos, 0);
        obj->obj->entity->vfunc19(&rot);
    }
    Unk_800B7570::vfunc27();
    Unk_800B7B50_Desc* desc;
    Unk_801158A8* text = D_80129060;
    desc = (Unk_800B7B50_Desc*)props;
    text->unkC = 1;
    if (desc != NULL) {
        char shape[8];
        func_8000D2C0(shape, this->desc);
        if (strcmp(shape, "EOVAL") == 0) {
            text->unk14 = 5;
            text->unk8 = 1.6f;
            func_800E7730(desc->text, 1.6f);
            text->unk10 = 0;
        } else {
            char* caption = desc->text;
            if (caption != NULL) {
                text->unk14 = 1;
                text->func_801156B4(caption, this, 0.0f, 0.0f, 1.5f);
            }
            text->unk10 = 0;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("src/seg2/tu_B1680", func_800E92A0);
#endif

// Blends the animated entity into animation `anim`.
static inline void blendTo(Unk_80001820* e, u16 anim) {
    e->blendAnim = anim;
    e->flags &= ~0x4E0000;
    e->flags |= 0x100000;
    e->flags |= 0x400000;
}

#ifdef NON_MATCHING
// differs: s0/s1 swapped (this, the flag)
// The boy's or the girl's animation for the "BY", "SBBY" and "BYWV" items.
void Unk_800B7B50::func_800E94E8() {
    s32 character = FALSE;
    if (strcmp("BY", (const char*)func_800E79BC()) == 0) {
        character = TRUE;
    } else if (strcmp("SBBY", (const char*)func_800E79BC()) == 0) {
        character = TRUE;
    } else if (strcmp("BYWV", (const char*)func_800E79BC()) == 0) {
        character = TRUE;
    }
    if (character) {
        Unk_800BC418* model = (Unk_800BC418*)obj;
        if (D_801274A0->unk18 == 0) {
            obj->obj->animEntity->func_8001FEB8((u8)((Unk_800EB46C*)model->data)->func_800EB424(0xBD));
            u8 anim = ((Unk_800EB46C*)((Unk_800BC418*)obj)->data)->func_800EB424(0xBD);
            blendTo(obj->obj->animEntity, anim);
        } else {
            obj->obj->animEntity->func_8001FEB8((u8)((Unk_800EB46C*)model->data)->func_800EB424(0xBF));
            u8 anim = ((Unk_800EB46C*)((Unk_800BC418*)obj)->data)->func_800EB424(0xBF);
            blendTo(obj->obj->animEntity, anim);
        }
    }
}
#else
INCLUDE_ASM("src/seg2/tu_B1680", func_800E94E8);
#endif

void Unk_800B7B50::vfunc62() {
    s32 anim = (u8)((Unk_800EB46C*)((Unk_800BC418*)obj)->data)->func_800EB424(0xB7);
    if (anim != 0xFF) {
        obj->obj->animEntity->func_8001FEB8(anim);
    }
    anim = (u8)((Unk_800EB46C*)((Unk_800BC418*)obj)->data)->func_800EB424(0x4D);
    if (anim != 0xFF) {
        blendTo(obj->obj->animEntity, anim);
    }
    Unk_800D991C* events = D_80127970;
    events->func_800D8A64((const char*)func_800E79BC(), 0x58, 0);
}

void Unk_800B7B50::vfunc61() {
    Unk_800D991C* events = D_80127970;
    events->func_800D8A64((const char*)func_800E79BC(), 0x7B, 0);
}

void Unk_800B7B50::vfunc60() {
    Unk_800D991C* events = D_80127970;
    events->func_800D8A64((const char*)func_800E79BC(), 0x7A, 0);
}

INCLUDE_RODATA("src/seg2/tu_B1680", D_800B7B50);

#ifdef NON_MATCHING
// differs: matches; needs its atlas name (_._12Unk_800B7B50)
Unk_800B7B50::~Unk_800B7B50() {
}
#else
INCLUDE_ASM("src/seg2/tu_B1680", func_800E9778);
#endif

#ifdef NON_MATCHING
// differs: matches; needs its atlas name (__12Unk_800B7B50, _vt.12Unk_800B7B50)
Unk_800B7B50::Unk_800B7B50() {
    func_800FA544();
}
#else
INCLUDE_ASM("src/seg2/tu_B1680", func_800E979C);
#endif

void Unk_800B7B50::vfunc24() {
    Unk_800B7570::vfunc24();
}

void Unk_800B7B50::vfunc26(s32 dt) {
    obj->vfunc3(dt);
}

void Unk_800B7B50::vfunc57() {
    Unk_800B7570::vfunc57();
    Unk_80001820* e = obj->obj->animEntity;
    e->flags |= 0x10000;
    obj->obj->animEntity->func_8001FEB8(0);
    func_800E94E8();
}

void Unk_800B7B50::vfunc74() {
}

void Unk_800B7B50::vfunc73() {
}

void Unk_800B7B50::vfunc72() {
}

void Unk_800B7B50::vfunc71() {
}

void Unk_800B7B50::vfunc68() {
}

s32 Unk_800B7B50::vfunc67() {
    return 1;
}

void Unk_800B7B50::vfunc70() {
}

s32 Unk_800B7B50::vfunc69() {
    return 1;
}

void Unk_800B7B50::vfunc66() {
}

void Unk_800B7B50::vfunc64() {
}

s32 Unk_800B7B50::vfunc65() {
    return 1;
}

s32 Unk_800B7B50::vfunc63() {
    return 1;
}
