#include "common.h"
#include "types/unk_800BC418.h"
#include "types/unk_800C87D8.h"
#include "types/unk_800B46D8.h"
#include "types/unk_80001820.h"
#include "types/gol_stream.h"
#include "types/render/gol_render_device.h"
#include "types/game.h"
#include "types/app.h"
#include "src/main/tu_7FE0.h"
#include "src/main/tu_DD50.h"
#include "src/seg2/tu_90C10.h"
#include "src/seg2/tu_BA380.h"
#include "src/seg2/tu_CA860.h"

// Loads the variant's two parts: an animated track object each (a part named like an earlier
// one is left out) and, when there is one, the part's object database.
s32 Unk_800BC418::vfunc6(Unk_800C79C0* desc, u8 variant, s32 binary) {
    char path[24];
    s32 part;
    Unk_800B46D8* mgr;
    Unk_800B8730* odbMgr;
    s32 parts;

    Unk_800BC580::vfunc6(desc, variant, binary);
    mgr = D_801272D0;
    parts = (desc->unk64 == 11) << 13;
    this->variant = variant;
    cur = 0;
    odbMgr = D_801286E0;
    for (part = 0; part < 2; part++) {
        if (*(char*)((u32)desc->names[this->variant] + part * 8) != 0) { // names[variant][part][0]
            s32 other = part - 1;
            s32 unique = TRUE;
            while (other > 0) {
                if (!unique) {
                    break;
                }
                if (func_8000D374(desc->names[this->variant][part], desc->names[this->variant][other]) == 0) {
                    unique = FALSE;
                }
                other--;
            }
            if (unique) {
                if (!(desc->flags & 0x4000)) {
                    parts |= 6;
                }
                parts |= 0x39;
                objs[part] = mgr->func_800CAA20(desc, this->variant, part, parts, binary);
                objs[part]->animEntity->flags |= 0x10000;
                objs[part]->animEntity->func_8001FEB8(0);
            } else {
                objs[part] = NULL;
            }
            func_8000D5CC(path, desc->names[this->variant][part], "ODB");
            if (GolStream::findFile(path) != 8) {
                odbs[part] = func_800F3CE8(odbMgr, desc->names[this->variant][part]);
                datas[part] = odbs[part]->data;
            }
        }
    }
    obj = objs[cur];
    data = datas[cur];
    return 0;
}

void Unk_800BC418::vfunc11(s32 index) {
    Unk_800BC580::vfunc11(index);
    if (datas[index] != NULL) {
        data = datas[index];
    }
    if (obj->animEntity != NULL) {
        obj->animEntity->flags |= 0x10000;
        obj->animEntity->func_8001FEB8(0);
    }
}

s32 Unk_800BC418::vfunc4() {
    ((GolRenderDevice*)D_8006AB04->unk48->unk78)->vfunc35(obj->animEntity);
    return 0;
}

s32 Unk_800BC418::vfunc3(s32 steps) {
    obj->update(steps);
    return obj->animEntity->func_8001FBD4() ? 1 : ((obj->animEntity->flags & 0x2000000) != 0) * 2;
}

void Unk_800BC418::vfunc2() {
    Unk_800B46D8* mgr = D_801272D0;
    Unk_800B8730* odbMgr = D_801286E0;
    s32 part = 0;

    do {
        if (objs[part] != NULL) {
            mgr->func_800CA9D4(objs[part], desc, variant, part);
            objs[part] = NULL;
        }
        datas[part] = NULL;
        if (odbs[part] != NULL) {
            func_800F3C08(odbMgr, odbs[part]);
        }
        part++;
    } while (part < 2);
    obj = NULL;
    data = NULL;
    Unk_800BC580::vfunc2();
}

Unk_800BC418::~Unk_800BC418() {
}

Unk_800BC418::Unk_800BC418() {
    s32 i;

    data = NULL;
    i = 0;
    do {
        datas[i] = NULL;
        odbs[i] = NULL;
        i++;
    } while (i < 2);
}

s32 Unk_800BC418::vfunc12() {
    return 0;
}

s32 Unk_800BC418::vfunc10() {
    return 1;
}

void* Unk_800BC418::func_8011634C() {
    return data;
}

// The destructor's atlas name until the atlas has the compiler's.
asm(".globl func_801162C0\n.set func_801162C0, _._12Unk_800BC418");
