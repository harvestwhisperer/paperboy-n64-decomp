#include "common.h"
#include "types/tutorial.h"
#include "types/player.h"
#include "types/ui_manager.h"
#include "types/round_clock.h"
#include "types/game.h"
#include "src/seg2/object_name_table.h"
#include "src/seg2/game_settings.h"
#include "src/seg2/round_clock.h"
#include "src/seg2/input_router.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/player.h"
#include "src/seg2/tutorial.h"
#include "src/seg2/text_renderer.h"
#include "ids/tokens/obb.h"

INCLUDE_RODATA("src/seg2/tutorial", D_800B8520);

// Steps 2..6: wait for one of the player's actions, then close the box.
static inline void waitTrick(Tutorial* t) {
    if (t->player->actions & 0x200) {
        t->closeBox();
    }
}

static inline void waitJump(Tutorial* t) {
    if (t->player->actions & 0x400) {
        t->closeBox();
    }
}

static inline void waitThrowLeft(Tutorial* t) {
    t->player->showArrowRight();
    if (t->player->actions & 0x4000) {
        t->closeBox();
        t->player->hideArrow();
    }
}

static inline void waitThrowRight(Tutorial* t) {
    t->player->showArrowRight();
    if (t->player->actions & 0x1000) {
        t->closeBox();
        t->player->hideArrow();
    }
}

static inline void waitSpeed(Tutorial* t) {
    u32 a = t->player->actions;
    s32 done = FALSE;
    if (((a & 0x10) || (a & 0x20) == 0x20) && (a & 1) && (a & 2)) {
        done = TRUE;
    }
    if (done) {
        t->closeBox();
    }
}

#ifdef NON_MATCHING
// differs: the step-6 test folds 0x10|0x20 into one mask; gRoundClock not in a0 for isPaused
// Runs the current step while the round is on and not paused.
void Tutorial::update(s32 dt) {
    RoundClock* clock = gRoundClock;
    UiManager* hub = gUiManager;
    s32 paused = FALSE;
    if (clock->running == 0 || hub->unkB4 != 0 || clock->isPaused() != 0) {
        paused = TRUE;
    }
    if (paused) {
        return;
    }
    if (showing == 0) {
        runTimedStep(dt, 2000);
    }
    if (player->canThrow() == 0) {
        return;
    }
    switch (step) {
        case 0:
            runTimedStep(dt, 9000);
            break;
        case 1:
            runTimedStep(dt, 12000);
            break;
        case 2:
            waitTrick(this);
            break;
        case 3:
            waitJump(this);
            break;
        case 4:
            waitThrowLeft(this);
            break;
        case 5:
            waitThrowRight(this);
            break;
        case 6:
            waitSpeed(this);
            break;
        case 7:
            testMailboxDelivery(dt);
            break;
        case 9:
            testPorchDelivery(dt);
            break;
        case 11:
            testRampJump(dt);
            break;
        case 12:
            testSpin(dt);
            break;
        case 13:
            testForwardFlip(dt);
            break;
        case 14:
            testBackFlip(dt);
            break;
        case 15:
            testFastSpin(dt);
            break;
        case 16:
            testPoseStunt(dt);
            break;
        case 17:
            showing = 1;
            runTimedStep(dt, 7000);
            break;
        case 8:
        case 10:
            showing = 1;
            runTimedStep(dt, 2000);
            break;
    }
}
#else
INCLUDE_ASM("src/seg2/tutorial", update__8Tutoriall);
#endif

// Pauses the round on the hub's "TUDY" screen while the step's text is up (not on difficulty 2).
static inline void pauseForStep() {
    if ((gGameSettings->difficulty ^ 2) != 0) {
        RoundClock* clock = gRoundClock;
        UiManager* hub = gUiManager;
        gInputRouter->setMode(0);
        clock->setPaused(1);
        hub->showScreen("TUDY");
    }
}

// Closes the box: the "DUMY" object plays its closing animation (0xFA).
static inline void closeBox(Tutorial* t) {
    t->showing = 0;
    gObjectNameTable->find("DUMY")->playSound(0xFA);
}

