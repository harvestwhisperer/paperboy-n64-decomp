#pragma implementation "cheat_codes.h"
#include "common.h"
#include "types/game.h"
#include "types/ui_manager.h"
#include "types/cheat_codes.h"
#include "src/seg2/object_name_table.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/cheat_codes.h"
#include "types/ui_element.h"

INCLUDE_RODATA("src/seg2/cheat_codes", D_800B77E0);

// The cheat functions: inline members in this order (their literals come here), emitted by
// #pragma implementation after the ordinary functions in reverse order, as the ROM has them.
// Turns a cheat of the same group off (its entry and its flag) when this one is turned on.
static inline void exclude(CheatCodes* cheats, const char* name, s32* flag, s32 on) {
    CheatEntry* e = cheats->findEntry(name);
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
inline void CheatCodes::cheatNoFps(s32 on) {
    gGameSubContext->unk138 = !on;
}

// JUMBLE: off SCREAM, THUNK.
inline void CheatCodes::cheatJumble(s32 on) {
    CheatCodes* cheats = gCheatCodes;
    cheats->jumble = on;
    exclude(cheats, "SCREAM", &cheats->scream, on);
    exclude(cheats, "THUNK", &cheats->thunk, on);
    cheats->showCodes();
}

// SCREAM: off JUMBLE, THUNK.
inline void CheatCodes::cheatScream(s32 on) {
    CheatCodes* cheats = gCheatCodes;
    cheats->scream = on;
    exclude(cheats, "JUMBLE", &cheats->jumble, on);
    exclude(cheats, "THUNK", &cheats->thunk, on);
    cheats->showCodes();
}

// THUNK: off JUMBLE, SCREAM.
inline void CheatCodes::cheatThunk(s32 on) {
    CheatCodes* cheats = gCheatCodes;
    cheats->thunk = on;
    exclude(cheats, "JUMBLE", &cheats->jumble, on);
    exclude(cheats, "SCREAM", &cheats->scream, on);
    cheats->showCodes();
}

// MOON.
inline void CheatCodes::cheatMoon(s32 on) {
    gCheatCodes->moon = on;
}

// WAKING: off RUSH.
inline void CheatCodes::cheatWaking(s32 on) {
    CheatCodes* cheats = gCheatCodes;
    cheats->waking = on;
    exclude(cheats, "RUSH", &cheats->rush, on);
    cheats->showCodes();
}

// RUSH: off WAKING.
inline void CheatCodes::cheatRush(s32 on) {
    CheatCodes* cheats = gCheatCodes;
    cheats->rush = on;
    exclude(cheats, "WAKING", &cheats->waking, on);
    cheats->showCodes();
}

// ALLJUMP: off GOFAST.
inline void CheatCodes::cheatAllJump(s32 on) {
    CheatCodes* cheats = gCheatCodes;
    cheats->allJump = on;
    exclude(cheats, "GOFAST", &cheats->goFast, on);
    cheats->showCodes();
}

// GOFAST: off ALLJUMP.
inline void CheatCodes::cheatGoFast(s32 on) {
    CheatCodes* cheats = gCheatCodes;
    cheats->goFast = on;
    exclude(cheats, "ALLJUMP", &cheats->allJump, on);
    cheats->showCodes();
}

// SIDES: off FRONTS, BACKWARD, RANDOM.
inline void CheatCodes::cheatSides(s32 on) {
    CheatCodes* cheats = gCheatCodes;
    cheats->sides = on;
    exclude(cheats, "FRONTS", &cheats->fronts, on);
    exclude(cheats, "BACKWARD", &cheats->backward, on);
    exclude(cheats, "RANDOM", &cheats->random, on);
    cheats->showCodes();
}

// FRONTS: off SIDES, BACKWARD, RANDOM.
inline void CheatCodes::cheatFronts(s32 on) {
    CheatCodes* cheats = gCheatCodes;
    cheats->fronts = on;
    exclude(cheats, "SIDES", &cheats->sides, on);
    exclude(cheats, "BACKWARD", &cheats->backward, on);
    exclude(cheats, "RANDOM", &cheats->random, on);
    cheats->showCodes();
}

// BACKWARD: off SIDES, FRONTS, RANDOM.
void CheatCodes::cheatBackward(s32 on) {
    CheatCodes* cheats = gCheatCodes;
    cheats->backward = on;
    exclude(cheats, "SIDES", &cheats->sides, on);
    exclude(gCheatCodes, "FRONTS", &cheats->fronts, on);
    exclude(gCheatCodes, "RANDOM", &cheats->random, on);
    cheats->showCodes();
}

// RANDOM: off FRONTS, SIDES, BACKWARD.
void CheatCodes::cheatRandom(s32 on) {
    CheatCodes* cheats = gCheatCodes;
    cheats->random = on;
    exclude(cheats, "FRONTS", &cheats->fronts, on);
    exclude(gCheatCodes, "SIDES", &cheats->sides, on);
    exclude(gCheatCodes, "BACKWARD", &cheats->backward, on);
    cheats->showCodes();
}

// LITTLE.
inline void CheatCodes::cheatLittle(s32 on) {
    gCheatCodes->little = on;
}

// MAGOO.
inline void CheatCodes::cheatMagoo(s32 on) {
    gCheatCodes->magoo = on;
}

// SUNDAY.
inline void CheatCodes::cheatSunday(s32 on) {
    gCheatCodes->sunday = on;
}

inline void CheatCodes::func_800E8A80(s32 on) {
    gCheatCodes->unk23C = on;
}

// PWRBST.
inline void CheatCodes::cheatPwrBst(s32 on) {
    gCheatCodes->pwrBst = on;
}

// INVINC.
inline void CheatCodes::cheatInvinc(s32 on) {
    gCheatCodes->invinc = on;
}

// MAXSUBS: GameSubContext::unk5EC 30, or -1 when off.
inline void CheatCodes::cheatMaxSubs(s32 on) {
    if (on) {
        gGameSubContext->unk5EC = 30;
    } else {
        gGameSubContext->unk5EC = -1;
    }
}

// NOBUNDLE.
inline void CheatCodes::cheatNoBundle(s32 on) {
    gCheatCodes->noBundle = on;
}

// UNTIMED.
inline void CheatCodes::cheatUntimed(s32 on) {
    gGameSubContext->unkC8 = !on;
}

inline void CheatCodes::func_800E8A04(s32 on) {
    gGameSubContext->unk120 = on;
}

inline void CheatCodes::func_800E89F4(s32 value) {
    gGameSubContext->unkCC = value;
}

inline void CheatCodes::func_800E89E4(s32 value) {
    gGameSubContext->unkD0 = value;
}

inline void CheatCodes::func_800E89D4(s32 on) {
    gCheatCodes->unk22C = on;
}

inline void CheatCodes::func_800E89C4(s32 on) {
    gCheatCodes->unk230 = on;
}

inline void CheatCodes::func_800E89B4(s32 on) {
    gCheatCodes->unk234 = on;
}

inline void CheatCodes::func_800E89A4(s32 value) {
    gGameSubContext->unk160 = value;
}

// OBVIOUS: GameSubContext::unk120, the level "TT1" and its UI item "LV1".
inline void CheatCodes::cheatObvious(s32 on) {
    GameSubContext* sub = gGameSubContext;
    sub->unk120 = on;
    sub->resetUnlockedLevels();
    sub->updateUnlockedLevels();
    ::setName(sub, "TT1");
    UiManager* ui = gUiManager;
    ui->unk5C = (UiElement*)gObjectNameTable->find("LV1");
}

// HEADLINE: a run of general headlines (GameSubContext::unk18) and the HEADLINE entry's flag.
inline void CheatCodes::cheatHeadline(s32 on) {
    CheatEntry* e;
    gGameSubContext->unk18 = on;
    e = gCheatCodes->findEntry("HEADLINE");
    if (e != NULL) {
        e->enabled = on;
    }
}

// Whether the name is one of the table's cheats.
static inline s32 isCheat(const char* name) {
    u32 i;
    for (i = 0; i < UNK_800E84B4_CHEATS; i++) {
        if (strcmp(gCheatTable[i].name, name) == 0) {
            return TRUE;
        }
    }
    return FALSE;
}

// Whether the named cheat has been entered.
static inline s32 isEntered(CheatCodes* cheats, const char* name) {
    u32 i;
    for (i = 0; i < cheats->count; i++) {
        CheatEntry* e = (CheatEntry*)((u32)(i * sizeof(CheatEntry)) + (u32)cheats->entries);
        CheatCodes_Cheat* cheat = &gCheatTable[e->index];
        if (strcmp(cheat->name, name) == 0) {
            return TRUE;
        }
    }
    return FALSE;
}

// Enters a cheat by name (once; 0 if it is no cheat or there is no room).
#ifdef NON_MATCHING
s32 CheatCodes::enterCheat(const char* name, const char* text) {  // differs: the entered-check loop adds 4 to its offset instead of using it as the displacement
    s32 hidden = TRUE;

    if (!::isCheat(name)) {
        return 0;
    }
    if (::isEntered(this, name)) {
        return 0;
    }
    u32 n = count;
    if (n >= UNK_800E84B4_CHEATS) {
        return 0;
    }
    (n + entries)->index = findIndex(name);
    (count + entries)->unk4 = hidden;
    (count + entries)->enabled = TRUE;
    if (!hidden) {
        (count + entries)->setName(text);
    }
    count++;
    return TRUE;
}
#else
INCLUDE_ASM("src/seg2/cheat_codes", enterCheat__10CheatCodesPCcT1);
#endif

#ifdef NON_MATCHING
// differs: the list item and the entry pointer swap saved registers (s3/s4), the loop's index
// and entry too (s2/s4)
// A caption's text (a call: the ROM's copies of constant strings here are not inlined).
static inline void setText(ObjectRecord_Props* props, const char* text) {
    strcpy(props->text, text);
}

// Shows the entered cheats in the "Codes" list (LBX1): one option item per cheat, its options
// "<name>-ON" and "<name>-OFF", set by the cheat's state; the items after the last cheat are
// cleared.
void CheatCodes::showCodes() {
    CheatEntry* e;
    gObjectNameTable->find("SCNO")->props->setHidden(1);
    gObjectNameTable->find("SCOK")->props->setHidden(1);
    UiElement* item = (UiElement*)gObjectNameTable->find("LBX1");
    setText(item->props, "Codes");
    item = item->getLink(UI_LINK_CHILD);
    ObjectRecord_Props2* props = (ObjectRecord_Props2*)item->props;
    strcpy(props->options[0], "");
    strcpy(props->options[1], "");
    u32 i = 0;
    char buf[16];
    if (count != 0) {
        i = 1;
        e = &entries[0];
        if (e->index != -1) {
            CheatCodes_Cheat* cheat = &gCheatTable[e->index];
            strcpy(buf, cheat->name);
            strcat(buf, "-ON");
            strcpy(props->options[0], buf);
            strcpy(buf, cheat->name);
            strcat(buf, "-OFF");
            strcpy(props->options[1], buf);
            strcpy(props->text, cheat->name);
            if (e->enabled != 0) {
                props->index = 0;
            } else {
                props->index = 1;
            }
        }
    } else {
        setText(props, "");
    }
    while (item != NULL) {
        item = item->getLink(UI_LINK_NEXT);
        if (item == NULL) {
            break;
        }
        props = (ObjectRecord_Props2*)item->props;
        strcpy(props->options[0], "");
        strcpy(props->options[1], "");
        if (i < count) {
            i++;
            e = &entries[i - 1];
            if (e->index != -1) {
                s32 index = e->index;
                CheatCodes_Cheat* cheat = &gCheatTable[index];
                strcpy(buf, cheat->name);
                strcat(buf, "-ON");
                strcpy(props->options[0], buf);
                strcpy(buf, cheat->name);
                strcat(buf, "-OFF");
                strcpy(props->options[1], buf);
                if (e->enabled != 0) {
                    props->index = 0;
                } else {
                    props->index = 1;
                }
                strcpy(props->text, gCheatTable[index].name);
            }
        } else {
            setText(props, "");
        }
    }
}
#else
INCLUDE_ASM("src/seg2/cheat_codes", showCodes__10CheatCodes);

INCLUDE_RODATA("src/seg2/cheat_codes", D_800B7878);

INCLUDE_RODATA("src/seg2/cheat_codes", D_800B787C);

INCLUDE_RODATA("src/seg2/cheat_codes", D_800B7880);
#endif

CheatCodes_Cheat* CheatCodes::getCheat(s32 index) {
    return &gCheatTable[index];
}

// Turns every entered cheat off and forgets them.
#ifdef NON_MATCHING
void CheatCodes::resetCheats() {  // differs: entries[i] is strength-reduced to a pointer; the ROM adds an offset to this
    s32 i;

    for (i = 0; i < UNK_800E84B4_CHEATS; i++) {
        if (entries[i].index != -1) {
            void (*apply)(s32) = gCheatTable[entries[i].index].apply;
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
INCLUDE_ASM("src/seg2/cheat_codes", resetCheats__10CheatCodes);
#endif

#ifdef NON_MATCHING
s32 CheatCodes::isEntered(const char* name) {  // differs: the loop adds 4 to its offset instead of using it as the displacement
    return ::isEntered(this, name);
}
#else
INCLUDE_ASM("src/seg2/cheat_codes", isEntered__10CheatCodesPCc);
#endif

void CheatCodes::release() {
}

void CheatCodes::init() {
    count = 0;
}

void CheatEntry::setName(const char* name) {
    strcpy(this->name, name);
}

CheatCodes::~CheatCodes() {
    gCheatCodes = NULL;
}

CheatCodes::CheatCodes() : count(0) {
    gCheatCodes = this;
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
s32 CheatCodes::findIndex(const char* name) {
    u32 i;
    for (i = 0; i < UNK_800E84B4_CHEATS; i++) {
        if (strcmp(gCheatTable[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

CheatEntry* CheatCodes::getEntry(s32 index) {
    return &entries[index];
}

// The entry of the named cheat (NULL: not entered).
#ifdef NON_MATCHING
CheatEntry* CheatCodes::findEntry(const char* name) {  // differs: entries[i] is strength-reduced to a pointer; the ROM adds an offset to this
    u32 i;
    for (i = 0; i < count; i++) {
        CheatCodes_Cheat* cheat = &gCheatTable[entries[i].index];
        if (strcmp(cheat->name, name) == 0) {
            return &entries[i];
        }
    }
    return NULL;
}
#else
INCLUDE_ASM("src/seg2/cheat_codes", findEntry__10CheatCodesPCc);
#endif

CheatCodes_Cheat* CheatCodes::cheatAt(s32 index) {
    return &gCheatTable[index];
}

// The table's record of the named cheat (NULL: none).
CheatCodes_Cheat* CheatCodes::findCheat(const char* name) {
    u32 i;
    for (i = 0; i < UNK_800E84B4_CHEATS; i++) {
        if (strcmp(gCheatTable[i].name, name) == 0) {
            return &gCheatTable[i];
        }
    }
    return NULL;
}

CheatCodes_Cheat* CheatCodes::findCheatByName(const char* name) {
    u32 i;
    for (i = 0; i < UNK_800E84B4_CHEATS; i++) {
        if (strcmp(gCheatTable[i].name, name) == 0) {
            return &gCheatTable[i];
        }
    }
    return NULL;
}

CheatCodes_Cheat* CheatCodes::getCheatByName(const char* name) {
    return findCheatByName(name);
}

CheatCodes_Cheat* CheatCodes::lookupCheat(const char* name) {
    return findCheat(name);
}

#ifdef NON_MATCHING
s32 CheatCodes::hasEntered(const char* name) {  // differs: the loop adds 4 to its offset instead of using it as the displacement
    return ::isEntered(this, name);
}
#else
INCLUDE_ASM("src/seg2/cheat_codes", hasEntered__10CheatCodesPCc);
#endif

s32 CheatCodes::isCheat(const char* name) {
    u32 i;
    for (i = 0; i < UNK_800E84B4_CHEATS; i++) {
        if (strcmp(gCheatTable[i].name, name) == 0) {
            return TRUE;
        }
    }
    return FALSE;
}

s32 CheatCodes::isCheatName(const char* name) {
    u32 i;
    for (i = 0; i < UNK_800E84B4_CHEATS; i++) {
        if (strcmp(gCheatTable[i].name, name) == 0) {
            return TRUE;
        }
    }
    return FALSE;
}
