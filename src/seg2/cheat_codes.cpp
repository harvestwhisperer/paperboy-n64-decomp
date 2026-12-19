#include "common.h"
#include "types/game.h"
#include "types/ui_manager.h"
#include "types/cheat_codes.h"
#include "src/seg2/object_name_table.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/cheat_codes.h"
#include "types/ui_element.h"

// The cheats: the name to enter and the function that turns it on or off.
CheatCodes_Cheat gCheatTable[CHEAT_COUNT] = {
    { "MAXSUBS", CheatCodes::cheatMaxSubs },
    { "NOFPS", CheatCodes::cheatNoFps },
    { "UNTIMED", CheatCodes::cheatUntimed },
    { "OBVIOUS", CheatCodes::cheatObvious },
    { "HEADLINE", CheatCodes::cheatHeadline },
    { "NOBUNDLE", CheatCodes::cheatNoBundle },
    { "PWRBST", CheatCodes::cheatPwrBst },
    { "INVINC", CheatCodes::cheatInvinc },
    { "JUMBLE", CheatCodes::cheatJumble },
    { "SCREAM", CheatCodes::cheatScream },
    { "THUNK", CheatCodes::cheatThunk },
    { "MOON", CheatCodes::cheatMoon },
    { "WAKING", CheatCodes::cheatWaking },
    { "RUSH", CheatCodes::cheatRush },
    { "ALLJUMP", CheatCodes::cheatAllJump },
    { "GOFAST", CheatCodes::cheatGoFast },
    { "SIDES", CheatCodes::cheatSides },
    { "FRONTS", CheatCodes::cheatFronts },
    { "BACKWARD", CheatCodes::cheatBackward },
    { "RANDOM", CheatCodes::cheatRandom },
    { "LITTLE", CheatCodes::cheatLittle },
    { "MAGOO", CheatCodes::cheatMagoo },
    { "SUNDAY", CheatCodes::cheatSunday },
};
CheatCodes* gCheatCodes = NULL;

// An unused "NULL" of a header's inline function.
static inline const char* nullName() {
    return "NULL";
}

CheatEntry::CheatEntry() {
    name[0] = '\0';
    index = -1;
    unk4 = 0;
    enabled = 0;
}

CheatEntry::~CheatEntry() {
}

// Turns a cheat of the same group off (its entry and its flag) when this one is turned on.
static inline void exclude(CheatCodes* cheats, const char* name, s32* flag, s32 on) {
    CheatEntry* e = cheats->findEntry(name);
    if (e != NULL && on) {
        e->setEnabled(!on);
        *flag = !on;
    }
}

// GameSubContext's level name (a call: inlined, the copy's source is not a constant).
static inline void setName(GameSubContext* sub, const char* name) {
    strcpy(sub->levelSignName, name);
}

// NOFPS.
void CheatCodes::cheatNoFps(s32 on) {
    gGameSubContext->showFps = !on;
}

// JUMBLE: off SCREAM, THUNK.
void CheatCodes::cheatJumble(s32 on) {
    CheatCodes* cheats = gCheatCodes;
    cheats->jumble = on;
    exclude(cheats, "SCREAM", &cheats->scream, on);
    exclude(cheats, "THUNK", &cheats->thunk, on);
    cheats->showCodes();
}

// SCREAM: off JUMBLE, THUNK.
void CheatCodes::cheatScream(s32 on) {
    CheatCodes* cheats = gCheatCodes;
    cheats->scream = on;
    exclude(cheats, "JUMBLE", &cheats->jumble, on);
    exclude(cheats, "THUNK", &cheats->thunk, on);
    cheats->showCodes();
}

// THUNK: off JUMBLE, SCREAM.
void CheatCodes::cheatThunk(s32 on) {
    CheatCodes* cheats = gCheatCodes;
    cheats->thunk = on;
    exclude(cheats, "JUMBLE", &cheats->jumble, on);
    exclude(cheats, "SCREAM", &cheats->scream, on);
    cheats->showCodes();
}

// MOON.
void CheatCodes::cheatMoon(s32 on) {
    gCheatCodes->moon = on;
}

