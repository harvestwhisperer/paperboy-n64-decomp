#include "common.h"
#include "types/ui_round_results.h"
#include "types/app.h"
#include "types/game.h"
#include "types/ui_manager.h"
#include "types/ui_command_registry.h"
#include "types/render/gol_render_device.h"
#include "src/main/game_context.h"
#include "src/seg2/object_name_table.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/route_map.h"
#include "src/seg3/ui_round_results.h"

// Counts the houses delivered to; the map's blinking stops.
static inline void countHouses(UiRoundResults* r) {
    r->houses = 0;
    for (s32 i = 0; i < gRouteMap->count; i++) {
        s32 delivered = r->map->unk70[i];
        if (delivered != 0) {
            r->houses++;
        }
    }
    r->map->unk44 = 0;
    r->map->unk48 = 0;
}

// Whether a subscriber's house (slot flag 0x40000000 of the level's record).
static inline u32 isSubscriber(LevelSlotFlags_Slot* slot) {
    return *(u32*)slot & 0x40000000;
}

// Counts the subscribers' houses hit.
static inline void countHits(UiRoundResults* r) {
    s32 i;
    r->hits = 0;
    LevelSlotFlags_Slot* slot = r->stats->slots.slots;
    for (i = 0; i < gRouteMap->count; i++) {
        if (isSubscriber(slot) && (u32)r->map->unk480[i] < 2) {
            r->hits++;
        }
        slot++;
    }
}

// Counts the subscribers' houses and plays the result sound (0x101 with a delivery streak,
// else 0x102).
static inline void countSubscribers(UiRoundResults* r) {
    r->subscribers = 0;
    LevelSlotFlags_Slot* slot = r->stats->slots.slots;
    for (s32 i = 0; i < gRouteMap->count; i++) {
        if (isSubscriber(slot)) {
            r->subscribers++;
        }
        slot++;
    }
    r->unk1C0 = 1;
    if ((s8)r->sub->unkF4 > 0) {
        r->playSound(0x101);
    } else {
        r->playSound(0x102);
    }
}

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BBB0);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BBB8);

INCLUDE_ASM("src/seg3/ui_round_results", drawSubscriberHits__14UiRoundResultsl);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BBD0);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BBDC);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BBE4);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BBF0);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BBF8);

INCLUDE_RODATA("src/seg3/ui_round_results", sRatingTexts);

INCLUDE_ASM("src/seg3/ui_round_results", drawRating__14UiRoundResults);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BC2C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BC30);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BC38);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BC44);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BC48);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BC4C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BC50);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BC54);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BC58);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BC5C);

INCLUDE_ASM("src/seg3/ui_round_results", drawSecretCode__14UiRoundResults);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BD04);

INCLUDE_ASM("src/seg3/ui_round_results", drawUnlocks__14UiRoundResults);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BD2C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BD38);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BD3C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BD50);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BD5C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BD68);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BD84);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BD9C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BDA0);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BDA4);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BDA8);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BDAC);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BDB0);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BDB4);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BDB8);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BDBC);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BDC0);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BDC4);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BDC8);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BDCC);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BDD0);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BDD4);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BDD8);

INCLUDE_ASM("src/seg3/ui_round_results", drawTimeRemaining__14UiRoundResults);

INCLUDE_ASM("src/seg3/ui_round_results", drawCollected__14UiRoundResults);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BE78);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BE7C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BE80);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BE84);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BE88);

INCLUDE_ASM("src/seg3/ui_round_results", drawHitTally__14UiRoundResults);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BEE0);

INCLUDE_ASM("src/seg3/ui_round_results", drawBossOutcome__14UiRoundResults);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BF8C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BF98);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BFA8);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BFB4);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BFC0);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BFD4);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BFE4);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012BFF4);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C000);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C010);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C020);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C02C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C038);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C03C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C040);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C044);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C048);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C04C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C050);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C054);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C058);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C05C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C060);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C064);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C068);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C06C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C070);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C074);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C078);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C07C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C080);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C084);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C088);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C08C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C090);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C094);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C098);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C09C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0A0);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0A4);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0A8);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0AC);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0B0);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0B4);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0B8);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0BC);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0C0);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0C4);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0C8);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0CC);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0D0);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0D4);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0D8);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0DC);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0E4);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C0EC);

INCLUDE_RODATA("src/seg3/ui_round_results", sMedalNames);

