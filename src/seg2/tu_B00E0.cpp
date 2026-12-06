#ifdef NON_MATCHING
#pragma implementation "unk_800E84B4.h"
#endif
#include "common.h"
#include "types/game.h"
#include "types/unk_800B6950.h"
#include "types/unk_800E84B4.h"
#include "src/seg2/tu_94390.h"
#include "src/seg2/tu_A2C70.h"
#include "src/seg2/tu_B00E0.h"

INCLUDE_RODATA("src/seg2/tu_B00E0", D_800B77E0);

#ifdef NON_MATCHING
// The cheat functions: inline members in this order (their literals come here), emitted by
// #pragma implementation after the ordinary functions in reverse order, as the ROM has them.
// Turns a cheat of the same group off (its entry and its flag) when this one is turned on.
static inline void exclude(Unk_800E84B4* cheats, const char* name, s32* flag, s32 on) {
    Unk_800E8FE4* e = cheats->func_800E85D0(name);
    if (e != NULL && on) {
        e->enabled = !on;
        *flag = !on;
    }
}

// GameSubContext's level name (a call: inlined, the copy's source is not a constant).
static inline void setName(GameSubContext* sub, const char* name) {
    strcpy(sub->unk110, name);
}

// NOFPS.
inline void Unk_800E84B4::func_800E8FAC(s32 on) {  // differs: matches; needs its atlas name (func_800E8FAC__12Unk_800E84B4l)
    D_8006AB10->unk138 = !on;
}

// JUMBLE: off SCREAM, THUNK.
inline void Unk_800E84B4::func_800E8F18(s32 on) {  // differs: matches; needs its atlas name (func_800E8F18__12Unk_800E84B4l)
    Unk_800E84B4* cheats = D_80128620;
    cheats->jumble = on;
    exclude(cheats, "SCREAM", &cheats->scream, on);
    exclude(cheats, "THUNK", &cheats->thunk, on);
    cheats->func_800E801C();
}

// SCREAM: off JUMBLE, THUNK.
inline void Unk_800E84B4::func_800E8E84(s32 on) {  // differs: matches; needs its atlas name (func_800E8E84__12Unk_800E84B4l)
    Unk_800E84B4* cheats = D_80128620;
    cheats->scream = on;
    exclude(cheats, "JUMBLE", &cheats->jumble, on);
    exclude(cheats, "THUNK", &cheats->thunk, on);
    cheats->func_800E801C();
}

// THUNK: off JUMBLE, SCREAM.
inline void Unk_800E84B4::func_800E8DF0(s32 on) {  // differs: matches; needs its atlas name (func_800E8DF0__12Unk_800E84B4l)
    Unk_800E84B4* cheats = D_80128620;
    cheats->thunk = on;
    exclude(cheats, "JUMBLE", &cheats->jumble, on);
    exclude(cheats, "SCREAM", &cheats->scream, on);
    cheats->func_800E801C();
}

// MOON.
inline void Unk_800E84B4::func_800E8DE0(s32 on) {  // differs: matches; needs its atlas name (func_800E8DE0__12Unk_800E84B4l)
    D_80128620->moon = on;
}

// WAKING: off RUSH.
inline void Unk_800E84B4::func_800E8D78(s32 on) {  // differs: matches; needs its atlas name (func_800E8D78__12Unk_800E84B4l)
    Unk_800E84B4* cheats = D_80128620;
    cheats->waking = on;
    exclude(cheats, "RUSH", &cheats->rush, on);
    cheats->func_800E801C();
}

// RUSH: off WAKING.
inline void Unk_800E84B4::func_800E8D10(s32 on) {  // differs: matches; needs its atlas name (func_800E8D10__12Unk_800E84B4l)
    Unk_800E84B4* cheats = D_80128620;
    cheats->rush = on;
    exclude(cheats, "WAKING", &cheats->waking, on);
    cheats->func_800E801C();
}

// ALLJUMP: off GOFAST.
inline void Unk_800E84B4::func_800E8CA8(s32 on) {  // differs: matches; needs its atlas name (func_800E8CA8__12Unk_800E84B4l)
    Unk_800E84B4* cheats = D_80128620;
    cheats->allJump = on;
    exclude(cheats, "GOFAST", &cheats->goFast, on);
    cheats->func_800E801C();
}

// GOFAST: off ALLJUMP.
inline void Unk_800E84B4::func_800E8C40(s32 on) {  // differs: matches; needs its atlas name (func_800E8C40__12Unk_800E84B4l)
    Unk_800E84B4* cheats = D_80128620;
    cheats->goFast = on;
    exclude(cheats, "ALLJUMP", &cheats->allJump, on);
    cheats->func_800E801C();
}

