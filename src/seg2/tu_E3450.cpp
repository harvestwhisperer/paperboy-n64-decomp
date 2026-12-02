#include "common.h"
#include "types/unk_8012480C.h"
#include "types/unk_8011C070.h"
#include "types/unk_8011B00C.h"
#include "types/unk_8011C0CC.h"
#include "types/unk_8011C13C.h"
#include "types/unk_8011C19C.h"
#include "types/unk_8011C26C.h"
#include "types/unk_8011C34C.h"
#include "types/unk_8011CB30.h"
#include "types/game.h"
#include "types/app.h"
#include "src/main/tu_7FE0.h"
#include "src/main/tu_DD50.h"
#include "src/seg2/tu_E3450.h"
#include "src/seg2/tu_E4DB0.h"
#include "src/seg2/tu_90C10.h"
#include "types/unk_800CAA20.h"
#include "src/seg2/tu_BCFA0.h"
#include "src/seg2/tu_CA860.h"
#include "src/seg2/tu_EB720.h"

// The record's 8-character name (Unk_8011AFC4 0x14).
static inline char* recordName(Unk_8011AFC4* rec) {
    return (char*)&rec->unk14;
}

void Unk_8011C070::func_8011B070() {
    u32 i;

    for (i = 0; i < count; i++) {
        Unk_8011AFC4* rec = records[i];
        switch (rec->unk1C) {
            case 0x10000:
                func_8011B824((Unk_8011C2DC*)rec);
                break;
            case 0x20000:
                func_8011B814((Unk_8011C26C*)rec);
                break;
            case 0x30000:
                func_8011B780((Unk_8011C19C*)rec);
                break;
            case 0x70000:
                func_8011B6B4((Unk_8011C34C*)rec);
                break;
            case 0x40000:
                func_8011B6A4((Unk_8011B00C*)rec);
                break;
            case 0x50000:
                func_8011B5C4((Unk_8011C0CC*)rec);
                break;
            case 0x60000:
                func_8011B804((Unk_8011C13C*)rec);
                break;
        }
    }
    while (count != 0) {
        delete records[--count];
    }
    if (capacity != 0) {
        if (records != NULL) {
            delete[] records;
        }
        records = NULL;
    }
}

// Deletes the records no effect was made from (unk4 clear), filling each gap from the end.
static inline void purgeUnused(Unk_8011C070* db) {
    u32 i = 0;

    while (TRUE) {
        if (i >= db->count) {
            break;
        }
        if (db->records[i]->unk4 != 0) {
            i++;
        } else {
            db->count--;
            delete db->records[i];
            db->records[i] = db->records[db->count];
        }
    }
}

void Unk_8011C070::func_8011B21C() {
    u32 i;

    purgeUnused(this);
    for (i = 0; i < count; i++) {
        Unk_8011AFC4* rec = records[i];
        switch (rec->unk1C) {
            case 0x10000:
                func_8011B82C((Unk_8011C2DC*)rec);
                break;
            case 0x20000:
                func_8011B81C((Unk_8011C26C*)rec);
                break;
            case 0x30000:
                func_8011B3E8((Unk_8011C19C*)rec);
                break;
            case 0x70000:
                func_8011B4B8((Unk_8011C34C*)rec);
                break;
            case 0x40000:
                func_8011B6AC((Unk_8011B00C*)rec);
                break;
            case 0x50000:
                func_8011B618((Unk_8011C0CC*)rec);
                break;
            case 0x60000:
                func_8011B80C((Unk_8011C13C*)rec);
                break;
        }
    }
}