// WAKING: off RUSH.
void CheatCodes::cheatWaking(s32 on) {
    CheatCodes* cheats = gCheatCodes;
    cheats->waking = on;
    exclude(cheats, "RUSH", &cheats->rush, on);
    cheats->showCodes();
}

// RUSH: off WAKING.
void CheatCodes::cheatRush(s32 on) {
    CheatCodes* cheats = gCheatCodes;
    cheats->rush = on;
    exclude(cheats, "WAKING", &cheats->waking, on);
    cheats->showCodes();
}

// ALLJUMP: off GOFAST.
void CheatCodes::cheatAllJump(s32 on) {
    CheatCodes* cheats = gCheatCodes;
    cheats->allJump = on;
    exclude(cheats, "GOFAST", &cheats->goFast, on);
    cheats->showCodes();
}

// GOFAST: off ALLJUMP.
void CheatCodes::cheatGoFast(s32 on) {
    CheatCodes* cheats = gCheatCodes;
    cheats->goFast = on;
    exclude(cheats, "ALLJUMP", &cheats->allJump, on);
    cheats->showCodes();
}

// SIDES: off FRONTS, BACKWARD, RANDOM.
void CheatCodes::cheatSides(s32 on) {
    CheatCodes* cheats = gCheatCodes;
    cheats->sides = on;
    exclude(cheats, "FRONTS", &cheats->fronts, on);
    exclude(cheats, "BACKWARD", &cheats->backward, on);
    exclude(cheats, "RANDOM", &cheats->random, on);
    cheats->showCodes();
}

// FRONTS: off SIDES, BACKWARD, RANDOM.
void CheatCodes::cheatFronts(s32 on) {
    CheatCodes* cheats = gCheatCodes;
    cheats->fronts = on;
    exclude(cheats, "SIDES", &cheats->sides, on);
    exclude(cheats, "BACKWARD", &cheats->backward, on);
    exclude(cheats, "RANDOM", &cheats->random, on);
    cheats->showCodes();
}

static inline CheatCodes* cheatCodes() {
    return gCheatCodes;
}

// BACKWARD: off SIDES, FRONTS, RANDOM.
void CheatCodes::cheatBackward(s32 on) {
    CheatCodes* cheats = cheatCodes();
    cheats->backward = on;
    exclude(cheatCodes(), "SIDES", &cheats->sides, on);
    exclude(cheatCodes(), "FRONTS", &cheats->fronts, on);
    exclude(cheatCodes(), "RANDOM", &cheats->random, on);
    cheats->showCodes();
}

// RANDOM: off FRONTS, SIDES, BACKWARD.
void CheatCodes::cheatRandom(s32 on) {
    CheatCodes* cheats = cheatCodes();
    cheats->random = on;
    exclude(cheatCodes(), "FRONTS", &cheats->fronts, on);
    exclude(cheatCodes(), "SIDES", &cheats->sides, on);
    exclude(cheatCodes(), "BACKWARD", &cheats->backward, on);
    cheats->showCodes();
}

// LITTLE.
void CheatCodes::cheatLittle(s32 on) {
    gCheatCodes->little = on;
}

// MAGOO.
void CheatCodes::cheatMagoo(s32 on) {
    gCheatCodes->magoo = on;
}

// SUNDAY.
void CheatCodes::cheatSunday(s32 on) {
    gCheatCodes->sunday = on;
}

void CheatCodes::func_800E8A80(s32 on) {
    gCheatCodes->unk23C = on;
}

// PWRBST.
void CheatCodes::cheatPwrBst(s32 on) {
    gCheatCodes->pwrBst = on;
}

// INVINC.
void CheatCodes::cheatInvinc(s32 on) {
    gCheatCodes->invinc = on;
}

// MAXSUBS: GameSubContext::maxSubs 30, or -1 when off.
void CheatCodes::cheatMaxSubs(s32 on) {
    if (on) {
        gGameSubContext->maxSubs = 30;
    } else {
        gGameSubContext->maxSubs = -1;
    }
}