// SIDES: off FRONTS, BACKWARD, RANDOM.
inline void Unk_800E84B4::func_800E8B80(s32 on) {  // differs: matches; needs its atlas name (func_800E8B80__12Unk_800E84B4l)
    Unk_800E84B4* cheats = D_80128620;
    cheats->sides = on;
    exclude(cheats, "FRONTS", &cheats->fronts, on);
    exclude(cheats, "BACKWARD", &cheats->backward, on);
    exclude(cheats, "RANDOM", &cheats->random, on);
    cheats->func_800E801C();
}

// FRONTS: off SIDES, BACKWARD, RANDOM.
inline void Unk_800E84B4::func_800E8AC0(s32 on) {  // differs: matches; needs its atlas name (func_800E8AC0__12Unk_800E84B4l)
    Unk_800E84B4* cheats = D_80128620;
    cheats->fronts = on;
    exclude(cheats, "SIDES", &cheats->sides, on);
    exclude(cheats, "BACKWARD", &cheats->backward, on);
    exclude(cheats, "RANDOM", &cheats->random, on);
    cheats->func_800E801C();
}

// BACKWARD: off SIDES, FRONTS, RANDOM.
void Unk_800E84B4::func_800E7D00(s32 on) {  // differs: matches; its literals need the inline cheat functions before it
    Unk_800E84B4* cheats = D_80128620;
    cheats->backward = on;
    exclude(cheats, "SIDES", &cheats->sides, on);
    exclude(D_80128620, "FRONTS", &cheats->fronts, on);
    exclude(D_80128620, "RANDOM", &cheats->random, on);
    cheats->func_800E801C();
}

// RANDOM: off FRONTS, SIDES, BACKWARD.
void Unk_800E84B4::func_800E7DC8(s32 on) {  // differs: matches; its literals need the inline cheat functions before it
    Unk_800E84B4* cheats = D_80128620;
    cheats->random = on;
    exclude(cheats, "FRONTS", &cheats->fronts, on);
    exclude(D_80128620, "SIDES", &cheats->sides, on);
    exclude(D_80128620, "BACKWARD", &cheats->backward, on);
    cheats->func_800E801C();
}

// LITTLE.
inline void Unk_800E84B4::func_800E8AB0(s32 on) {  // differs: matches; needs its atlas name (func_800E8AB0__12Unk_800E84B4l)
    D_80128620->little = on;
}

// MAGOO.
inline void Unk_800E84B4::func_800E8AA0(s32 on) {  // differs: matches; needs its atlas name (func_800E8AA0__12Unk_800E84B4l)
    D_80128620->magoo = on;
}

// SUNDAY.
inline void Unk_800E84B4::func_800E8A90(s32 on) {  // differs: matches; needs its atlas name (func_800E8A90__12Unk_800E84B4l)
    D_80128620->sunday = on;
}

inline void Unk_800E84B4::func_800E8A80(s32 on) {  // differs: matches; needs its atlas name (func_800E8A80__12Unk_800E84B4l)
    D_80128620->unk23C = on;
}

// PWRBST.
inline void Unk_800E84B4::func_800E8A70(s32 on) {  // differs: matches; needs its atlas name (func_800E8A70__12Unk_800E84B4l)
    D_80128620->pwrBst = on;
}

// INVINC.
inline void Unk_800E84B4::func_800E8A60(s32 on) {  // differs: matches; needs its atlas name (func_800E8A60__12Unk_800E84B4l)
    D_80128620->invinc = on;
}

// MAXSUBS: GameSubContext::unk5EC 30, or -1 when off.
inline void Unk_800E84B4::func_800E8A38(s32 on) {  // differs: matches; needs its atlas name (func_800E8A38__12Unk_800E84B4l)
    if (on) {
        D_8006AB10->unk5EC = 30;
    } else {
        D_8006AB10->unk5EC = -1;
    }
}

// NOBUNDLE.
inline void Unk_800E84B4::func_800E8A28(s32 on) {  // differs: matches; needs its atlas name (func_800E8A28__12Unk_800E84B4l)
    D_80128620->noBundle = on;
}

// UNTIMED.
inline void Unk_800E84B4::func_800E8A14(s32 on) {  // differs: matches; needs its atlas name (func_800E8A14__12Unk_800E84B4l)
    D_8006AB10->unkC8 = !on;
}

inline void Unk_800E84B4::func_800E8A04(s32 on) {  // differs: matches; needs its atlas name (func_800E8A04__12Unk_800E84B4l)
    D_8006AB10->unk120 = on;
}

