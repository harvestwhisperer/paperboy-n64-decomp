#include "common.h"
#include "types/player.h"
#include "types/route.h"
#include "types/object_desc_db.h"
#include "types/scripted_object.h"
#include "types/round_clock.h"
#include "types/level_table.h"
#include "types/game.h"
#include "src/seg2/level_table.h"
#include "src/seg2/game_settings.h"
#include "src/seg2/round_clock.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/player.h"
#include "src/seg2/newspaper.h"
#include "src/main/name_utils.h"
#include "src/seg2/route.h"
#include "PR/os_libc.h"
#include "ids/sounds.h"
#include "ids/tokens/obb.h"

// Adds `obj` to the slot's objects, taking it out of its previous slot's (after the first).
#ifdef NON_MATCHING
void House::addObject(ScriptedObject* obj) {  // differs: the search loop and the array growth are laid out differently (0x18 bytes shorter)
    gRoute->dirty = 1;
    House* prev = obj->getHouse();
    u32 i = 1;
    if (prev != NULL) {
        gRoute->dirty = 1;
        for (; i < prev->objCountA; i++) {
            ScriptedObject** p = &prev->objsA[i];
            if (*p == obj) {
                memcpy(p, p + 1, (prev->objCountA - i - 1) * sizeof(ScriptedObject*));
                prev->objCountA--;
                break;
            }
        }
    }
    if (objCountA == objCapA) {
        ScriptedObject** old = objsA;
        objsA = new ScriptedObject*[objCountA + 20];
        if (old != NULL) {
            memcpy(objsA, old, objCapA * sizeof(ScriptedObject*));
            delete[] old;
        }
        objCapA += 20;
    }
    objsA[objCountA] = obj;
    objCountA++;
    obj->setHouse(this);
}
#else
INCLUDE_ASM("src/seg2/house_events", addObject__5HouseP14ScriptedObject);
#endif

// Adds `obj` to the slot's second list, taking it out of its previous slot's.
#ifdef NON_MATCHING
void House::addChild(ScriptedObject* obj) {  // differs: the search loop and the array growth are laid out differently
    gRoute->dirty = 1;
    House* prev = obj->getHouse();
    if (prev != NULL) {
        gRoute->dirty = 1;
        for (u32 i = 0; i < prev->objCountB; i++) {
            ScriptedObject** p = &prev->objsB[i];
            if (*p == obj) {
                memcpy(p, p + 1, (prev->objCountB - i - 1) * sizeof(ScriptedObject*));
                obj->setHouse(NULL);
                prev->objCountB--;
                break;
            }
        }
    }
    if (objCountB == objCapB) {
        ScriptedObject** old = objsB;
        objsB = new ScriptedObject*[objCountB + 20];
        if (old != NULL) {
            memcpy(objsB, old, objCapB * sizeof(ScriptedObject*));
            delete[] old;
        }
        objCapB += 20;
    }
    objsB[objCountB] = obj;
    objCountB++;
    obj->setHouse(this);
}
#else
INCLUDE_ASM("src/seg2/house_events", addChild__5HouseP14ScriptedObject);
#endif

// A paper delivered to a subscriber's house: "NICE" / "DELIVERY", 250 points, message
// 0x47 to the house's objects and the player, sound 0xAB.
void House::deliver() {
    if (delivered == 0 && bonus == 0 && subscriber != 0) {
        gPlayer->showText("NICE");
        gLevelTable->unk68 += 250;
        gLevelTable->unk88 += 250;
        gRoundClock->addSeconds(gDeliveryTimeBonus);
        gUiManager->setTimeValue(1);
        func_80107500((u8*)gPlayer + 0x520, "DELIVERY", 250, gDeliveryTimeBonus);
        for (u32 i = 0; i < objCountA; i++) {
            ScriptedObject* o = objsA[i];
            o->signal(0x47);
        }
        gPlayer->handleEvent(OBB_EV_Delivery);
        gRoute->dirty = 1;
        delivered = 1;
        playSound(S_Delivery);
        for (u32 j = 0; j < objCountA; j++) {
            ScriptedObject* o = objsA[j];
            o->applyHouseMaterials();
        }
        gRoundHud->flashHighlight();
    }
}

