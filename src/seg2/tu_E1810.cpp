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

// The effect master (made in tu_86D20).
Unk_801198C8* D_80129570 = NULL;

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


void Unk_801198C8::func_80119754() {
    lists->func_8011CA2C();
    delete lists;
    lists = NULL;
    records->func_8011B070();
    delete records;
    records = NULL;
}

// The out-of-class inline members, emitted after the ordinary functions in reverse order
// (#pragma implementation); their literals follow the definition order.
inline Unk_801198C8::Unk_801198C8() {
    lists = NULL;
    records = NULL;
    D_80129570 = this;
}

inline Unk_801198C8::~Unk_801198C8() {
    D_80129570 = NULL;
}

// Makes the record database and the resource lists and reads Master.EDB (directory "OBF").
inline void Unk_801198C8::func_80119818() {
    records = new Unk_8011C070;
    records->func_8011C048();
    lists = new Unk_8011CB30;
    lists->func_8011CA70();
    Unk_800CB930* dirs = D_801272F0;
    dirs->func_800CB804("OBF");
    func_800C2BB0("Master.EDB");
    dirs->func_800CB780();
}

// Loads what the used records need (directory "FX").
inline void Unk_801198C8::func_801197B8() {
    Unk_800CB930* dirs = D_801272F0;
    dirs->func_800CB804("FX");
    lists->func_8011CA24();
    records->func_8011B21C();
    dirs->func_800CB780();
}

// The linker filled the rest of the word after the last literal ("FX") with junk.
RODATA_JUNK("0x00");
