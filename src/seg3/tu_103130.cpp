#include "common.h"
#include "types/unk_8012B5E8.h"
#include "types/game.h"
#include "types/unk_800B4860.h"
#include "types/unk_800BC580.h"
#include "types/unk_800C87D8.h"
#include "types/unk_800CC5A0.h"
#include "types/unk_800D991C.h"
#include "types/unk_80001820.h"
#include "types/unk_801158A8.h"
#include "types/app.h"
#include "types/render/gol_render_device.h"
#include "src/main/tu_8660.h"
#include "src/main/tu_DD50.h"
#include "src/seg2/tu_94390.h"
#include "src/seg2/tu_94AA0.h"
#include "src/seg2/tu_9FDA0.h"
#include "src/seg2/tu_A80B0.h"
#include "src/seg2/tu_DBE20.h"
#include "src/seg3/tu_103130.h"

// The compiled constructor stores the vtable, which stays asm under its placeholder name.
asm(".set _vt.12Unk_8012B5E8, D_8012B5E8\n");

// The goal texts of D_80148214 (its words point into this block).
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B1A0);

// Draws the intro: the goal text, the targets, the houses still to hit, "%VABT:GO" and the
// character's caption from the level table.
static inline Unk_800B4860* levelTable() {
    return D_80127330;
}

// Writes `str` on `e` in colour 5, one word per line.
static inline void drawCaption(Unk_801158A8* text, Unk_800B7570* e, const char* str) {
    text->unk14 = 5;
    text->scale = 1.8f;
    e->func_800E7730(str, 1.6f);
}

#ifdef NON_MATCHING
s32 Unk_8012B5E8::vfunc27() {  // differs: s3/s4 swapped (this, the constant 1)
    Unk_800B4860* table = levelTable();
    Unk_800E3F40* map = D_801282B0;
    D_80127310->func_800CC3B8("BY")->obj->obj->animEntity->speed = 0.0f;
    Unk_800CDEF0* level = table->levels[D_8006AB10->unkE4];
    if (level->unk24 == 0) {
        GolRenderDevice* dev = (GolRenderDevice*)D_8006AB04->unk48->unk78;
        dev->vfunc58(0);
        map->func_800E39A4();
        dev->vfunc57();
    }
    Unk_801158A8* text = D_80129060;
    text->unk14 = 1;
    text->scale = 1.7f;
    text->func_80114BB0("%VABT:GO", this, 10.0f, -9.0f, 1.0f, 0);
    text->scale = 1.2f;
    Unk_800B7570* caption = (Unk_800B7570*)D_80127310->func_800CC3B8("NEOV");
    char name[8];
    func_8000D270(name, D_8006AB10->unk17C);
    level = table->func_800CD808(name);
    drawCaption(text, caption, level->unk0);
    func_8013B240();
    func_8013AFD0(level);
    if (D_80148210 != 0) {
        started = 1;
    }
    return 0;
}
#else
INCLUDE_ASM("src/seg3/tu_103130", func_8013AE00);
#endif