// A paper thrown `dist` feet into the house: the distance's text ("PERFECT" up to 30 feet),
// 500 points and the sound of its rank, message 0x48, sound 0xAC.
void House::perfect(f32 dist) {
    if (delivered == 0 && bonus == 0 && subscriber != 0) {
        char text[0x18];
        s32 rank;
        if (dist > 30.0f) {
            gPlayer->playSound(0xF0);
        }
        rank = 0;
        if (dist > 90.0f) {
            sprintf(text, "PSYCHO! %d FT.", (s32)dist);
            rank = 10;
        } else if (dist > 80.0f) {
            sprintf(text, "GRAND! %d FT.", (s32)dist);
            rank = 6;
        } else if (dist > 70.0f) {
            sprintf(text, "MASSIVE! %d FT.", (s32)dist);
            rank = 5;
        } else if (dist > 60.0f) {
            sprintf(text, "HUGE! %d FT.", (s32)dist);
            rank = 4;
        } else if (dist > 50.0f) {
            sprintf(text, "WOW! %d FT.", (s32)dist);
            rank = 3;
        } else if (dist > 40.0f) {
            sprintf(text, "BIG! %d FT.", (s32)dist);
            rank = 2;
        } else if (dist > 30.0f) {
            sprintf(text, "LONG! %d FT", (s32)dist);
            rank = 1;
        } else {
            sprintf(text, "PERFECT");
        }
        gPlayer->showText(text);
        gLevelTable->unk68 += 500;
        gLevelTable->unk88 += 500;
        gRoundClock->addSeconds(gPerfectTimeBonus + rank);
        gUiManager->setTimeValue(1);
        func_80107500((u8*)gPlayer + 0x520, "PERFECT", 500, gPerfectTimeBonus + rank);
        for (u32 i = 0; i < objCountA; i++) {
            ScriptedObject* o = objsA[i];
            o->signal(0x48);
        }
        gPlayer->handleEvent(OBB_EV_Perfect);
        gRoute->dirty = 1;
        delivered = 1;
        bonus = 1;
        playSound(S_Perfect);
        for (u32 j = 0; j < objCountA; j++) {
            ScriptedObject* o = objsA[j];
            o->applyHouseMaterials();
        }
        gRoundHud->flashHighlight();
    }
}

// Hides the house's objects not shown today: flags 1/2/4 (subscribers) and 0x10/0x20
// (others) in each object's unkCC; the first object's 0x10/0x20 are ignored.
#ifdef NON_MATCHING
void House::hideNotToday() {  // differs: the flag tests' branch layout
    s32 skip = gGameSubContext->unk20;
    for (u32 i = 0; i < objCountA; i++) {
        ScriptedObject* obj = objsA[i];
        u16 f = obj->useFlags;
        if (i == 0) {
            f &= ~0x30;
        }
        if (skip != 0) {
            continue;
        }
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
        if (!shown) {
            obj->disappear();
            obj->setPassThrough();
            obj->retire();
        }
    }
}
#else
INCLUDE_ASM("src/seg2/house_events", hideNotToday__5House);
#endif

// Plays sound `id` on the objects.
void House::playSound(s32 id) {
    for (u32 i = 0; i < objCountA; i++) {
        ScriptedObject* o = objsA[i];
        o->playSound(id);
    }
}

void House::playBankSound(s32 id) {
    for (u32 i = 0; i < objCountA; i++) {
        ScriptedObject* o = objsA[i];
        o->playBankSound(id);
    }
}

// The index of `house` on the route.
u8 Route_HouseIndex(House* house) {
    return gRoute->indexOf(house) & 0xFF;
}