INCLUDE_ASM("src/seg3/ui_round_results", drawMedalResult__14UiRoundResults);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C178);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C184);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C1A4);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C1B8);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C1D8);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C1F8);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C20C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C210);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C214);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C218);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C21C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C220);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C224);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C228);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C22C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C230);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C234);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C238);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C23C);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C244);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C24C);

INCLUDE_ASM("src/seg3/ui_round_results", drawLevelResults__14UiRoundResults);

INCLUDE_ASM("src/seg3/ui_round_results", render__14UiRoundResults);

// Step timer: after five seconds the next step; at step 4 a new record or a bonus level plays
// sound 0x104, else step 3 again.
#ifdef NON_MATCHING
void UiRoundResults::tickStepTimer(s32 steps) {  // differs: registers: this/the flags in s1-s3 permuted; gNextLevelIndex read twice
    if (timer > 5000) {
        gResultsStep++;
        if (gResultsStep != 4) {
            timer = 0;
            return;
        }
        s8 bonus = gNextLevelIndex;
        s32 newBonus = bonus != -1;
        if (gGameSubContext->unk24[(u8)bonus] == 0) {
            newBonus = FALSE;
        }
        s32 record = FALSE;
        s32 better = FALSE;
        if ((s8)sub->countLevelFlags((u8)sub->unkE4) >= 3) {
            better = *(u8*)&sub->pad15C < (s8)sub->countLevelFlags((u8)sub->unkE4);
        }
        if (better) {
            record = TRUE;
        }
        if (newBonus || record) {
            playSound(0x104);
        }
        if (newBonus) {
            timer = 0;
        } else if (record) {
            timer = 0;
        } else {
            gResultsStep = 3;
            timer = 0;
        }
        return;
    }
    timer += steps;
}
#else
INCLUDE_ASM("src/seg3/ui_round_results", tickStepTimer__14UiRoundResultsl);
#endif

// Runs the step: 3 counts the houses once, then waits; 4 marks the results shown; 5 returns
// to the screen manager.
#ifdef NON_MATCHING
void UiRoundResults::runStep(s32 steps) {  // differs: a0/a1/v1 permuted in the inlined hit count
    switch ((u32)gResultsStep) {
        case 3:
            if (!counted) {
                unk1B0 = 1;
                countHouses(this);
                map->loadHouseStates(0);
                unk1B4 = 1;
                countHits(this);
                countMissedHouses();
                map->loadHouseStates(0);
                map->loadSubscriberStates();
                counted = 1;
                countSubscribers(this);
            } else {
                tickStepTimer(steps);
            }
            break;
        case 4:
            if (!unk1C0) {
                unk1C0 = 1;
            }
            break;
        case 5:
            gUiManager->showLevelSelect();
            break;
    }
}
#else
INCLUDE_ASM("src/seg3/ui_round_results", runStep__14UiRoundResultsl);
#endif

INCLUDE_ASM("src/seg3/ui_round_results", advance__14UiRoundResultsl);

// Gains the focus: takes the round's state and the level's record, starts at step 3.
#ifdef NON_MATCHING
void UiRoundResults::focusIn() {  // differs: the globals are loaded in another order
    RouteMap* m = gRouteMap;
    GameSubContext* s = gGameSubContext;
    map = m;
    focused = 1;
    sub = s;
    events = gUiCommandRegistry;
    names = gObjectNameTable;
    stats = &s->unk98[s->unkE4];
    m->countLostSubscribers();
    map->countNewSubscribers();
    gResultsStep = 3;
    unk18C = 1;
    unk190 = 0;
    unk194 = 0;
    unk198 = 0;
    countHouses(this);
    events->run(getProps()->names[0], 0x7A, 0);
    map->unk44 = 0;
}
#else
INCLUDE_ASM("src/seg3/ui_round_results", focusIn__14UiRoundResults);
#endif