inline void Unk_800E84B4::func_800E89F4(s32 value) {  // differs: matches; needs its atlas name (func_800E89F4__12Unk_800E84B4l)
    D_8006AB10->unkCC = value;
}

inline void Unk_800E84B4::func_800E89E4(s32 value) {  // differs: matches; needs its atlas name (func_800E89E4__12Unk_800E84B4l)
    D_8006AB10->unkD0 = value;
}

inline void Unk_800E84B4::func_800E89D4(s32 on) {  // differs: matches; needs its atlas name (func_800E89D4__12Unk_800E84B4l)
    D_80128620->unk22C = on;
}

inline void Unk_800E84B4::func_800E89C4(s32 on) {  // differs: matches; needs its atlas name (func_800E89C4__12Unk_800E84B4l)
    D_80128620->unk230 = on;
}

inline void Unk_800E84B4::func_800E89B4(s32 on) {  // differs: matches; needs its atlas name (func_800E89B4__12Unk_800E84B4l)
    D_80128620->unk234 = on;
}

inline void Unk_800E84B4::func_800E89A4(s32 value) {  // differs: matches; needs its atlas name (func_800E89A4__12Unk_800E84B4l)
    D_8006AB10->unk160 = value;
}

// OBVIOUS: GameSubContext::unk120, the level "TT1" and its UI item "LV1".
inline void Unk_800E84B4::func_800E893C(s32 on) {  // differs: matches; needs its atlas name (func_800E893C__12Unk_800E84B4l)
    GameSubContext* sub = D_8006AB10;
    sub->unk120 = on;
    sub->func_80008B88();
    sub->func_80008938();
    setName(sub, "TT1");
    Unk_800B6950* ui = D_80128010;
    // Unk_800B6950::unk5C (tu_A2C70's class; the field is reported, not added here).
    *(s32*)((u8*)ui + 0x5C) = D_80127310->func_800CC3B8("LV1");
}

// HEADLINE: a run of general headlines (GameSubContext::unk18) and the HEADLINE entry's flag.
inline void Unk_800E84B4::func_800E88F4(s32 on) {  // differs: matches; needs its atlas name (func_800E88F4__12Unk_800E84B4l)
    Unk_800E8FE4* e;
    D_8006AB10->unk18 = on;
    e = D_80128620->func_800E85D0("HEADLINE");
    if (e != NULL) {
        e->enabled = on;
    }
}
#else
INCLUDE_RODATA("src/seg2/tu_B00E0", D_800B77E8);

INCLUDE_RODATA("src/seg2/tu_B00E0", D_800B77F0);

INCLUDE_RODATA("src/seg2/tu_B00E0", D_800B77F8);

INCLUDE_RODATA("src/seg2/tu_B00E0", D_800B7800);

INCLUDE_RODATA("src/seg2/tu_B00E0", D_800B7808);

INCLUDE_RODATA("src/seg2/tu_B00E0", D_800B7810);

INCLUDE_RODATA("src/seg2/tu_B00E0", D_800B7818);

INCLUDE_RODATA("src/seg2/tu_B00E0", D_800B7820);

INCLUDE_ASM("src/seg2/tu_B00E0", func_800E7D00);

INCLUDE_RODATA("src/seg2/tu_B00E0", D_800B7828);

INCLUDE_RODATA("src/seg2/tu_B00E0", D_800B7834);

INCLUDE_RODATA("src/seg2/tu_B00E0", D_800B783C);

INCLUDE_RODATA("src/seg2/tu_B00E0", D_800B7844);

INCLUDE_RODATA("src/seg2/tu_B00E0", D_800B7848);

INCLUDE_RODATA("src/seg2/tu_B00E0", D_800B784C);

INCLUDE_ASM("src/seg2/tu_B00E0", func_800E7DC8);
#endif

// Whether the name is one of the table's cheats.
static inline s32 isCheat(const char* name) {
    u32 i;
    for (i = 0; i < UNK_800E84B4_CHEATS; i++) {
        if (strcmp(D_801284B0[i].name, name) == 0) {
            return TRUE;
        }
    }
    return FALSE;
}

// Whether the named cheat has been entered.
static inline s32 isEntered(Unk_800E84B4* cheats, const char* name) {
    u32 i;
    for (i = 0; i < cheats->count; i++) {
        Unk_800E8FE4* e = (Unk_800E8FE4*)((u32)(i * sizeof(Unk_800E8FE4)) + (u32)cheats->entries);
        Unk_800E84B4_Cheat* cheat = &D_801284B0[e->index];
        if (strcmp(cheat->name, name) == 0) {
            return TRUE;
        }
    }
    return FALSE;
}

