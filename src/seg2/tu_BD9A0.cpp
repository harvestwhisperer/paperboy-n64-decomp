#include "common.h"
#include "types/unk_80128FD8.h"
#include "types/unk_800F7678.h"
#include "types/unk_800B9300.h"
#include "types/unk_800B49A4.h"
#include "types/unk_800B4860.h"
#include "types/game.h"
#include "src/seg2/tu_94AA0.h"
#include "src/seg2/tu_967F0.h"
#include "src/seg2/tu_97030.h"
#include "src/seg2/tu_A2C70.h"
#include "src/seg2/tu_CA860.h"
#include "src/seg2/tu_D0250.h"
#include "PR/os_libc.h"

// Adds `obj` to the slot's objects, taking it out of its previous slot's (after the first).
#ifdef NON_MATCHING
void Unk_800F7678_Entry::func_800F55C0(Unk_800B9300* obj) {  // differs: the search loop and the array growth are laid out differently (0x18 bytes shorter)
    D_80128720->dirty = 1;
    Unk_800F7678_Entry* prev = obj->func_80100DB8();
    u32 i = 1;
    if (prev != NULL) {
        D_80128720->dirty = 1;
        for (; i < prev->objCountA; i++) {
            Unk_800B9300** p = &prev->objsA[i];
            if (*p == obj) {
                memcpy(p, p + 1, (prev->objCountA - i - 1) * sizeof(Unk_800B9300*));
                prev->objCountA--;
                break;
            }
        }
    }
    if (objCountA == objCapA) {
        Unk_800B9300** old = objsA;
        objsA = new Unk_800B9300*[objCountA + 20];
        if (old != NULL) {
            memcpy(objsA, old, objCapA * sizeof(Unk_800B9300*));
            delete[] old;
        }
        objCapA += 20;
    }
    objsA[objCountA] = obj;
    objCountA++;
    obj->func_80100DC4(this);
}
#else
INCLUDE_ASM("src/seg2/tu_BD9A0", func_800F55C0);
#endif

// Adds `obj` to the slot's second list, taking it out of its previous slot's.
#ifdef NON_MATCHING
void Unk_800F7678_Entry::func_800F5708(Unk_800B9300* obj) {  // differs: the search loop and the array growth are laid out differently
    D_80128720->dirty = 1;
    Unk_800F7678_Entry* prev = obj->func_80100DB8();
    if (prev != NULL) {
        D_80128720->dirty = 1;
        for (u32 i = 0; i < prev->objCountB; i++) {
            Unk_800B9300** p = &prev->objsB[i];
            if (*p == obj) {
                memcpy(p, p + 1, (prev->objCountB - i - 1) * sizeof(Unk_800B9300*));
                obj->func_80100DC4(NULL);
                prev->objCountB--;
                break;
            }
        }
    }
    if (objCountB == objCapB) {
        Unk_800B9300** old = objsB;
        objsB = new Unk_800B9300*[objCountB + 20];
        if (old != NULL) {
            memcpy(objsB, old, objCapB * sizeof(Unk_800B9300*));
            delete[] old;
        }
        objCapB += 20;
    }
    objsB[objCountB] = obj;
    objCountB++;
    obj->func_80100DC4(this);
}
#else
INCLUDE_ASM("src/seg2/tu_BD9A0", func_800F5708);
#endif

// A paper delivered to a subscriber's house: "NICE" / "DELIVERY", 250 points, message
// 0x47 to the house's objects and the player, sound 0xAB.
void Unk_800F7678_Entry::func_800F5858() {
    if (delivered == 0 && bonus == 0 && subscriber != 0) {
        D_80128FD8->func_80105EB4("NICE");
        D_80127330->unk68 += 250;
        D_80127330->unk88 += 250;
        ((Unk_800B49A4*)D_801274D0)->func_800CFA4C(D_80127498, D_80127330);
        func_800DE6AC(D_80128010, 1);
        func_80107500((u8*)D_80128FD8 + 0x520, "DELIVERY", 250, D_80127498);
        for (u32 i = 0; i < objCountA; i++) {
            Unk_800B9300* o = objsA[i];
            o->func_801018B4(0x47);
        }
        ((Unk_800B9300*)D_80128FD8)->func_800FB8D0(0x47);
        D_80128720->dirty = 1;
        delivered = 1;
        func_800F5E20(0xAB);
        for (u32 j = 0; j < objCountA; j++) {
            Unk_800B9300* o = objsA[j];
            o->func_801006EC();
        }
        func_800DBFD0(D_80127AD0);
    }
}

// A paper thrown `dist` feet into the house: the distance's text ("PERFECT" up to 30 feet),
// 500 points and the sound of its rank, message 0x48, sound 0xAC.
void Unk_800F7678_Entry::func_800F59C4(f32 dist) {
    if (delivered == 0 && bonus == 0 && subscriber != 0) {
        char text[0x18];
        s32 rank;
        if (dist > 30.0f) {
            D_80128FD8->vfunc44(0xF0);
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
        D_80128FD8->func_80105EB4(text);
        D_80127330->unk68 += 500;
        D_80127330->unk88 += 500;
        ((Unk_800B49A4*)D_801274D0)->func_800CFA4C(D_80127494 + rank, D_80127330);
        func_800DE6AC(D_80128010, 1);
        func_80107500((u8*)D_80128FD8 + 0x520, "PERFECT", 500, D_80127494 + rank);
        for (u32 i = 0; i < objCountA; i++) {
            Unk_800B9300* o = objsA[i];
            o->func_801018B4(0x48);
        }
        ((Unk_800B9300*)D_80128FD8)->func_800FB8D0(0x48);
        D_80128720->dirty = 1;
        delivered = 1;
        bonus = 1;
        func_800F5E20(0xAC);
        for (u32 j = 0; j < objCountA; j++) {
            Unk_800B9300* o = objsA[j];
            o->func_801006EC();
        }
        func_800DBFD0(D_80127AD0);
    }
}

// Hides the house's objects not shown today: flags 1/2/4 (subscribers) and 0x10/0x20
// (others) in each object's unkCC; the first object's 0x10/0x20 are ignored.
#ifdef NON_MATCHING
void Unk_800F7678_Entry::func_800F5CF8() {  // differs: the flag tests' branch layout
    s32 skip = D_8006AB10->unk20;
    for (u32 i = 0; i < objCountA; i++) {
        Unk_800B9300* obj = objsA[i];
        u16 f = obj->unkCC;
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
            obj->func_800FA530();
            obj->func_800FA3DC();
            obj->vfunc40();
        }
    }
}
#else
INCLUDE_ASM("src/seg2/tu_BD9A0", func_800F5CF8);
#endif

// Plays sound `id` on the objects.
void Unk_800F7678_Entry::func_800F5E20(s32 id) {
    for (u32 i = 0; i < objCountA; i++) {
        Unk_800B9300* o = objsA[i];
        o->vfunc44(id);
    }
}

void Unk_800F7678_Entry::func_800F5E98(s32 id) {
    for (u32 i = 0; i < objCountA; i++) {
        Unk_800B9300* o = objsA[i];
        o->vfunc43(id);
    }
}
