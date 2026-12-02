#include "common.h"
#include "types/unk_8012480C.h"
#include "types/unk_800BC8F8.h"
#include "types/unk_800BC6D0_owner.h"
#include "types/unk_8011C19C.h"
#include "types/unk_8011CB30.h"
#include "types/unk_800023D0.h"
#include "types/unk_800CAA20.h"
#include "types/game.h"
#include "types/app.h"
#include "src/main/tu_7FE0.h"
#include "src/seg2/tu_E4DB0.h"
#include "src/seg2/tu_EB720.h"

static inline void addOffset(Vec3f* v, Unk_8011B00C_Sub* o) {
    v->x += o->x;
    v->y += o->y;
    v->z += o->z;
}

#ifdef NON_MATCHING
// differs: the two vector addresses of the offset add swap v0/v1
s32 Unk_800BC8F8::vfunc3(s32 dt) {
    if (next != NULL) {
        next->vfunc3(dt);
    }
    if (unk1C != 0) {
        Unk_800CAA20* handle = (Unk_800CAA20*)unk0;
        if (handle != NULL) {
            if (enabled != 0) {
                u32 period = ((Unk_8011C19C*)record)->unk40;
                if (period != 0) {
                    for (elapsed += dt; period < elapsed; elapsed -= period) {
                        func_8011A760(0, NULL, -1);
                    }
                } else {
                    elapsed = 0;
                }
            }
            ((Unk_8012480C*)((Unk_800CAA20*)unk0)->unk3C)->func_801234F4(dt);
            if (unk60 != 0) {
                Vec3f pos;
                owner->vfunc2(&pos);
                addOffset(&pos, &offset);
                ((Unk_8012480C*)((Unk_800CAA20*)unk0)->unk3C)->func_80123654(dt, unk64, unk68, &pos);
            }
        } else {
            vfunc11(D_80129590->lists[2].func_8011C770(this));
        }
    }
    return 0;
}
#else
INCLUDE_ASM("src/seg2/tu_E27E0", func_8011A400);
#endif

INCLUDE_ASM("src/seg2/tu_E27E0", func_8011A580);

INCLUDE_ASM("src/seg2/tu_E27E0", func_8011A760);

void Unk_800BC8F8::vfunc12() {
    Unk_800BC6D0::vfunc12();
}

#ifdef NON_MATCHING
// differs: the arguments are loaded in another order, leaving the jal delay slot empty in the ROM
void Unk_800BC8F8::vfunc11(Unk_800CAA20* handle) {
    Unk_800023D0* textures;

    Unk_800BC6D0::vfunc11(handle);
    textures = (Unk_800023D0*)record->unkC;
    ((Unk_8012480C*)handle->unk3C)->func_801245C4((GolMaterial*)textures->vfunc11(0), unk20, unk28, unk24, unk2C, unk30, (Vec3f*)&unk38);
}
#else
INCLUDE_ASM("src/seg2/tu_E27E0", func_8011ABF4);
#endif

void Unk_800BC8F8::vfunc10() {
    Unk_800BC6D0::vfunc10();
}

void Unk_800BC8F8::vfunc9() {
    Unk_800BC6D0::vfunc9();
}

s32 Unk_800BC8F8::vfunc4() {
    Unk_800BC6D0::vfunc4();
    if (unk1C != 0 && unk0 != 0) {
        ((Unk_8012480C*)((Unk_800CAA20*)unk0)->unk3C)->func_801238E8((GolRenderDevice*)D_8006AB04->unk48->unk78);
    }
    return 0;
}

void Unk_800BC8F8::vfunc2() {
    Unk_800BC6D0::vfunc2();
}

void Unk_800BC8F8::vfunc6(s32 type, Unk_800BC6D0_Owner* owner, Unk_8011AFC4* record) {
    Unk_8011C19C* rec = (Unk_8011C19C*)record;

    unk20 = rec->unk28;
    unk24 = rec->unk2C;
    unk28 = rec->unk30;
    unk2C = rec->unk34;
    unk30 = rec->unk38;
    unk34 = rec->unk3C;
    unk38 = rec->unk48;
    unk60 = rec->unk80;
    unk64 = rec->unk84;
    unk68 = rec->unk88;
    offset = rec->unk74;
    Unk_800BC6D0::vfunc6(type, owner, record);
}

INCLUDE_RODATA("src/seg2/tu_E27E0", D_800BC8F8);

#ifdef NON_MATCHING
// differs: rename pending (_._12Unk_800BC8F8, _vt.12Unk_800BC8F8)
Unk_800BC8F8::~Unk_800BC8F8() {
}
#else
INCLUDE_ASM("src/seg2/tu_E27E0", func_8011ADBC);
#endif

#ifdef NON_MATCHING
// differs: rename pending (_vt.12Unk_800BC8F8)
Unk_800BC8F8::Unk_800BC8F8() {
    elapsed = 0;
    enabled = 0;
}
#else
INCLUDE_ASM("src/seg2/tu_E27E0", func_8011ADE0);
#endif

void Unk_800BC8F8::vfunc8() {
    enabled = 0;
}

void Unk_800BC8F8::vfunc7() {
    enabled = 1;
}

f32 Unk_800BC8F8::func_8011AE30() {
    return unk28;
}

f32 Unk_800BC8F8::func_8011AE3C() {
    return unk20;
}

void Unk_800BC8F8::func_8011AE48(f32 v) {
    unk28 = v;
}

void Unk_800BC8F8::func_8011AE50(f32 v) {
    unk20 = v;
}