#ifdef NON_MATCHING
// differs: D_8006AB04 loads and the 20s scheduled differently
void Unk_8011C070::func_8011B3E8(Unk_8011C19C* rec) {
    Unk_800B46D8* res = D_801272D0;
    Unk_800CAA20* handle;

    rec->unk10 = (s32)res->func_800C8D94(rec->unk6C);
    rec->unkC = (s32)D_801272D0->func_800C8FF8(rec->unk6C);
    handle = (Unk_800CAA20*)res->func_800CAA20(NULL, 0, 0, 0x800, D_8006AB04->unk10);
    ((Unk_8012480C*)handle->unk3C)->func_80123340((Unk_80123340*)D_8006AB04->unk48->unk6C, D_8006AB04->unk48->unk78, 20, 20);
    D_80129590->lists[2].func_8011C8D8(handle);
    rec->unk8 = (s32)handle;
}
#else
INCLUDE_ASM("src/seg2/tu_E3450", func_8011B3E8);
#endif

#ifdef NON_MATCHING
// differs: saved-register order; D_8006AB04 loads scheduled differently
void Unk_8011C070::func_8011B4B8(Unk_8011C34C* rec) {
    Unk_800B46D8* res = D_801272D0;
    u32 i;

    rec->unk10 = (s32)res->func_800C8D94(rec->unk20);
    rec->unkC = (s32)D_801272D0->func_800C8FF8(rec->unk20);
    rec->handles = new Unk_800CAA20*[rec->count];
    for (i = 0; i < rec->count; i++) {
        Unk_800CAA20* handle = (Unk_800CAA20*)res->func_800CAA20(NULL, 0, 0, 0x1000, D_8006AB04->unk10);
        *handle->unk3C = D_8006AB04->unk48->unk6C;
        D_80129590->lists[5].func_8011C8D8(handle);
        rec->handles[i] = handle;
    }
}
#else
INCLUDE_ASM("src/seg2/tu_E3450", func_8011B4B8);
#endif

void Unk_8011C070::func_8011B5C4(Unk_8011C0CC* rec) {
    Unk_800CAA20* handle = (Unk_800CAA20*)rec->unk8;
    rec->unk8 = 0;
    D_801272D0->func_800CA9D4((Unk_800C87D8*)handle, (Unk_800C79C0*)func_800F5120(D_80128710, rec->unk20), 0, 0);
}

#ifdef NON_MATCHING
// differs: D_8006AB04->unk10 loaded after the 15
void Unk_8011C070::func_8011B618(Unk_8011C0CC* rec) {
    Unk_800B46D8* res = D_801272D0;
    Unk_800CAA20* handle;

    handle = (Unk_800CAA20*)res->func_800CAA20((Unk_800C79C0*)func_800F5120(D_80128710, rec->unk20), 0, 0, 15, D_8006AB04->unk10);
    D_80129590->lists[1].func_8011C7F4(recordName(rec), handle);
    rec->unk8 = (s32)handle;
}
#else
INCLUDE_ASM("src/seg2/tu_E3450", func_8011B618);
#endif

void Unk_8011C070::func_8011B6A4(Unk_8011B00C* rec) {
}

void Unk_8011C070::func_8011B6AC(Unk_8011B00C* rec) {
}

void Unk_8011C070::func_8011B6B4(Unk_8011C34C* rec) {
    Unk_800B46D8* res = D_801272D0;
    u32 i;

    res->func_800C8EE8(rec->unk20, (Unk_800034F8*)rec->unk10);
    res->func_800CA83C(rec->unk20, (Unk_80002BC8*)rec->unkC);
    for (i = 0; i < rec->count; i++) {
        res->func_800CA9D4((Unk_800C87D8*)rec->handles[i], NULL, 0, 0);
        rec->handles[i] = NULL;
    }
    if (rec->handles != NULL) {
        delete[] rec->handles;
    }
    rec->handles = NULL;
}

void Unk_8011C070::func_8011B780(Unk_8011C19C* rec) {
    Unk_800CAA20* handle = (Unk_800CAA20*)rec->unk8;
    Unk_800B46D8* res = D_801272D0;

    rec->unk8 = 0;
    res->func_800C8EE8(rec->unk6C, (Unk_800034F8*)rec->unk10);
    res->func_800CA83C(rec->unk6C, (Unk_80002BC8*)rec->unkC);
    res->func_800CA9D4((Unk_800C87D8*)handle, NULL, 0, 0);
}

