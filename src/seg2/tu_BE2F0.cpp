#include "common.h"
#include "types/unk_800F7678.h"
#include "types/unk_800F537C.h"
#include "types/unk_800B9300.h"
#include "types/unk_800B4860.h"
#include "types/game.h"
#include "src/main/tu_DD50.h"
#include "src/seg2/tu_8F360.h"
#include "src/seg2/tu_94AA0.h"
#include "src/seg2/tu_A80B0.h"
#include "src/seg2/tu_CA860.h"
#include "src/seg2/tu_BE2F0.h"
#include "PR/os_libc.h"

// The index of `house` on the route.
u8 func_800F5F10(Unk_800F7678_Entry* house) {
    return D_80128720->func_800F6EE0(house) & 0xFF;
}

// Whether the house has the key `name` with value `value`.
s32 Unk_800F7678_Entry::func_800F5F3C(const char* name, s32 value) {
    for (u32 i = 0; i < keyCount; i++) {
        Unk_800F7678_Key* key = &keys[i];
        if (key->value == value && func_8000D374(name, key->name) == 0) {
            return TRUE;
        }
    }
    return FALSE;
}

// Whether an object with the day flags `f` is shown at this house: 1/2/4 at a subscriber's,
// 0x10/0x20 at the others.
#ifdef NON_MATCHING
s32 Unk_800F7678_Entry::func_800F5FD0(s32 f) {  // differs: the subscriber word's register
    s32 sub = subscriber;
    s32 other = sub == 0;
    s32 shown;
    if (sub && (f & 1)) {
        shown = TRUE;
    } else if (other && (f & 0x10)) {
        shown = TRUE;
    } else if (sub && (f & 2)) {
        shown = TRUE;
    } else if (other && (f & 0x20)) {
        shown = TRUE;
    } else if (sub && (f & 4)) {
        shown = TRUE;
    } else {
        shown = FALSE;
        if (other) {
            shown = (f & 0x20) != 0;
        }
    }
    return shown;
}
#else
INCLUDE_ASM("src/seg2/tu_BE2F0", func_800F5FD0);
#endif

s32 Unk_800F7678_Entry::func_800F6040(s32 f) {
    s32 sub = subscriber;
    s32 other = sub == 0;
    if (sub && (f & 1)) {
        return TRUE;
    }
    if (other && (f & 0x10)) {
        return TRUE;
    }
    if (sub && (f & 2)) {
        return TRUE;
    }
    if (other && (f & 0x20)) {
        return TRUE;
    }
    if (sub && (f & 4)) {
        return TRUE;
    }
    if (other && (f & 0x20)) {
        return TRUE;
    }
    return FALSE;
}

// Whether `obj` is the house's first object (the house itself).
s32 Unk_800F7678_Entry::func_800F60BC(Unk_800B9300* obj) {
    return objsA[0] == obj;
}

void Unk_800F7678_Entry::func_800F60D0(const char* name) {
    if (this->name != NULL) {
        delete[] this->name;
        this->name = NULL;
    }
    if (name != NULL && *name != '\0') {
        this->name = new char[strlen(name) + 1];
        strcpy(this->name, name);
    }
}

Unk_800B9300* Unk_800F7678_Entry::func_800F6144(s32 i) {
    return objsA[i];
}

// Makes the house a subscriber's or not; its objects' variable 0x31 follows.
#ifdef NON_MATCHING
void Unk_800F7678_Entry::func_800F615C(u32 sub) {  // differs: the variable's value: the ROM keeps the s8 of sub != 0 differently
    subscriber = sub;
    for (u32 i = 0; i < objCountA; i++) {
        Unk_800B9300* o = objsA[i];
        if (o->script != NULL && o->func_80101078(0x31) != 0) {
            o->func_80101030(0x31, (s8)(sub != 0));
        }
    }
    D_80128720->dirty = 1;
}
#else
INCLUDE_ASM("src/seg2/tu_BE2F0", func_800F615C);
#endif

// Message 0x4D to the house's objects.
void Unk_800F7678_Entry::func_800F6200() {
    for (u32 i = 0; i < objCountA; i++) {
        Unk_800B9300* o = objsA[i];
        o->func_801018B4(0x4D);
    }
}

// Message 0x4C to the house's objects.
void Unk_800F7678_Entry::func_800F625C() {
    for (u32 i = 0; i < objCountA; i++) {
        Unk_800B9300* o = objsA[i];
        o->func_801018B4(0x4C);
    }
}