// Leaves step 3 for step 4 with a new record or a bonus level (sound 0x104), else for 5.
#ifdef NON_MATCHING
void UiRoundResults::advanceStep() {  // differs: registers and the gNextLevelIndex test laid out differently
    switch (gResultsStep) {
        case 3: {
            s32 record = FALSE;
            s32 better = FALSE;
            if ((s8)sub->countLevelFlags((u8)sub->unkE4) >= 3) {
                better = *(u8*)&sub->pad15C < (s8)sub->countLevelFlags((u8)sub->unkE4);
            }
            if (better) {
                record = TRUE;
            }
            s32 newBonus = TRUE;
            s8 bonus = gNextLevelIndex;
            if (bonus == -1) {
                newBonus = FALSE;
                record = FALSE;
            }
            if (gGameSubContext->unk24[(u8)bonus] == 0) {
                newBonus = FALSE;
            }
            if (newBonus || record) {
                playSound(0x104);
                gResultsStep = 4;
                break;
            }
        }
        case 4:
            gResultsStep = 5;
            break;
    }
}
#else
INCLUDE_ASM("src/seg3/ui_round_results", advanceStep__14UiRoundResults);
#endif

void UiRoundResults::focusOut() {
    focused = 0;
}

INCLUDE_RODATA("src/seg3/ui_round_results", _vt.14UiRoundResults);

UiRoundResults::~UiRoundResults() {
}

UiRoundResults::UiRoundResults() {
}

void UiRoundResults::release() {
    UiElement::release();
}

INCLUDE_ASM("src/seg3/ui_round_results", animateMedal__14UiRoundResultsl);

// Counts the houses marked but not delivered to; the map blinks them.
void UiRoundResults::countMissedHouses() {
    RouteMap* m = map;
    unk198 = 0;
    u32 n = m->count;
    for (u32 i = 0; i < n; i++) {
        if (m->unkE8[i] != 0 && m->unk70[i] == 0) {
            unk198++;
        }
    }
    if (unk198 != 0) {
        map->unk48 = 1;
    }
}

#ifdef NON_MATCHING
void UiRoundResults::countMapHits() {  // differs: a0/a1/v1 permuted in the hit count
    map->loadHouseStates(0);
    unk1B4 = 1;
    countHits(this);
    countMissedHouses();
}
#else
INCLUDE_ASM("src/seg3/ui_round_results", countMapHits__14UiRoundResults);
#endif

void UiRoundResults::startHouseCount() {
    unk1B0 = 1;
    countHouses(this);
}

void UiRoundResults::updateHouseCount() {
    countHouses(this);
}

// Draws the route map.
void UiRoundResults::drawMap() {
    GolRenderDevice* dev = (GolRenderDevice*)gGameContextPtr->unk48->unk78;
    dev->disableZBuffer(0);
    map->drawScreen();
    dev->enableZBuffer();
}

INCLUDE_ASM("src/seg3/ui_round_results", drawPoints__14UiRoundResults);

INCLUDE_RODATA("src/seg3/ui_round_results", D_8012C520);

void UiRoundResults::func_8013EFB4() {
}

// Draws the map and the step's results.
void UiRoundResults::drawStep() {
    drawMap();
    switch (gResultsStep) {
        case 3:
            if (counted) {
                drawSubscriberHits(1);
                drawRating();
            }
            break;
        case 4:
            if (unk1C0) {
                map->unk48 = 0;
                map->unk44 = 0;
                drawUnlocks();
            }
            break;
    }
}

void UiRoundResults::updateHitCount() {
    countHits(this);
}

void UiRoundResults::updateSubscriberCount() {
    countSubscribers(this);
}

void UiRoundResults::reset() {
    UiElement::reset();
    focused = 0;
    gResultsStep = 3;
    timer = 0;
    unk19C = 0;
    houses = 0;
    hits = 0;
    unk1AC = 0;
    unk1B0 = 0;
    unk1B4 = 0;
    unk1B8 = 0;
    counted = 0;
    unk1C0 = 0;
    map = NULL;
    events = NULL;
    stats = NULL;
    sub = NULL;
    names = NULL;
}

void UiRoundResults::vfunc74() {
}

void UiRoundResults::vfunc73() {
}

void UiRoundResults::vfunc72() {
}

void UiRoundResults::vfunc71() {
}

void UiRoundResults::releaseUp() {
}

s32 UiRoundResults::pressUp() {
    return 1;
}

void UiRoundResults::releaseDown() {
}

s32 UiRoundResults::pressDown() {
    return 1;
}

void UiRoundResults::releaseLeft() {
}

void UiRoundResults::releaseRight() {
}

s32 UiRoundResults::pressLeft() {
    return 1;
}

s32 UiRoundResults::pressRight() {
    return 1;
}

void UiRoundResults::select() {
}