// The route map's houses still to hit ("HIT %d", by the "MBOX" object), or "LEVEL COMPLETE!
// PLAY FOR HIGH SCORES!" once all are; only for levels of kind 0.
#ifdef NON_MATCHING
void Unk_8012B5E8::func_8013AFD0(Unk_800CDEF0* level) {  // differs: the ROM keeps a second copy of `text` (one more saved register)
    Unk_801158A8* text = D_80129060;
    if (level->unk24 == 0) {
        Unk_800E3F40* map = D_801282B0;
        u8 hit = map->shownCount;
        if (hit != map->count) {
            char buf[0x68];
            sprintf(buf, "%d", hit);
            text->unk14 = 5;
            text->scale = 2.0f;
            text->func_801142A0("HIT", this, -9.0f, -6.0f, 1.5f);
            text->func_801142A0(buf, this, -10.0f, -8.5f, 1.5f);
            Vec3f pos = { -9.0f, -8.8f, 0.0f };
            Vec3f* p = &pos;
            if (hit >= 10) {
                p->x += 1.0f;
            }
            Unk_800B8BC8* box = D_80127310->func_800CC3B8("MBOX");
            box->vfunc32(p, 1);
            box->func_800FA544();
            box->vfunc27();
            box->func_800FA530();
        } else {
            text->unk14 = 5;
            text->scale = 2.0f;
            text->func_801142A0("LEVEL", this, 1.0f, 3.0f, 1.5f);
            text->func_801142A0("COMPLETE!", this, 1.0f, 1.0f, 1.5f);
            text->func_801142A0("PLAY", this, 1.0f, -1.0f, 1.5f);
            text->func_801142A0("FOR HIGH", this, 1.0f, -3.0f, 1.5f);
            text->func_801142A0("SCORES!", this, 1.0f, -5.0f, 1.5f);
        }
    }
}
#else
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B47C);
INCLUDE_ASM("src/seg3/tu_103130", func_8013AFD0);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B484);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B490);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B498);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B4A0);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B4AC);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B4B4);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B4C0);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B4C8);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B4CC);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B4D0);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B4D4);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B4D8);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B4DC);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B4E0);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B4E4);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B4E8);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B4EC);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B4F0);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B4F4);
#endif

// The level's goal text, and its gold/silver/bronze targets in the level's unit.
#ifdef NON_MATCHING
void Unk_8012B5E8::func_8013B240() {  // differs: matches; shares "%d" with func_8013AFD0 (asm)
    u32 index = D_8006AB10->unkE4;
    Unk_800B4860* table = D_80127330;
    Unk_800CDEF0* level = table->levels[index];
    Unk_801158A8* text = D_80129060;
    char buf[0x28];
    char unit[0x18];
    text->scale = 1.5f;
    text->unk14 = 1;
    text->func_80114BB0(D_80148214[index], this, 0.0f, 3.0f, 1.8f, 1);
    switch (index) {
        case 2:
            strcpy(unit, "SECONDS");
            break;
        case 4:
            strcpy(unit, "SECONDS");
            break;
        case 6:
            strcpy(unit, "FIREFLIES");
            break;
        case 8:
            strcpy(unit, "POINTS");
            break;
        case 10:
            strcpy(unit, "BRAINS");
            break;
        case 13:
            strcpy(unit, "POINTS");
            break;
        case 15:
            strcpy(unit, "FROGS");
            break;
        case 17:
            strcpy(unit, "ANIMALS");
            break;
        case 20:
            strcpy(unit, "SECONDS");
            break;
        case 22:
            strcpy(unit, "ZOMBIES");
            break;
        case 24:
            strcpy(unit, "SECONDS");
            break;
        case 26:
            strcpy(unit, "ALIENS");
            break;
        default:
            unit[0] = '\0';
            break;
    }
    if (strlen(unit) != 0) {
        text->unk14 = 5;
        sprintf(buf, "GOLD:");
        text->unkC = 2;
        text->func_801156B4(buf, this, -3.0f, -3.75f, 1.5f);
        sprintf(buf, "%d", level->unk30);
        text->unkC = 2;
        text->func_801156B4(buf, this, 2.0f, -3.75f, 1.5f);
        sprintf(buf, "%s", unit);
        text->unkC = 0;
        text->func_801156B4(buf, this, 3.0f, -3.75f, 1.5f);
        text->unk14 = 1;
        sprintf(buf, "SILVER:");
        text->unkC = 2;
        text->func_801156B4(buf, this, -3.0f, -5.25f, 1.5f);
        sprintf(buf, "%d", level->unk34);
        text->unkC = 2;
        text->func_801156B4(buf, this, 2.0f, -5.25f, 1.5f);
        sprintf(buf, "%s", unit);
        text->unkC = 0;
        text->func_801156B4(buf, this, 3.0f, -5.25f, 1.5f);
        text->unk14 = 6;
        sprintf(buf, "BRONZE:");
        text->unkC = 2;
        text->func_801156B4(buf, this, -3.0f, -6.75f, 1.5f);
        sprintf(buf, "%d", level->unk38);
        text->unkC = 2;
        text->func_801156B4(buf, this, 2.0f, -6.75f, 1.5f);
        sprintf(buf, "%s", unit);
        text->unkC = 0;
        text->func_801156B4(buf, this, 3.0f, -6.75f, 1.5f);
    }
}