// A subscriber's house damaged (once): the player's vfunc43 0x29, message 0x49.
void Unk_800F7678_Entry::func_800F62B8() {
    Unk_800F7678* route = D_80128720;
    if (subscriber != 0 && damaged == 0) {
        ((Unk_800B8BC8*)D_80128FD8)->vfunc43(0x29);
        route->dirty = 1;
        for (u32 i = 0; i < objCountA; i++) {
            Unk_800B9300* o = objsA[i];
            o->func_801018B4(0x49);
        }
        damaged = 1;
    }
}

// The player's sound 0xF0.
void Unk_800F7678_Entry::func_800F6368() {
    ((Unk_800B8BC8*)D_80128FD8)->vfunc44(0xF0);
}

// The house's rank for a score of `pct` percent: 0..2 for a subscriber, 0..1 otherwise.
#ifdef NON_MATCHING
s32 Unk_800F7678_Entry::func_800F639C(s32 pct) {  // differs: branch layout of the two ranks
    if (subscriber != 0) {
        s32 r = pct / 33;
        if (r >= 3) {
            r = 2;
        }
        return r;
    }
    return pct >= 51;
}
#else
INCLUDE_ASM("src/seg2/tu_BE2F0", func_800F639C);
#endif

// Sets variable `key` of the house's objects to `value`.
void Unk_800F7678_Entry::func_800F63E8(s32 key, s8 value) {
    for (u32 i = 0; i < objCountA; i++) {
        Unk_800B9300* o = objsA[i];
        if (o->script != NULL && o->func_80101078(key) != 0) {
            o->func_80101030(key, value);
        }
    }
}

// Message `key` to the house's objects.
void Unk_800F7678_Entry::func_800F6480(s32 key) {
    for (u32 i = 0; i < objCountA; i++) {
        Unk_800B9300* o = objsA[i];
        o->func_801018B4(key);
    }
}

void Unk_800F7678_Entry::func_800F64E8() {
    for (u32 i = 0; i < objCountA; i++) {
        Unk_800B9300* o = objsA[i];
        o->func_801006EC();
    }
}

// Empties the house: its objects leave it, its keys go.
void Unk_800F7678_Entry::func_800F6540() {
    inUse = 0;
    D_80128720->dirty = 1;
    for (u32 i = 0; i < objCountA; i++) {
        objsA[i]->func_80100DC4(NULL);
    }
    objCountA = 0;
    for (u32 j = 0; j < objCountB; j++) {
        objsB[j]->func_80100DC4(NULL);
    }
    objCountB = 0;
    keyCount = 0;
}

// Takes `obj` out of the second list.
#ifdef NON_MATCHING
void Unk_800F7678_Entry::func_800F65F8(Unk_800B9300* obj) {  // differs: the search loop's layout (0x10 bytes shorter)
    D_80128720->dirty = 1;
    for (u32 i = 0; i < objCountB; i++) {
        Unk_800B9300** p = &objsB[i];
        if (*p == obj) {
            memcpy(p, p + 1, (objCountB - i - 1) * sizeof(Unk_800B9300*));
            obj->func_80100DC4(NULL);
            objCountB--;
            return;
        }
    }
}
#else
INCLUDE_ASM("src/seg2/tu_BE2F0", func_800F65F8);
#endif

// Adds the key `name` = `value` (grown by 20).
void Unk_800F7678_Entry::func_800F6698(const char* name, s32 value) {
    if (keyCount == keyCap) {
        Unk_800F7678_Key* grown = new Unk_800F7678_Key[keyCount + 20];
        if (keyCap != 0) {
            memcpy(grown, keys, keyCap);
            if (keys != NULL) {
                delete[] keys;
            }
        }
        keys = grown;
        keyCap += 20;
    }
    func_8000D2FC(keys[keyCount].name, name);
    keys[keyCount].value = value;
    keyCount++;
}

// Takes `obj` out of the first list (after the house itself).
#ifdef NON_MATCHING
void Unk_800F7678_Entry::func_800F677C(Unk_800B9300* obj) {  // differs: the search loop's layout (0x18 bytes shorter)
    D_80128720->dirty = 1;
    for (u32 i = 1; i < objCountA; i++) {
        Unk_800B9300** p = &objsA[i];
        if (*p == obj) {
            memcpy(p, p + 1, (objCountA - i - 1) * sizeof(Unk_800B9300*));
            objCountA--;
            return;
        }
    }
}
#else
INCLUDE_ASM("src/seg2/tu_BE2F0", func_800F677C);
#endif

