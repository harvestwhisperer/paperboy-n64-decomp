#pragma implementation "unk_801198C8.h"
#include "common.h"
#include "types/unk_801198C8.h"
#include "types/unk_8011CB30.h"
#include "types/unk_8011C070.h"
#include "types/unk_800BC740.h"
#include "types/unk_800BC810.h"
#include "types/unk_800BC880.h"
#include "types/unk_800BC8F8.h"
#include "types/unk_800BC960.h"
#include "types/unk_800BC9F0.h"
#include "types/unk_800BCA78.h"
#include "src/seg2/tu_E1810.h"
#include "src/seg2/tu_E3450.h"
#include "src/seg2/tu_93B60.h"
#include "src/seg2/tu_8AF90.h"

#ifndef NON_MATCHING
#if defined(VERSION_PAL)
INCLUDE_RODATA("src/seg2/tu_E1810", D_800BC7B0);

INCLUDE_RODATA("src/seg2/tu_E1810", D_800BC7B4);

#endif
#endif

static inline Unk_8011AFC4* useRecord(const char* name) {
    Unk_8011AFC4* r = D_80129580->func_8011BF40(name);
    r->unk4 = 1;
    return r;
}

Unk_800BC6D0* Unk_801198C8::func_80119430(const char* name, Unk_800BC6D0_Owner* owner) {
    Unk_8011AFC4* record;
    s32 type;
    Unk_800BC6D0* effect = NULL;

    record = useRecord(name);
    type = record->unk1C;
    switch (type & 0xFFFF0000) {
        case 0x10000:
            effect = new Unk_800BC9F0;
            break;
        case 0x20000:
            effect = new Unk_800BC960;
            break;
        case 0x30000:
            effect = new Unk_800BC8F8;
            break;
        case 0x40000:
            effect = new Unk_800BC740;
            break;
        case 0x50000:
            effect = new Unk_800BC810;
            break;
        case 0x60000:
            effect = new Unk_800BC880;
            break;
        case 0x70000:
            effect = new Unk_800BCA78;
            break;
    }
    effect->vfunc6(type, owner, record);
    return effect;
}

void Unk_801198C8::func_801195D8(Unk_800BC6D0* effect) {
}

void Unk_801198C8::func_801195E0(Unk_800BC6D0* effect) {
}

void Unk_801198C8::func_801195E8(Unk_800BC6D0* effect) {
    effect->vfunc2();
    delete effect;
}

Unk_800BC6D0* Unk_801198C8::func_80119638() {
    return new Unk_800BCA78;
}

Unk_800BC6D0* Unk_801198C8::func_8011965C() {
    return new Unk_800BC810;
}

Unk_800BC6D0* Unk_801198C8::func_80119680() {
    return new Unk_800BC740;
}

Unk_800BC6D0* Unk_801198C8::func_801196A4() {
    return new Unk_800BC8F8;
}

Unk_800BC6D0* Unk_801198C8::func_801196C8() {
    return new Unk_800BC880;
}

Unk_800BC6D0* Unk_801198C8::func_801196EC() {
    return new Unk_800BC960;
}

Unk_800BC6D0* Unk_801198C8::func_80119710() {
    return new Unk_800BC9F0;
}

void Unk_801198C8::func_80119734(void* arg) {
    lists->func_8011C9D0(arg);
}

#ifdef NON_MATCHING
// differs: rename pending (_._12Unk_8011CB30, _._12Unk_8011C070)
void Unk_801198C8::func_80119754() {
    lists->func_8011CA2C();
    delete lists;
    lists = NULL;
    records->func_8011B070();
    delete records;
    records = NULL;
}
#else
INCLUDE_ASM("src/seg2/tu_E1810", func_80119754);
#endif

#ifdef NON_MATCHING
// differs: rename pending (_._12Unk_801198C8); "FX" comes before "OBF". In the ROM these
// four are out-of-class inline definitions in the order ctor, dtor, func_80119818,
// func_801197B8 (emitted last, reversed; literals in definition order), which needs mangled
// names: an inline body with an asm label is never emitted.
void Unk_801198C8::func_801197B8() {
    Unk_800CB930* dirs = D_801272F0;
    dirs->func_800CB804("FX");
    lists->func_8011CA24();
    records->func_8011B21C();
    dirs->func_800CB780();
}

void Unk_801198C8::func_80119818() {
    records = new Unk_8011C070;
    records->func_8011C048();
    lists = new Unk_8011CB30;
    lists->func_8011CA70();
    Unk_800CB930* dirs = D_801272F0;
    dirs->func_800CB804("OBF");
    func_800C2BB0("Master.EDB");
    dirs->func_800CB780();
}

Unk_801198C8::~Unk_801198C8() {
    D_80129570 = NULL;
}
#else
INCLUDE_ASM("src/seg2/tu_E1810", func_801197B8);

INCLUDE_ASM("src/seg2/tu_E1810", func_80119818);

#if defined(VERSION_US)
INCLUDE_RODATA("src/seg2/tu_E1810", D_800BC7C0);

#endif
INCLUDE_ASM("src/seg2/tu_E1810", func_8011989C);
#endif

Unk_801198C8::Unk_801198C8() {
    lists = NULL;
    records = NULL;
    D_80129570 = this;
}