#else
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B4F8);
INCLUDE_ASM("src/seg3/tu_103130", func_8013B240);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B524);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B52C);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B534);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B53C);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B544);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B548);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B550);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B558);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B55C);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B560);
INCLUDE_RODATA("src/seg3/tu_103130", jtbl_8012B568);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B5CC);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B5D0);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B5D4);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B5D8);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B5DC);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B5E0);
INCLUDE_RODATA("src/seg3/tu_103130", D_8012B5E4);
#endif

void Unk_8012B5E8::vfunc26(s32 steps) {
}

void Unk_8012B5E8::func_8013B6AC() {
}

s32 Unk_8012B5E8::vfunc65() {
    return 1;
}

s32 Unk_8012B5E8::vfunc63() {
    return 1;
}

void Unk_8012B5E8::vfunc73() {
}

void Unk_8012B5E8::vfunc72() {
}

void Unk_8012B5E8::vfunc71() {
}

void Unk_8012B5E8::vfunc74() {
}

s32 Unk_8012B5E8::vfunc69() {
    return 1;
}

s32 Unk_8012B5E8::vfunc67() {
    return 1;
}

// Action 0: hides the route map; the next draw marks the intro started.
void Unk_8012B5E8::vfunc62() {
    Unk_800D991C* events = D_80127970;
    events->func_800D8A64(func_800E79BC()->names[0], 0x7B, 0);
    Unk_800E3F40* map = D_801282B0;
    map->unk44 = 0;
    map->unk54 = 0;
    D_80148210 = 1;
}

void Unk_8012B5E8::vfunc61() {
    focused = 0;
    Unk_800D991C* events = D_80127970;
    events->func_800D8A64(func_800E79BC()->names[0], 0x7B, 0);
}

// The round state, read anew at each use.
static inline GameSubContext* getSub() {
    return D_8006AB10;
}

// Gains the focus: keeps some of the round's state and shows the route map.
void Unk_8012B5E8::vfunc60() {
    Unk_800E3F40* map = D_801282B0;
    focused = 1;
    unk1B8 = *(GameSubContext_Sub*)getSub()->pad198;
    unk194 = getSub()->unk18C;
    unk1A4 = *(Unk_8012B5E8_Pair*)&map->pad647[1];
    unk1A0 = *(f32*)&getSub()->unk188;
    unk1AC = getSub()->unk1A4;
    Unk_800D991C* events = D_80127970;
    events->func_800D8A64(func_800E79BC()->names[0], 0x7A, 0);
    map->unk44 = 1;
    map->func_800E3260();
}

INCLUDE_RODATA("src/seg3/tu_103130", D_8012B5E8);

#ifdef NON_MATCHING
Unk_8012B5E8::~Unk_8012B5E8() {  // differs: matches; needs its atlas name (_._12Unk_8012B5E8)
}
#else
INCLUDE_ASM("src/seg3/tu_103130", func_8013B86C);
#endif

Unk_8012B5E8::Unk_8012B5E8() {
    unk188 = 0;
    unk18C = 1000;
}

void Unk_8012B5E8::vfunc24() {
    Unk_800B7570::vfunc24();
}

void Unk_8012B5E8::vfunc57() {
    Unk_800B7570::vfunc57();
    D_80148210 = 0;
    Unk_800E3F40* map = D_801282B0;
    focused = 0;
    unk1A0 = 0.0f;
    unk1A4.unk0 = 0;
    unk1A4.unk4 = 0;
    unk1AC.unk0 = 0;
    unk1AC.unk4 = 0;
    unk1AC.unk8 = 0;
    started = 0;
    map->unk58 = 1;
    map->unk54 = 0;
}

s32 Unk_8012B5E8::func_8013B94C() {
    return started;
}

void Unk_8012B5E8::vfunc68() {
}

void Unk_8012B5E8::vfunc70() {
}

void Unk_8012B5E8::vfunc66() {
}

void Unk_8012B5E8::vfunc64() {
}