void Unk_800F7678_Entry::func_800F680C() {
    if (objCapA != 0) {
        Unk_800B9300** p = objsA;
        objCountA = 0;
        objCapA = 0;
        if (p != NULL) {
            delete[] p;
        }
    }
    if (objCapB != 0) {
        Unk_800B9300** p = objsB;
        objCountB = 0;
        objCapB = 0;
        if (p != NULL) {
            delete[] p;
        }
    }
    if (keyCap != 0) {
        Unk_800F7678_Key* p = keys;
        keyCount = 0;
        keyCap = 0;
        if (p != NULL) {
            delete[] p;
        }
    }
}

// Joins the objects its keys name (child objects, flag 0x20) and sets its objects up.
#ifdef NON_MATCHING
void Unk_800F7678_Entry::func_800F6898() {  // differs: one instruction scheduled differently
    Unk_800F7678* route = D_80128720;
    Unk_800F537C* db = (Unk_800F537C*)D_80128710;
    for (u32 i = 0; i < keyCount; i++) {
        Unk_800F7678_Key* key = &keys[i];
        Unk_800B8BC8* o = db->func_800F4DB8(key->name, key->value);
        if (o != NULL && ((o->flags >> 5) & 1)) {
            route->func_800F7628(this, (Unk_800B9300*)o);
        }
    }
    func_800F615C(subscriber);
    func_800F63E8(0x2C, 0x4B);
    func_800F63E8(0x4B, 1);
}
#else
INCLUDE_ASM("src/seg2/tu_BE2F0", func_800F6898);
#endif

void Unk_800F7678_Entry::func_800F6974() {
}

asm(".globl func_800F697C\n.set func_800F697C, _._18Unk_800F7678_Entry\n");
Unk_800F7678_Entry::~Unk_800F7678_Entry() {
    if (name != NULL) {
        delete[] name;
    }
}

Unk_800F7678_Entry::Unk_800F7678_Entry() {
    subscriber = 0;
    delivered = 0;
    bonus = 0;
    damaged = 0;
    inUse = 0;
    objCountA = 0;
    objCapA = 0;
    objsA = NULL;
    objCountB = 0;
    objCapB = 0;
    objsB = NULL;
    keyCount = 0;
    keyCap = 0;
    keys = NULL;
    name = NULL;
    objCount = 0;
    for (u32 i = 0; i < 2; i++) {
        objs[i] = NULL;
    }
}

// func_800F76DC, inlined into the route's loops.
static inline Unk_800F7678_Entry* houseAt(Unk_800F7678* route, u32 i) {
    u8 k = i;
    if (k >= route->count) {
        k = 0;
    }
    return route->order[k];
}

// Counts the houses (subscribers, delivered, damaged) and the delivery percentages when
// anything changed, until the route is finished.
#ifdef NON_MATCHING
void Unk_800F7678::func_800F6A30() {  // differs: the order of the counters' stores
    if (dirty != 0 && finished == 0) {
        u32 n = count;
        damagedCount = 0;
        total = 0;
        subscribers = 0;
        delivered = 0;
        deliveredSubs = 0;
        for (u32 i = 0; i < n; i++) {
            Unk_800F7678_Entry* h = order[i];
            if (h->damaged != 0) {
                damagedCount++;
            }
            total++;
            if (h->subscriber != 0) {
                subscribers++;
            }
            if (h->delivered != 0) {
                delivered++;
                if (h->subscriber != 0) {
                    deliveredSubs++;
                }
            }
        }
        if (subscribers != 0) {
            subPct = deliveredSubs * 100 / subscribers;
            pct = subscribers * 100 / total;
        } else {
            subPct = 0;
            pct = 0;
        }
        dirty = 0;
    }
}
#else
INCLUDE_ASM("src/seg2/tu_BE2F0", func_800F6A30);
#endif