// Enters a cheat by name (once; 0 if it is no cheat or there is no room).
#ifdef NON_MATCHING
s32 Unk_800E84B4::func_800E7E90(const char* name, const char* text) {  // differs: the entered-check loop adds 4 to its offset instead of using it as the displacement
    s32 hidden = TRUE;

    if (!isCheat(name)) {
        return 0;
    }
    if (isEntered(this, name)) {
        return 0;
    }
    u32 n = count;
    if (n >= UNK_800E84B4_CHEATS) {
        return 0;
    }
    (n + entries)->index = func_800E8550(name);
    (count + entries)->unk4 = hidden;
    (count + entries)->enabled = TRUE;
    if (!hidden) {
        (count + entries)->func_800E8448(text);
    }
    count++;
    return TRUE;
}
#else
INCLUDE_ASM("src/seg2/tu_B00E0", func_800E7E90);
#endif

INCLUDE_ASM("src/seg2/tu_B00E0", func_800E801C);

INCLUDE_RODATA("src/seg2/tu_B00E0", D_800B7878);

INCLUDE_RODATA("src/seg2/tu_B00E0", D_800B787C);

INCLUDE_RODATA("src/seg2/tu_B00E0", D_800B7880);

Unk_800E84B4_Cheat* Unk_800E84B4::func_800E82D0(s32 index) {
    return &D_801284B0[index];
}

// Turns every entered cheat off and forgets them.
#ifdef NON_MATCHING
void Unk_800E84B4::func_800E82E4() {  // differs: entries[i] is strength-reduced to a pointer; the ROM adds an offset to this
    s32 i;

    for (i = 0; i < UNK_800E84B4_CHEATS; i++) {
        if (entries[i].index != -1) {
            void (*apply)(s32) = D_801284B0[entries[i].index].apply;
            if (apply != NULL) {
                apply(0);
            }
        }
        entries[i].index = -1;
        entries[i].unk4 = 1;
        entries[i].enabled = 0;
    }
    count = 0;
}
#else
INCLUDE_ASM("src/seg2/tu_B00E0", func_800E82E4);
#endif

#ifdef NON_MATCHING
s32 Unk_800E84B4::func_800E83A4(const char* name) {  // differs: the loop adds 4 to its offset instead of using it as the displacement
    return isEntered(this, name);
}
#else
INCLUDE_ASM("src/seg2/tu_B00E0", func_800E83A4);
#endif

void Unk_800E84B4::func_800E8438() {
}

void Unk_800E84B4::func_800E8440() {
    count = 0;
}

void Unk_800E8FE4::func_800E8448(const char* name) {
    strcpy(this->name, name);
}

Unk_800E84B4::~Unk_800E84B4() {
    D_80128620 = NULL;
}

Unk_800E84B4::Unk_800E84B4() : count(0) {
    D_80128620 = this;
    unk22C = 0;
    unk230 = 0;
    unk234 = 0;
    noBundle = 0;
    unk23C = 0;
    pwrBst = 0;
    invinc = 0;
    jumble = 0;
    scream = 0;
    thunk = 0;
    moon = 0;
    waking = 0;
    rush = 0;
    allJump = 0;
    goFast = 0;
    sides = 0;
    fronts = 0;
    backward = 0;
    random = 0;
    little = 0;
    magoo = 0;
    sunday = 0;
}