// NOBUNDLE.
void CheatCodes::cheatNoBundle(s32 on) {
    gCheatCodes->noBundle = on;
}

// UNTIMED.
void CheatCodes::cheatUntimed(s32 on) {
    gGameSubContext->timed = !on;
}

void CheatCodes::func_800E8A04(s32 on) {
    gGameSubContext->allLevelsOpen = on;
}

void CheatCodes::func_800E89F4(s32 value) {
    gGameSubContext->unkCC = value;
}

void CheatCodes::func_800E89E4(s32 value) {
    gGameSubContext->unkD0 = value;
}

void CheatCodes::setUnlockFirst12(s32 on) {
    gCheatCodes->unlockFirst12 = on;
}

void CheatCodes::setUnlockFirst19(s32 on) {
    gCheatCodes->unlockFirst19 = on;
}

void CheatCodes::setUnlockAll(s32 on) {
    gCheatCodes->unlockAll = on;
}

void CheatCodes::func_800E89A4(s32 value) {
    gGameSubContext->unk160 = value;
}

// OBVIOUS: GameSubContext::allLevelsOpen, the level "TT1" and its UI item "LV1".
void CheatCodes::cheatObvious(s32 on) {
    GameSubContext* sub = gGameSubContext;
    sub->allLevelsOpen = on;
    sub->resetUnlockedLevels();
    sub->updateUnlockedLevels();
    ::setName(sub, "TT1");
    UiManager* ui = gUiManager;
    ui->keptFocus = (UiElement*)gObjectNameTable->find("LV1");
}

// HEADLINE: a run of general headlines (GameSubContext::headlineRun) and the HEADLINE entry's flag.
void CheatCodes::cheatHeadline(s32 on) {
    CheatEntry* e;
    gGameSubContext->headlineRun = on;
    e = gCheatCodes->findEntry("HEADLINE");
    if (e != NULL) {
        e->enabled = on;
    }
}

s32 CheatCodes::isCheatName(const char* name) {
    u32 i;
    for (i = 0; i < CHEAT_COUNT; i++) {
        if (strcmp(gCheatTable[i].name, name) == 0) {
            return TRUE;
        }
    }
    return FALSE;
}

s32 CheatCodes::isCheat(const char* name) {
    u32 i;
    for (i = 0; i < CHEAT_COUNT; i++) {
        if (strcmp(gCheatTable[i].name, name) == 0) {
            return TRUE;
        }
    }
    return FALSE;
}

// Whether the named cheat has been entered.
s32 CheatCodes::hasEntered(const char* name) {
    u32 i;
    for (i = 0; i < count; i++) {
        CheatCodes_Cheat* cheat = &gCheatTable[entries[i].getIndex()];
        if (strcmp(cheat->name, name) == 0) {
            return TRUE;
        }
    }
    return FALSE;
}

// Enters a cheat by name (once; 0 if it is no cheat or there is no room).
s32 CheatCodes::enterCheat(const char* name, const char* text) {
    s32 hidden = TRUE;

    if (!isCheat(name)) {
        return 0;
    }
    if (hasEntered(name)) {
        return 0;
    }
    u32 n = count;
    if (n >= CHEAT_COUNT) {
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

// A caption's text (a call: the ROM's copies of constant strings here are not inlined).
static inline void setText(ObjectRecord_Props* props, const char* text) {
    strcpy(props->text, text);
}

static inline void setOption(ObjectRecord_Props2* props, s32 index) {
    props->index = index;
}

// Shows the entered cheats in the "Codes" list (LBX1): one option item per cheat, its options
// "<name>-ON" and "<name>-OFF", set by the cheat's state; the items after the last cheat are
// cleared. The first item's block and the loop's body are each a do { } while (0): its loop
// weight gives the saved registers.
void CheatCodes::showCodes() {
    ObjectRecord_Props2* props;
    CheatEntry* e;
    u32 i;
    char buf[16];

    gObjectNameTable->find("SCNO")->props->setHidden(1);
    gObjectNameTable->find("SCOK")->props->setHidden(1);
    UiElement* item = (UiElement*)gObjectNameTable->find("LBX1");
    setText(item->props, "Codes");
    do {
        item = item->getLink(UI_LINK_CHILD);
        props = (ObjectRecord_Props2*)item->props;
        strcpy(props->options[0], "");
        strcpy(props->options[1], "");
        i = 0;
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
                    setOption(props, 0);
                } else {
                    setOption(props, 1);
                }
            }
        } else {
            setText(props, "");
        }
    } while (0);
    while (item != NULL) {
        do {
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
                        setOption(props, 0);
                    } else {
                        setOption(props, 1);
                    }
                    strcpy(props->text, gCheatTable[index].name);
                }
            } else {
                setText(props, "");
            }
        } while (0);
    }
}