// Counts like func_800F6A30 from saved data (`save[0]` set), then marks `n` saved houses
// subscribed in D_801282B0's table.
#ifdef NON_MATCHING
void Unk_800F7678::func_800F6BA0(u8 n, s32* save) {  // differs: the save-table loop and the empty count loop
    damagedCount = 0;
    total = 0;
    subscribers = 0;
    delivered = 0;
    deliveredSubs = 0;
    if (save[0] != 0) {
        u32 c = count;
        for (u32 i = 0; i < c; i++) {
            Unk_800F7678_Entry* h = order[i];
            if (h->damaged != 0) {
                damagedCount++;
            }
            total++;
            if (h->subscriber != 0) {
                subscribers++;
            }
            if (h->delivered != 0) {
                delivered++;
                if (h->subscriber != 0) {
                    deliveredSubs++;
                }
            }
        }
        if (subscribers != 0) {
            subPct = deliveredSubs * 100 / subscribers;
            pct = subscribers * 100 / total;
        } else {
            subPct = 0;
            pct = 0;
        }
    }
    u32 m = D_801282B0->pad0[0x2C];
    for (u32 j = 0; j < n && j < m; j++) {
        save[j + 1] |= 0x40000000;
    }
    *(s32*)&D_801282B0->pad64[0x63C - 0x64] = n;
    for (u32 k = 1; k < m; k++) {
    }
}
#else
INCLUDE_ASM("src/seg2/tu_BE2F0", func_800F6BA0);
#endif

// The end of the route: subscribers are added for good percentages (by the thresholds), and
// at least one house stays a subscriber's.
void Unk_800F7678::func_800F6D74() {
    func_800F6A30();
    finished = 1;
    D_8006AB10->unkF4 = 0;
    if ((u32)pct < 100) {
        if (mode != 0) {
            s8 p = pct;
            if (p >= thresholds[0]) {
                func_800F6FD8();
                if (p >= thresholds[1]) {
                    func_800F6FD8();
                    if (p >= thresholds[2]) {
                        func_800F6FD8();
                        if (p >= thresholds[3]) {
                            func_800F6FD8();
                        }
                    }
                }
            }
        } else {
            func_800F6A30();
            s32 subs = subscribers;
            func_800F6A30();
            s8 lost = subs - deliveredSubs;
            if (thresholds[0] >= lost) {
                func_800F6FD8();
                if (thresholds[1] >= lost) {
                    func_800F6FD8();
                    if (thresholds[2] >= lost) {
                        func_800F6FD8();
                        if (thresholds[3] >= lost) {
                            func_800F6FD8();
                        }
                    }
                }
            }
        }
    }
    if (func_800F7054() == 0) {
        func_800F6FD8();
    }
}

void Unk_800F7678::func_800F6EC4(s32 i, s8 value) {
    thresholds[i] = value;
}

s8 Unk_800F7678::func_800F6ED0(s32 i) {
    return thresholds[i];
}

// The index of `house` on the route (-1 for none).
#ifdef NON_MATCHING
u32 Unk_800F7678::func_800F6EE0(Unk_800F7678_Entry* house) {  // differs: the index register at the return
    u32 i = -1;
    if (house != NULL) {
        for (i = 0; i < count; i++) {
            if (houseAt(this, i) == house) {
                break;
            }
        }
    }
    return i;
}
#else
INCLUDE_ASM("src/seg2/tu_BE2F0", func_800F6EE0);
#endif

// The house with the key `name` = `value`.
Unk_800F7678_Entry* Unk_800F7678::func_800F6F38(const char* name, s32 value) {
    for (u32 i = 0; i < count; i++) {
        Unk_800F7678_Entry* h = houseAt(this, i);
        if (h->func_800F5F3C(name, value) != 0) {
            return h;
        }
    }
    return NULL;
}

// Makes the first house that is not a subscriber's one.
void Unk_800F7678::func_800F6FD8() {
    GameSubContext* sub = D_8006AB10;
    for (u32 i = 0; i < count; i++) {
        Unk_800F7678_Entry* h = houseAt(this, i);
        if (h->subscriber == 0) {
            h->func_800F615C(1);
            sub->unkF4++;
            return;
        }
    }
}

// Whether any house is a subscriber's.
s32 Unk_800F7678::func_800F7054() {
    for (u32 i = 0; i < count; i++) {
        if (houseAt(this, i)->subscriber != 0) {
            return TRUE;
        }
    }
    return FALSE;
}

// Hides the objects not shown today, house by house.
void Unk_800F7678::func_800F70A8() {
    for (u32 i = 0; i < count; i++) {
        houseAt(this, i)->func_800F5CF8();
    }
}

// Makes the first `n` houses subscribers'.
#ifdef NON_MATCHING
void Unk_800F7678::func_800F7114(u8 n) {  // differs: the empty loop after the subscriptions
    func_800F6A30();
    for (u32 i = 0; i < n && i < count; i++) {
        houseAt(this, i)->func_800F615C(1);
    }
    for (u32 j = 0; j < count; j++) {
    }
}
#else
INCLUDE_ASM("src/seg2/tu_BE2F0", func_800F7114);
#endif

