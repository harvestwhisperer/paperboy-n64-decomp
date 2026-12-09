#ifndef UI_ROUND_RESULTS_H
#define UI_ROUND_RESULTS_H

// The vtable stays asm (INCLUDE_RODATA in ui_round_results): this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/ui_element.h"

class GameSubContext;
class LevelRecord;
class ObjectNameTable;
class UiCommandRegistry;
class RouteMap;

// ui_round_results: the round's results screen (vtable D_8012C2B0, constructor func_8013EBE0, made by
// UiManager::makeResults). It runs the steps of gResultsStep (3: the houses hit on the
// route map, "TRY AGAIN!".."PERFECT!", "YOU GOT %d OF %d", the secret code of the level
// (gSecretCodes); 4: the round's other results ("NEW LEVEL!", "You've earned", the coins, the
// time left, the fireflies/brains/frogs, the points); 5: back to the screen manager), five
// seconds each, with the level's progress record (`stats`, GameSubContext::unk98[level]).
class UiRoundResults : public UiElement {
  public:
    /* 0x184 */ s32 focused;
    /* 0x188 */ s32 timer;        // ms in the step
    /* 0x18C */ s32 unk18C;
    /* 0x190 */ s32 unk190;
    /* 0x194 */ s32 unk194;
    /* 0x198 */ s32 unk198;       // houses marked but not delivered to
    /* 0x19C */ s32 unk19C;
    /* 0x1A0 */ s32 hits;         // subscribers' houses hit
    /* 0x1A4 */ s32 unk1A4;
    /* 0x1A8 */ u8 houses;        // houses delivered to
    /* 0x1A9 */ u8 subscribers;   // subscribers' houses
    /* 0x1AA */ u8 pad1AA[2];
    /* 0x1AC */ s32 unk1AC;
    /* 0x1B0 */ s32 unk1B0;
    /* 0x1B4 */ s32 unk1B4;
    /* 0x1B8 */ s32 unk1B8;
    /* 0x1BC */ s32 counted;      // step 3's counts are made
    /* 0x1C0 */ s32 unk1C0;
    /* 0x1C4 */ GameSubContext* sub;   // gGameSubContext
    /* 0x1C8 */ RouteMap* map;     // gRouteMap
    /* 0x1CC */ UiCommandRegistry* events;  // gUiCommandRegistry
    /* 0x1D0 */ ObjectNameTable* names;   // gObjectNameTable
    /* 0x1D4 */ LevelRecord* stats;   // the level's progress record

    UiRoundResults();
    virtual ~UiRoundResults();
    void release();
    void advance(s32 steps);
    s32 render();
    void reset();
    void focusIn();
    void focusOut();
    void select();
    s32 pressRight();
    void releaseRight();
    s32 pressLeft();
    void releaseLeft();
    s32 pressUp();
    void releaseUp();
    s32 pressDown();
    void releaseDown();
    void vfunc71() asm("func_8013F1E4");
    void vfunc72() asm("func_8013F1DC");
    void vfunc73() asm("func_8013F1D4");
    void vfunc74() asm("func_8013F1CC");

    void drawSubscriberHits(s32 arg);
    void drawRating();
    void drawSecretCode();
    void drawUnlocks();
    void drawTimeRemaining();
    void drawCollected();
    void drawHitTally();
    void drawBossOutcome();
    void drawMedalResult();
    void drawLevelResults(s32 kind) asm("drawLevelResults__14UiRoundResults");
    void tickStepTimer(s32 steps);
    void runStep(s32 steps);
    void advanceStep();
    void animateMedal(s32 steps);
    void countMissedHouses();
    void countMapHits();
    void startHouseCount();
    void updateHouseCount();
    void drawMap();
    void drawPoints();
    void func_8013EFB4() asm("func_8013EFB4");
    void drawStep();
    void updateHitCount();
    void updateSubscriberCount();
};
SIZE_ASSERT(UiRoundResults, 0x1D8);

#endif