// The linker filled the rest of the word after "-OFF" with junk.
#if defined(VERSION_PAL)
RODATA_JUNK("0x00, 0x00, 0x00");
#else
RODATA_JUNK("0x20, 0x44, 0x75");
#endif

CheatCodes_Cheat* CheatCodes::lookupCheat(const char* name) {
    return findCheat(name);
}

CheatCodes_Cheat* CheatCodes::getCheatByName(const char* name) {
    return findCheatByName(name);
}

CheatCodes_Cheat* CheatCodes::findCheatByName(const char* name) {
    u32 i;
    for (i = 0; i < CHEAT_COUNT; i++) {
        if (strcmp(gCheatTable[i].name, name) == 0) {
            return &gCheatTable[i];
        }
    }
    return NULL;
}

// The table's record of the named cheat (NULL: none).
CheatCodes_Cheat* CheatCodes::findCheat(const char* name) {
    u32 i;
    for (i = 0; i < CHEAT_COUNT; i++) {
        if (strcmp(gCheatTable[i].name, name) == 0) {
            return &gCheatTable[i];
        }
    }
    return NULL;
}

CheatCodes_Cheat* CheatCodes::cheatAt(s32 index) {
    return &gCheatTable[index];
}

// The entry of the named cheat (NULL: not entered).
CheatEntry* CheatCodes::findEntry(const char* name) {
    u32 i;
    for (i = 0; i < count; i++) {
        CheatCodes_Cheat* cheat = &gCheatTable[entries[i].getIndex()];
        if (strcmp(cheat->name, name) == 0) {
            return &entries[i];
        }
    }
    return NULL;
}

CheatEntry* CheatCodes::getEntry(s32 index) {
    return &entries[index];
}

// The table index of the named cheat (-1: none).
s32 CheatCodes::findIndex(const char* name) {
    u32 i;
    for (i = 0; i < CHEAT_COUNT; i++) {
        if (strcmp(gCheatTable[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

CheatCodes::CheatCodes() : count(0) {
    gCheatCodes = this;
    unlockFirst12 = 0;
    unlockFirst19 = 0;
    unlockAll = 0;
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

CheatCodes::~CheatCodes() {
    gCheatCodes = NULL;
}

void CheatEntry::setName(const char* name) {
    strcpy(this->name, name);
}

void CheatCodes::init() {
    count = 0;
}

void CheatCodes::release() {
}

s32 CheatCodes::isEntered(const char* name) {
    u32 i;
    for (i = 0; i < count; i++) {
        CheatCodes_Cheat* cheat = &gCheatTable[entries[i].getIndex()];
        if (strcmp(cheat->name, name) == 0) {
            return TRUE;
        }
    }
    return FALSE;
}

// Turns every entered cheat off and forgets them.
void CheatCodes::resetCheats() {
    s32 i;

    for (i = 0; i < CHEAT_COUNT; i++) {
        if (entries[i].getIndex() != -1) {
            void (*apply)(s32) = gCheatTable[entries[i].getIndex()].apply;
            if (apply != NULL) {
                apply(0);
            }
        }
        entries[i].setIndex(-1);
        entries[i].setUnk4(1);
        entries[i].setEnabled(0);
    }
    count = 0;
}

CheatCodes_Cheat* CheatCodes::getCheat(s32 index) {
    return &gCheatTable[index];
}