void Unk_8011C070::func_8011B804(Unk_8011C13C* rec) {
}

void Unk_8011C070::func_8011B80C(Unk_8011C13C* rec) {
}

void Unk_8011C070::func_8011B814(Unk_8011C26C* rec) {
}

void Unk_8011C070::func_8011B81C(Unk_8011C26C* rec) {
}

void Unk_8011C070::func_8011B824(Unk_8011C2DC* rec) {
}

void Unk_8011C070::func_8011B82C(Unk_8011C2DC* rec) {
}

void Unk_8011C070::func_8011B834() {
    purgeUnused(this);
}

// Grows the record array by 20.
static inline void growRecords(Unk_8011C070* db) {
    Unk_8011AFC4** old = db->records;

    db->records = new Unk_8011AFC4*[db->capacity + 20];
    if (db->capacity != 0) {
        memcpy(db->records, old, db->capacity * sizeof(Unk_8011AFC4*));
        if (old != NULL) {
            delete[] old;
        }
    }
    db->capacity += 20;
}

// Names a new record and appends it.
static inline void addRecord(Unk_8011C070* db, Unk_8011AFC4* rec, const char* name) {
    func_8000D2FC(recordName(rec), name);
    if (db->count == db->capacity) {
        growRecords(db);
    }
    db->records[db->count] = rec;
    db->count++;
}

Unk_8011C2DC* Unk_8011C070::func_8011B8D8(const char* name) {
    Unk_8011C2DC* rec = new Unk_8011C2DC;
    addRecord(this, rec, name);
    return rec;
}

Unk_8011C26C* Unk_8011C070::func_8011B9A8(const char* name) {
    Unk_8011C26C* rec = new Unk_8011C26C;
    addRecord(this, rec, name);
    return rec;
}

Unk_8011C13C* Unk_8011C070::func_8011BA78(const char* name) {
    Unk_8011C13C* rec = new Unk_8011C13C;
    addRecord(this, rec, name);
    return rec;
}

Unk_8011C34C* Unk_8011C070::func_8011BB48(const char* name) {
    Unk_8011C34C* rec = new Unk_8011C34C;
    addRecord(this, rec, name);
    return rec;
}

Unk_8011C19C* Unk_8011C070::func_8011BC18(const char* name) {
    Unk_8011C19C* rec = new Unk_8011C19C;
    addRecord(this, rec, name);
    return rec;
}

Unk_8011C0CC* Unk_8011C070::func_8011BCE8(const char* name) {
    Unk_8011C0CC* rec = new Unk_8011C0CC;
    addRecord(this, rec, name);
    return rec;
}

Unk_8011B00C* Unk_8011C070::func_8011BDB8(const char* name) {
    Unk_8011B00C* rec = new Unk_8011B00C;
    addRecord(this, rec, name);
    return rec;
}

void Unk_8011C070::func_8011BE88(Unk_8011AFC4* rec, const char* name) {
    addRecord(this, rec, name);
}

Unk_8011AFC4* Unk_8011C070::func_8011BF40(const char* name) {
    u32 i;

    for (i = 0; i < count; i++) {
        if (func_8000D374(name, (char*)&records[i]->unk14) == 0) {
            return records[i];
        }
    }
    return NULL;
}

void Unk_8011C070::func_8011BFD4() {
    growRecords(this);
}

void Unk_8011C070::func_8011C048() {
}

#ifdef NON_MATCHING
// differs: rename pending (_._12Unk_8011C070)
Unk_8011C070::~Unk_8011C070() {
    D_80129580 = NULL;
}
#else
INCLUDE_ASM("src/seg2/tu_E3450", func_8011C050);
#endif

Unk_8011C070::Unk_8011C070() {
    records = NULL;
    count = 0;
    capacity = 0;
    D_80129580 = this;
}