// Whether the house has the key `name` with value `value`.
s32 House::hasKey(const char* name, s32 value) {
    for (u32 i = 0; i < keyCount; i++) {
        HouseKey* key = &keys[i];
        if (key->value == value && Name8_ICompare(name, key->name) == 0) {
            return TRUE;
        }
    }
    return FALSE;
}

// Whether an object with the day flags `f` is shown at this house: 1/2/4 at a subscriber's,
// 0x10/0x20 at the others.
#ifdef NON_MATCHING
s32 House::isShownToday(s32 f) {  // differs: the subscriber word's register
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
INCLUDE_ASM("src/seg2/house_events", isShownToday__5Housel);
#endif

s32 House::isShownOnDay(s32 f) {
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
s32 House::isHouseObject(ScriptedObject* obj) {
    return objsA[0] == obj;
}

void House::setName(const char* name) {
    if (this->name != NULL) {
        delete[] this->name;
        this->name = NULL;
    }
    if (name != NULL && *name != '\0') {
        this->name = new char[strlen(name) + 1];
        strcpy(this->name, name);
    }
}

ScriptedObject* House::getObject(s32 i) {
    return objsA[i];
}

// Makes the house a subscriber's or not; its objects' variable 0x31 follows.
#ifdef NON_MATCHING
void House::setSubscriber(u32 sub) {  // differs: the variable's value: the ROM keeps the s8 of sub != 0 differently
    subscriber = sub;
    for (u32 i = 0; i < objCountA; i++) {
        ScriptedObject* o = objsA[i];
        if (o->script != NULL && o->hasVar(OBB_VAR_SUBSCRIBING) != 0) {
            o->setVar(OBB_VAR_SUBSCRIBING, (s8)(sub != 0));
        }
    }
    gRoute->dirty = 1;
}
#else
INCLUDE_ASM("src/seg2/house_events", setSubscriber__5HouseUl);
#endif

// Message 0x4D to the house's objects.
void House::bigStunt() {
    for (u32 i = 0; i < objCountA; i++) {
        ScriptedObject* o = objsA[i];
        o->signal(0x4D);
    }
}

// Message 0x4C to the house's objects.
void House::stunt() {
    for (u32 i = 0; i < objCountA; i++) {
        ScriptedObject* o = objsA[i];
        o->signal(0x4C);
    }
}

// A subscriber's house damaged (once): the player's vfunc43 0x29, message 0x49.
void House::damage() {
    Route* route = gRoute;
    if (subscriber != 0 && damaged == 0) {
        gPlayer->playBankSound(0x29);
        route->dirty = 1;
        for (u32 i = 0; i < objCountA; i++) {
            ScriptedObject* o = objsA[i];
            o->signal(0x49);
        }
        damaged = 1;
    }
}

// The player's sound 0xF0.
void House::playPlayerSound() {
    gPlayer->playSound(0xF0);
}

// The house's rank for a score of `pct` percent: 0..2 for a subscriber, 0..1 otherwise.
#ifdef NON_MATCHING
s32 House::getRank(s32 pct) {  // differs: branch layout of the two ranks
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
INCLUDE_ASM("src/seg2/house_events", getRank__5Housel);
#endif

// Sets variable `key` of the house's objects to `value`.
void House::setObjectsVar(s32 key, s8 value) {
    for (u32 i = 0; i < objCountA; i++) {
        ScriptedObject* o = objsA[i];
        if (o->script != NULL && o->hasVar(key) != 0) {
            o->setVar(key, value);
        }
    }
}

// Message `key` to the house's objects.
void House::sendEvent(s32 key) {
    for (u32 i = 0; i < objCountA; i++) {
        ScriptedObject* o = objsA[i];
        o->signal(key);
    }
}

void House::applyMaterials() {
    for (u32 i = 0; i < objCountA; i++) {
        ScriptedObject* o = objsA[i];
        o->applyHouseMaterials();
    }
}

// Empties the house: its objects leave it, its keys go.
void House::clear() {
    inUse = 0;
    gRoute->dirty = 1;
    for (u32 i = 0; i < objCountA; i++) {
        objsA[i]->setHouse(NULL);
    }
    objCountA = 0;
    for (u32 j = 0; j < objCountB; j++) {
        objsB[j]->setHouse(NULL);
    }
    objCountB = 0;
    keyCount = 0;
}

// Takes `obj` out of the second list.
#ifdef NON_MATCHING
void House::removeChild(ScriptedObject* obj) {  // differs: the search loop's layout (0x10 bytes shorter)
    gRoute->dirty = 1;
    for (u32 i = 0; i < objCountB; i++) {
        ScriptedObject** p = &objsB[i];
        if (*p == obj) {
            memcpy(p, p + 1, (objCountB - i - 1) * sizeof(ScriptedObject*));
            obj->setHouse(NULL);
            objCountB--;
            return;
        }
    }
}
#else
INCLUDE_ASM("src/seg2/house_events", removeChild__5HouseP14ScriptedObject);
#endif

// Adds the key `name` = `value` (grown by 20).
void House::addKey(const char* name, s32 value) {
    if (keyCount == keyCap) {
        HouseKey* grown = new HouseKey[keyCount + 20];
        if (keyCap != 0) {
            memcpy(grown, keys, keyCap);
            if (keys != NULL) {
                delete[] keys;
            }
        }
        keys = grown;
        keyCap += 20;
    }
    Name8_ToBaseName(keys[keyCount].name, name);
    keys[keyCount].value = value;
    keyCount++;
}

// Takes `obj` out of the first list (after the house itself).
#ifdef NON_MATCHING
void House::removeObject(ScriptedObject* obj) {  // differs: the search loop's layout (0x18 bytes shorter)
    gRoute->dirty = 1;
    for (u32 i = 1; i < objCountA; i++) {
        ScriptedObject** p = &objsA[i];
        if (*p == obj) {
            memcpy(p, p + 1, (objCountA - i - 1) * sizeof(ScriptedObject*));
            objCountA--;
            return;
        }
    }
}
#else
INCLUDE_ASM("src/seg2/house_events", removeObject__5HouseP14ScriptedObject);
#endif

void House::freeLists() {
    if (objCapA != 0) {
        ScriptedObject** p = objsA;
        objCountA = 0;
        objCapA = 0;
        if (p != NULL) {
            delete[] p;
        }
    }
    if (objCapB != 0) {
        ScriptedObject** p = objsB;
        objCountB = 0;
        objCapB = 0;
        if (p != NULL) {
            delete[] p;
        }
    }
    if (keyCap != 0) {
        HouseKey* p = keys;
        keyCount = 0;
        keyCap = 0;
        if (p != NULL) {
            delete[] p;
        }
    }
}

// Joins the objects its keys name (child objects, flag 0x20) and sets its objects up.
#ifdef NON_MATCHING
void House::joinObjects() {  // differs: one instruction scheduled differently
    Route* route = gRoute;
    ObjectDescDb* db = gObjectDescDb;
    for (u32 i = 0; i < keyCount; i++) {
        HouseKey* key = &keys[i];
        GameObject* o = db->findObject(key->name, key->value);
        if (o != NULL && ((o->flags >> 5) & 1)) {
            route->attachObject(this, (ScriptedObject*)o);
        }
    }
    setSubscriber(subscriber);
    setObjectsVar(0x2C, 0x4B);
    setObjectsVar(0x4B, 1);
}
#else
INCLUDE_ASM("src/seg2/house_events", joinObjects__5House);
#endif

void House::func_800F6974() {
}

House::~House() {
    if (name != NULL) {
        delete[] name;
    }
}

House::House() {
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