// Draws the step's text in its box.
void Tutorial::draw() {
    RoundClock* clock = gRoundClock;
    UiManager* hub = gUiManager;
    s32 off = FALSE;
    if (clock->running == 0 || hub->unkB4 != 0) {
        off = TRUE;
    }
    if (!off && hidden == 0) {
        TextRenderer* text = gTextRenderer;
        Vec3f pos = { 0.0f, 2.5f, 0.0f };
        text->scale = 1.0f;
        if (showing != 0 && step != 0) {
            GameObject* box = gObjectNameTable->find("TBOX");
            box->moveTo(&pos, 1);
            box->appear();
            box->render();
            box->disappear();
            GameObject* dumy = gObjectNameTable->find("DUMY");
            text->unk14 = 1;
            text->drawFormatted(gTutorialTexts[step], dumy, 0.0f, 6.0f, 1.0f, 0);
        }
    }
}

void Tutorial::testForwardFlip(s32 dt) {
    if (gGameSettings->difficulty != 0) {
        s32 done;
        u32 a = player->actions;
        done = FALSE;
        if (a & 0x10000000) {
            u32 bit = a & 0x04000000;
            done = bit != 0;
        }
        if (!done) {
            return;
        }
    }
    ::closeBox(this);
}

void Tutorial::testPoseStunt(s32 dt) {
    Player* p = player;
    if ((p->unk184 | p->unk188 | p->unk18C | p->unk190) != 0) {
        ::closeBox(this);
    }
}

void Tutorial::testFastSpin(s32 dt) {
    Player* p = player;
    s32 done = FALSE;
    s32 still = FALSE;
    if (p->unk1A4 == 0) {
        still = p->unk1A0 == 0;
    }
    if (still) {
        s32 moving = FALSE;
        if (p->unk164 != 0 || p->unk168 != 0) {
            moving = TRUE;
        }
        if (moving) {
            done = TRUE;
        }
    }
    if (done) {
        ::closeBox(this);
    }
}

void Tutorial::testBackFlip(s32 dt) {
    s32 done;
    u32 a = player->actions;
    done = FALSE;
    if (a & 0x10000000) {
        u32 bit = a & 0x08000000;
        done = bit != 0;
    }
    if (done) {
        ::closeBox(this);
    }
}

void Tutorial::testSpin(s32 dt) {
    s32 done;
    u32 a = player->actions;
    done = FALSE;
    if (a & 0x10000000) {
        u32 bit = a & 4;
        done = bit != 0;
    }
    if (done) {
        ::closeBox(this);
    }
}

void Tutorial::testRampJump(s32 dt) {
    u32 a = player->actions;
    s32 done = FALSE;
    if (a & 0x10000000) {
        done = a & 1;
    }
    if (done) {
        ::closeBox(this);
    }
}

void Tutorial::func_800EA514(s32 dt) {
    if (player->actions & 0x02000000) {
        ::closeBox(this);
    }
}

void Tutorial::func_800EA570(s32 dt) {
    if (player->actions & 0x100000) {
        ::closeBox(this);
    }
}

void Tutorial::func_800EA5CC(s32 dt) {
    if (player->actions & 0x01000000) {
        ::closeBox(this);
    }
}

void Tutorial::func_800EA628(s32 dt) {
    if (player->actions & 0x800000) {
        ::closeBox(this);
    }
}

void Tutorial::testPorchDelivery(s32 dt) {
    if (player->actions & 0x400000) {
        ::closeBox(this);
    }
}

void Tutorial::testMailboxDelivery(s32 dt) {
    if (player->actions & 0x200000) {
        ::closeBox(this);
    }
}

void Tutorial::func_800EA73C(s32 dt) {
    s8 max = player->getVar(OBB_VAR_MAXPAPERS);
    s8 cur = player->getVar(OBB_VAR_PAPERS);
    if (cur == max) {
        player->setVar(OBB_VAR_PAPERS, cur - 1);
    }
    if (player->actions & 0x80000) {
        ::closeBox(this);
    }
}

void Tutorial::nextStep() {
    step++;
}

#ifdef NON_MATCHING
// differs: the ROM allocates an empty 16-byte frame
void Tutorial::addTime(s32 dt) {
    timer += dt;
}
#else
INCLUDE_ASM("src/seg2/tutorial", addTime__8Tutoriall);
#endif

