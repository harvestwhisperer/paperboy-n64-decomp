#include "common.h"
#include "types/unk_8012C830.h"
#include "types/unk_80142D84.h"
#include "types/unk_8012D0D0.h"
#include "types/unk_80148174.h"
#include "types/gol_file_parser.h"
#include "types/gol_model_entity.h"
#include "types/gol_model_base.h"
#include "types/unk_80001820.h"
#include "src/main/tu_4BF90.h"
#include "src/main/tu_8260.h"
#include "src/seg3/tu_1077B0.h"

// Reads the event: `0x2E name { 0x2B start 0x2C duration 0x2D animation 0x2F model
// 0x30 jointed-model 0x31 bsp-model 0x32 world billboard 0x33 x y z 0x34 ax ay az bx by bz
// 0x36 [world maf track material slot ...] }`.
void Unk_8012C830::func_8013F480(Unk_80142D84* set, GolFileParser* p) {
    u32 duration;
    u32 token;
    u32 i;

    this->set = set;
    p->expectToken(0x2E);
    duration = 0;
    p->nextToken();
    strncpy(name, (char*)p->stringValue, 8);
    p->expectToken(5);
    while ((token = p->nextToken()) != 6) {
        switch (token) {
            case 0x2F:
                p->nextToken();
                strncpy(modelName, (char*)p->stringValue, 8);
                kind = 1;
                break;
            case 0x30:
                p->nextToken();
                strncpy(modelName, (char*)p->stringValue, 8);
                kind = 2;
                break;
            case 0x31:
                p->nextToken();
                strncpy(modelName, (char*)p->stringValue, 8);
                kind = 3;
                break;
            case 0x32:
                billboard[0] = p->readInt();
                billboard[1] = p->readInt();
                kind = 4;
                break;
            case 0x2B:
                start = p->readInt();
                break;
            case 0x2C:
                duration = p->readInt();
                break;
            case 0x2D:
                anim = p->readInt();
                break;
            case 0x36:
                trackCount = p->beginArray();
                func_8004B3BC(D_80148320);
                tracks = new Unk_8012C830_Track[trackCount];
                func_8004B390();
                if (tracks == NULL) {
                    __assert("", 0, 0, 0);
                }
                for (i = 0; i < trackCount; i++) {
                    tracks[i].world = p->readInt();
                    tracks[i].mafIndex = p->readInt();
                    tracks[i].trackIndex = p->readInt();
                    tracks[i].material = p->readInt();
                    tracks[i].slot = p->readInt();
                }
                p->expectToken(6);
                break;
            case 0x33:
                pos.x = p->readFloat();
                pos.y = p->readFloat();
                pos.z = p->readFloat();
                break;
            case 0x34:
                vecA.x = p->readFloat();
                vecA.y = p->readFloat();
                vecA.z = p->readFloat();
                vecB.x = p->readFloat();
                vecB.y = p->readFloat();
                vecB.z = p->readFloat();
                break;
        }
    }
    end = start + duration;
}

// Finds the model in the set's worlds (by name or index), and the tracks' `.maf` resources.
void Unk_8012C830::func_8013F7AC() {
    char msg[0x40];

    if (model == NULL) {
        switch (kind) {
            case 1:
                if ((model = (GolModelEntity*)set->func_80142A30(modelName)) == NULL) {
                    strncpy(msg, modelName, 8);
                    msg[8] = '\0';
                    strcat(msg, ": Unable to find model");
                    __assert("", 0, 0, 0);
                }
                break;
            case 2:
                if ((model = (GolModelEntity*)set->func_801429AC(modelName)) == NULL) {
                    strncpy(msg, modelName, 8);
                    msg[8] = '\0';
                    strcat(msg, ": Unable to find jointed model");
                    __assert("", 0, 0, 0);
                }
                break;
            case 3:
                if ((model = (GolModelEntity*)set->func_80142928(modelName)) == NULL) {
                    strncpy(msg, modelName, 8);
                    msg[8] = '\0';
                    strcat(msg, ": Unable to find bsp model");
                    __assert("", 0, 0, 0);
                }
                break;
            case 4:
                model = (GolModelEntity*)set->func_801428EC(billboard[0], billboard[1]);
                break;
            default:
                return;
        }
    }
    if (trackCount != 0 && (u32)(kind - 1) < 3) {
        Unk_8012C830_Track* t = tracks;
        Unk_8012C830_Track* end = &tracks[trackCount];
        for (; t < end; t++) {
            t->maf = set->func_801428B0(t->world, t->mafIndex);
            t->track = set->func_80142854(t->world, t->mafIndex, t->trackIndex);
        }
    }
}