// Saves the houses' subscriptions (bit 30 of save[1 + i]; bit 31 marks the entry).
#ifdef NON_MATCHING
void Unk_800F7678::func_800F71BC(s32* save) {  // differs: the save words' bit packing
    func_800F6A30();
    s32* p = save + 1;
    for (u32 i = 0; i < count; i++) {
        *p = (*p & ~0x40000000) | ((func_800F76DC(i)->subscriber & 1) << 30) | 0x80000000;
        p++;
    }
    s32 r = D_8006AB10->func_80008C68();
    if (r == 1) {
        save[0] = r;
    }
}
#else
INCLUDE_ASM("src/seg2/tu_BE2F0", func_800F71BC);
#endif

// Loads the houses' subscriptions (none saved: the level's first ones).
#ifdef NON_MATCHING
void Unk_800F7678::func_800F727C(s32* save) {  // differs: the load loop's pointers
    func_800F6A30();
    if (save[0] == 0) {
        func_800F7114(D_80127330->levels[D_8006AB10->unkE4]->func_800CDE18());
        return;
    }
    s32* p = save + 1;
    Unk_800F7678_Entry** h = order;
    for (u32 i = 0; i < count; i++) {
        h[i]->func_800F615C((*p++ << 1) >> 31);
    }
}
#else
INCLUDE_ASM("src/seg2/tu_BE2F0", func_800F727C);
#endif

// Counts like func_800F6A30 from saved data.
#ifdef NON_MATCHING
void Unk_800F7678::func_800F7344(s32 unused, s32* save) {  // differs: the order of the counters' stores
    damagedCount = 0;
    total = 0;
    subscribers = 0;
    delivered = 0;
    deliveredSubs = 0;
    if (save[0] != 0) {
        u32 n = count;
        for (u32 i = 0; i < n; i++) {
            Unk_800F7678_Entry* h = order[i];
            if (h->damaged != 0) {
                damagedCount++;
            }
            total++;
            if (h->subscriber != 0) {
                subscribers++;
            }
            if (h->delivered != 0) {
                delivered++;
                if (h->subscriber != 0) {
                    deliveredSubs++;
                }
            }
        }
        if (subscribers != 0) {
            subPct = deliveredSubs * 100 / subscribers;
            pct = subscribers * 100 / total;
        } else {
            subPct = 0;
            pct = 0;
        }
    }
}
#else
INCLUDE_ASM("src/seg2/tu_BE2F0", func_800F7344);
#endif

void Unk_800F7678::func_800F74A4(s32* save, s32 level) {
    if (save[0] == 0) {
        func_800F6BA0(D_80127330->levels[level]->func_800CDE18(), save);
    }
}

// `obj` leaves its house; the house's own object takes the house off the route.
void Unk_800F7678::func_800F7508(Unk_800B9300* obj) {
    Unk_800F7678_Entry* h = obj->func_80100DB8();
    if (h != NULL) {
        if (h->func_800F60BC(obj) != 0) {
            h->func_800F6540();
            h->inUse = 0;
            s32 n = count;
            for (s32 i = 0; i < n; i++) {
                if (order[i] == h) {
                    memcpy(&order[i], &order[i + 1], (n - i - 1) * sizeof(Unk_800F7678_Entry*));
                    break;
                }
            }
            dirty = 1;
            count--;
            return;
        }
        h->func_800F677C(obj);
    }
}

// Puts `obj` in `house`'s second list, or takes it out of its house's.
void Unk_800F7678::func_800F75D8(Unk_800F7678_Entry* house, Unk_800B8BC8* obj) {
    if (house != NULL) {
        house->func_800F5708((Unk_800B9300*)obj);
        return;
    }
    Unk_800F7678_Entry* h = ((Unk_800B9300*)obj)->func_80100DB8();
    if (h != NULL) {
        h->func_800F65F8((Unk_800B9300*)obj);
    }
}

// Puts `obj` in `house`'s first list, or takes it out of its house's.
void Unk_800F7678::func_800F7628(Unk_800F7678_Entry* house, Unk_800B9300* obj) {
    if (house != NULL) {
        house->func_800F55C0(obj);
        return;
    }
    Unk_800F7678_Entry* h = obj->func_80100DB8();
    if (h != NULL) {
        h->func_800F677C(obj);
    }
}