// The table index of the named cheat (-1: none).
s32 Unk_800E84B4::func_800E8550(const char* name) {
    u32 i;
    for (i = 0; i < UNK_800E84B4_CHEATS; i++) {
        if (strcmp(D_801284B0[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

Unk_800E8FE4* Unk_800E84B4::func_800E85B8(s32 index) {
    return &entries[index];
}

// The entry of the named cheat (NULL: not entered).
#ifdef NON_MATCHING
Unk_800E8FE4* Unk_800E84B4::func_800E85D0(const char* name) {  // differs: entries[i] is strength-reduced to a pointer; the ROM adds an offset to this
    u32 i;
    for (i = 0; i < count; i++) {
        Unk_800E84B4_Cheat* cheat = &D_801284B0[entries[i].index];
        if (strcmp(cheat->name, name) == 0) {
            return &entries[i];
        }
    }
    return NULL;
}
#else
INCLUDE_ASM("src/seg2/tu_B00E0", func_800E85D0);
#endif

Unk_800E84B4_Cheat* Unk_800E84B4::func_800E8674(s32 index) {
    return &D_801284B0[index];
}

// The table's record of the named cheat (NULL: none).
Unk_800E84B4_Cheat* Unk_800E84B4::func_800E8688(const char* name) {
    u32 i;
    for (i = 0; i < UNK_800E84B4_CHEATS; i++) {
        if (strcmp(D_801284B0[i].name, name) == 0) {
            return &D_801284B0[i];
        }
    }
    return NULL;
}

Unk_800E84B4_Cheat* Unk_800E84B4::func_800E86F0(const char* name) {
    u32 i;
    for (i = 0; i < UNK_800E84B4_CHEATS; i++) {
        if (strcmp(D_801284B0[i].name, name) == 0) {
            return &D_801284B0[i];
        }
    }
    return NULL;
}

Unk_800E84B4_Cheat* Unk_800E84B4::func_800E8758(const char* name) {
    return func_800E86F0(name);
}

Unk_800E84B4_Cheat* Unk_800E84B4::func_800E8774(const char* name) {
    return func_800E8688(name);
}

#ifdef NON_MATCHING
s32 Unk_800E84B4::func_800E8790(const char* name) {  // differs: the loop adds 4 to its offset instead of using it as the displacement
    return isEntered(this, name);
}
#else
INCLUDE_ASM("src/seg2/tu_B00E0", func_800E8790);
#endif

s32 Unk_800E84B4::func_800E8824(const char* name) {
    u32 i;
    for (i = 0; i < UNK_800E84B4_CHEATS; i++) {
        if (strcmp(D_801284B0[i].name, name) == 0) {
            return TRUE;
        }
    }
    return FALSE;
}

s32 Unk_800E84B4::func_800E888C(const char* name) {
    u32 i;
    for (i = 0; i < UNK_800E84B4_CHEATS; i++) {
        if (strcmp(D_801284B0[i].name, name) == 0) {
            return TRUE;
        }
    }
    return FALSE;
}

#ifndef NON_MATCHING
INCLUDE_ASM("src/seg2/tu_B00E0", func_800E88F4);

INCLUDE_ASM("src/seg2/tu_B00E0", func_800E893C);

INCLUDE_ASM("src/seg2/tu_B00E0", func_800E89A4);

INCLUDE_ASM("src/seg2/tu_B00E0", func_800E89B4);

INCLUDE_ASM("src/seg2/tu_B00E0", func_800E89C4);

INCLUDE_ASM("src/seg2/tu_B00E0", func_800E89D4);

INCLUDE_ASM("src/seg2/tu_B00E0", func_800E89E4);

INCLUDE_ASM("src/seg2/tu_B00E0", func_800E89F4);

INCLUDE_ASM("src/seg2/tu_B00E0", func_800E8A04);

INCLUDE_ASM("src/seg2/tu_B00E0", func_800E8A14);

INCLUDE_ASM("src/seg2/tu_B00E0", func_800E8A28);

INCLUDE_ASM("src/seg2/tu_B00E0", func_800E8A38);

INCLUDE_ASM("src/seg2/tu_B00E0", func_800E8A60);

INCLUDE_ASM("src/seg2/tu_B00E0", func_800E8A70);

INCLUDE_ASM("src/seg2/tu_B00E0", func_800E8A80);

INCLUDE_ASM("src/seg2/tu_B00E0", func_800E8A90);

INCLUDE_ASM("src/seg2/tu_B00E0", func_800E8AA0);

INCLUDE_ASM("src/seg2/tu_B00E0", func_800E8AB0);

INCLUDE_ASM("src/seg2/tu_B00E0", func_800E8AC0);

INCLUDE_ASM("src/seg2/tu_B00E0", func_800E8B80);

INCLUDE_ASM("src/seg2/tu_B00E0", func_800E8C40);

INCLUDE_ASM("src/seg2/tu_B00E0", func_800E8CA8);

INCLUDE_ASM("src/seg2/tu_B00E0", func_800E8D10);

INCLUDE_ASM("src/seg2/tu_B00E0", func_800E8D78);

INCLUDE_ASM("src/seg2/tu_B00E0", func_800E8DE0);

INCLUDE_ASM("src/seg2/tu_B00E0", func_800E8DF0);

INCLUDE_ASM("src/seg2/tu_B00E0", func_800E8E84);

INCLUDE_ASM("src/seg2/tu_B00E0", func_800E8F18);

INCLUDE_ASM("src/seg2/tu_B00E0", func_800E8FAC);

// The entry's destructor and constructor (inline in unk_800E84B4.h): matches; need their atlas
// names (_._12Unk_800E8FE4, __12Unk_800E8FE4), emitted here by #pragma implementation.
INCLUDE_ASM("src/seg2/tu_B00E0", func_800E8FC0);

INCLUDE_ASM("src/seg2/tu_B00E0", func_800E8FE4);
#endif