void Unk_8012C830::vfunc5(Unk_80142D84_Movie* movie, Unk_8013F998* listener) {
    if (model != NULL) {
        translucent = model->vfunc9();
        model->vfunc3(&pos);
        model->vfunc16(&vecA, &vecB);
        if (trackCount != 0 && (u32)(kind - 1) < 3) {
            Unk_8012C830_Track* t = tracks;
            Unk_8012C830_Track* end = &tracks[trackCount];
            for (; t < end; t++) {
                GolModelBase* m = model->overrideAnim[t->slot];
                if (m == NULL) {
                    m = model->anim[t->slot];
                }
                t->track->func_80148024(&m->materialTable, t->material, 1);
            }
        }
        if (kind == 2 && anim >= 0) {
            ((Unk_80001820*)model)->func_8001FEB8(anim);
            model->flags |= 0x10000;
        }
        Unk_8012C960::vfunc5(movie, listener);
        if (listener != NULL) {
            listener->vfunc5(movie, this, this);
        }
    }
}

void Unk_8012C830::vfunc6(Unk_80142D84_Movie* movie, Unk_8013F998* listener) {
    if (model != NULL) {
        if (kind == 2 && anim >= 0) {
            model->flags &= ~0x10000;
        }
        Unk_8012C960::vfunc6(movie, listener);
        if (listener != NULL) {
            listener->vfunc6(movie, this, this);
        }
    }
}

void Unk_8012C830::vfunc4(GolRenderDevice* dev) {
    if (active && translucent) {
        model->vfunc8(dev);
    }
}

void Unk_8012C830::vfunc3(GolRenderDevice* dev) {
    if (active && !translucent) {
        model->vfunc8(dev);
    }
}

void Unk_8012C830::vfunc2(s32 dt) {
    if (active) {
        u32 i;
        model->vfunc4(dt);
        for (i = 0; i < trackCount; i++) {
            Unk_8012C830_Track* t = (Unk_8012C830_Track*)(i * sizeof(Unk_8012C830_Track) + (u32)tracks);
            t->track->func_80147EE0(dt, t->maf->keys, t->maf->keyCount);
        }
    }
}

#ifndef NON_MATCHING
__asm__(".pushsection .rodata\n    .align 3\n.popsection\n");
INCLUDE_RODATA("src/seg3/tu_1077B0", D_8012C830);
__asm__(".globl _vt.12Unk_8012C830\n.set _vt.12Unk_8012C830, D_8012C830\n");
#endif
// The base destructor keeps its placeholder name (tu_108960).
__asm__(".set _._12Unk_8012C960, func_80140750\n");

void Unk_8012C830::func_8013FD00() {
    if (tracks != NULL) {
        delete[] tracks;
    }
    kind = 0;
    modelName[0] = '\0';
    billboard[0] = 0;
    billboard[1] = 0;
    set = NULL;
    model = NULL;
    pos.x = 0;
    pos.y = 0;
    pos.z = 0;
    vecA.y = 0;
    vecA.z = 0;
    vecB.x = 0;
    vecB.y = 0;
    anim = -1;
    trackCount = 0;
    tracks = NULL;
    translucent = FALSE;
    vecA.x = 1.0f;
    vecB.z = 1.0f;
}

void Unk_8012C830::func_8013FD8C() {
    kind = 0;
    modelName[0] = '\0';
    billboard[0] = 0;
    billboard[1] = 0;
    set = NULL;
    model = NULL;
    pos.x = 0;
    pos.y = 0;
    pos.z = 0;
    vecA.y = 0;
    vecA.z = 0;
    vecB.x = 0;
    vecB.y = 0;
    anim = -1;
    trackCount = 0;
    tracks = NULL;
    translucent = FALSE;
    vecA.x = 1.0f;
    vecB.z = 1.0f;
}

#ifdef NON_MATCHING
// differs: matches; needs its atlas name (_._12Unk_8012C830)
Unk_8012C830::~Unk_8012C830() {
    func_8013FD00();
}
#else
INCLUDE_ASM("src/seg3/tu_1077B0", func_8013FDE8);
#endif

Unk_8012C830::Unk_8012C830() {
    func_8013FD8C();
}

Unk_8012C830_Track* Unk_8012C830::func_8013FE6C(s32 i) {
    return &tracks[i];
}

u32 Unk_8012C830::func_8013FE84() {
    return trackCount;
}

void Unk_8012C830::func_8013FE90(GolModelEntity* m) {
    model = m;
}

GolModelEntity* Unk_8012C830::func_8013FE98() {
    return model;
}

GolModelEntity* Unk_8012C830::func_8013FEA4() {
    return model;
}

GolModelEntity* Unk_8012C830::func_8013FEB0() {
    return model;
}

s32 Unk_8012C830::func_8013FEBC() {
    return kind;
}

void func_8013FEC8(s32 heap) {
    D_80148320 = heap;
}