// A free house, added to the route.
Unk_800F7678_Entry* Unk_800F7678::func_800F7678() {
    dirty = 1;
    for (u32 i = 0; i < 32; i++) {
        if (houses[i].inUse == 0) {
            houses[i].inUse = 1;
            order[count] = &houses[i];
            count++;
            return &houses[i];
        }
    }
    return NULL;
}

// House `i` of the route (the first if out of range).
Unk_800F7678_Entry* Unk_800F7678::func_800F76DC(u8 i) {
    if (i >= count) {
        i = 0;
    }
    return order[i];
}

// Takes `house` off the route.
void Unk_800F7678::func_800F7708(Unk_800F7678_Entry* house) {
    house->func_800F6540();
    house->inUse = 0;
    for (s32 i = 0; i < count; i++) {
        if (order[i] == house) {
            memcpy(&order[i], &order[i + 1], (count - i - 1) * sizeof(Unk_800F7678_Entry*));
            break;
        }
    }
    dirty = 1;
    count--;
}

u8 Unk_800F7678::func_800F77A0() {
    return count;
}

void Unk_800F7678::func_800F77AC() {
    for (u32 i = 0; i < 32; i++) {
        houses[i].func_800F680C();
    }
    count = 0;
}

// Joins the houses' objects, then hides those not shown today.
void Unk_800F7678::func_800F7800() {
    for (u32 i = 0; i < count; i++) {
        Unk_800F7678_Entry* h = func_800F76DC(i);
        h->func_800F6898();
    }
    func_800F70A8();
}

// Reads the houses of the level `name` (`levels\<name>.scb`).
#ifdef NON_MATCHING
void Unk_800F7678::func_800F785C(const char* name) {  // differs: the path buffer's initialisation
    char base[0x10];
    char path[0x20] = "levels\\";
    for (u32 i = 0; i < 32; i++) {
        houses[i].func_800F6974();
    }
    func_8000D2C0(base, name);
    strcat(path, base);
    strcat(path, D_800B8B68);
    func_800C7180(path);
}
#else
INCLUDE_ASM("src/seg2/tu_BE2F0", func_800F785C);
#endif

INCLUDE_RODATA("src/seg2/tu_BE2F0", D_800B8B68);

asm(".globl func_800F7924\n.set func_800F7924, _._12Unk_800F7678\n");
Unk_800F7678::~Unk_800F7678() {
    D_80128720 = NULL;
}

#ifdef NON_MATCHING
Unk_800F7678::Unk_800F7678() {  // differs: the houses' construction loop and the stores around it
    count = 0;
    D_80128720 = this;
    thresholds[0] = 3;
    mode = 0;
    damagedCount = 0;
    dirty = 1;
    finished = 0;
    thresholds[1] = 2;
    thresholds[2] = 1;
    thresholds[3] = 0;
    unkB0C = 1;
}
#else
INCLUDE_ASM("src/seg2/tu_BE2F0", func_800F79A8);
#endif

asm(".globl func_800F7A40\n.set func_800F7A40, _._12Unk_800F7A64\n");
Unk_800F7A64::~Unk_800F7A64() {
}

Unk_800F7A64::Unk_800F7A64() {
    count = 0;
    items = NULL;
}

void Unk_800F7A64::func_800F7A74() {
    count = 0;
    if (items != NULL) {
        delete[] items;
        items = NULL;
    }
}

// Whether `v` is in the set.
#ifdef NON_MATCHING
s32 Unk_800F7A64::func_800F7AAC(s32 v) {  // differs: the search loop's layout
    for (s32 i = 0; i < count; i++) {
        if (items[i] == v) {
            return TRUE;
        }
    }
    return FALSE;
}
#else
INCLUDE_ASM("src/seg2/tu_BE2F0", func_800F7AAC);
#endif

// The index of `v` (count if absent).
#ifdef NON_MATCHING
s32 Unk_800F7A64::func_800F7AE8(s32 v) {  // differs: the search loop's layout
    s32 i;
    for (i = 0; i < count; i++) {
        if (items[i] == v) {
            break;
        }
    }
    return i;
}
#else
INCLUDE_ASM("src/seg2/tu_BE2F0", func_800F7AE8);
#endif

void Unk_800F7A64::func_800F7B20(s8 v, s8 i) {
    items[i] = v;
}

#ifdef NON_MATCHING
void Unk_800F7A64::func_800F7B38(s32 n) {  // differs: the count's store and the size's mask
    count = n;
    items = new s8[(u8)n];
}
#else
INCLUDE_ASM("src/seg2/tu_BE2F0", func_800F7B38);
#endif
