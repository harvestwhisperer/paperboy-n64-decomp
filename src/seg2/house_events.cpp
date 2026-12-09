#include "common.h"
#include "types/player.h"
#include "types/route.h"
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