// Starts the next step: its box opens.
static inline void nextStep(Tutorial* t) {
    t->nextStep();
    t->timer = 0;
    t->player->actions = 0;
    t->showing = 1;
}

// Advances the step timer.
static inline void addTime(Tutorial* t, s32 dt) {
    t->timer += dt;
}

#ifdef NON_MATCHING
// differs: the ROM copies this to a0 again for nextStep
// After `duration` ms the next step starts (its box opens); the last step stays closed.
void Tutorial::runTimedStep(s32 dt, s32 duration) {
    if (step != 18) {
        ::addTime(this, dt);
        if (duration < timer) {
            ::nextStep(this);
            if (step == 18) {
                showing = 0;
            }
        }
    } else {
        showing = 0;
    }
}
#else
INCLUDE_ASM("src/seg2/tutorial", runTimedStep__8Tutorialll);
#endif

void Tutorial::closeBox() {
    ::closeBox(this);
}

#ifdef NON_MATCHING
// differs: s0/s1 swapped (the clock, the camera)
// Ends the tutorial's pause: the hub's tutorial screen closes and the round runs again.
void Tutorial::endPause() {
    RoundClock* clock = gRoundClock;
    InputRouter* camera;
    timer = 0;
    player->actions = 0;
    camera = gInputRouter;
    gUiManager->hideScreen();
    clock->setPaused(0);
    camera->setMode(1);
    if (gPlayer != NULL) {
        gPlayer->unpause();
    }
    showing = 0;
}
#else
INCLUDE_ASM("src/seg2/tutorial", endPause__8Tutorial);
#endif

// Starts step `step` and, unless the difficulty is 2, pauses the round on the "TUDY" screen.
void Tutorial::startStep(s32 step) {
    if (this->step != step) {
        this->step = step;
        showing = 1;
        timer = 0;
        ::pauseForStep();
    }
}

void Tutorial::resumeRound() {
    InputRouter* camera = gInputRouter;
    RoundClock* clock = gRoundClock;
    gUiManager->hideScreen();
    clock->setPaused(0);
    camera->setMode(1);
    if (gPlayer != NULL) {
        gPlayer->unpause();
    }
}

void Tutorial::pauseForStep() {
    ::pauseForStep();
}

#ifdef NON_MATCHING
// differs: 0x10|0x20 folded into one mask
void Tutorial::testPowerslide() {
    waitSpeed(this);
}
#else
INCLUDE_ASM("src/seg2/tutorial", testPowerslide__8Tutorial);
#endif

void Tutorial::testPowerThrowLeft() {
    player->showArrowLeft();
    if (player->actions & 0x800) {
        closeBox();
        player->hideArrow();
    }
}

void Tutorial::testPowerThrowRight() {
    waitThrowRight(this);
}

void Tutorial::testThrowLeft() {
    player->showArrowLeft();
    if (player->actions & 0x2000) {
        closeBox();
        player->hideArrow();
    }
}

void Tutorial::testThrowRight() {
    waitThrowLeft(this);
}

void Tutorial::testHighHop() {
    waitJump(this);
}

void Tutorial::testShortHop() {
    waitTrick(this);
}

#ifdef NON_MATCHING
// differs: 4|8 folded into one mask
void Tutorial::testAnySpin() {
    u32 a = player->actions;
    s32 done = FALSE;
    if (a & 4) {
        done = TRUE;
    } else if (a & 8) {
        done = TRUE;
    }
    if (done) {
        closeBox();
    }
}
#else
INCLUDE_ASM("src/seg2/tutorial", testAnySpin__8Tutorial);
#endif

void Tutorial::testBrake() {
    if (player->actions & 2) {
        closeBox();
    }
}

void Tutorial::testAccelerate() {
    if (player->actions & 1) {
        closeBox();
    }
}

void Tutorial::release() {
}

void Tutorial::start(s32 arg) {
    showing = 0;
    unkC = arg;
    step = 0;
    timer = 0;
    player = gPlayer;
}

Tutorial::~Tutorial() {
    gTutorial = NULL;
}

Tutorial::Tutorial() {
    gTutorial = this;
    hidden = 0;
}
