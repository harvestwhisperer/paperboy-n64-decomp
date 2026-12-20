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

// An unused "NULL" of a header's inline function.
static inline const char* nullName() {
    return "NULL";
}

Tutorial* gTutorial = NULL;

// The steps' texts (%C: a line break), and a NULL.
const char* gTutorialTexts[] = {
    "NONE",
    "Welcome to the Tutorial.%C"
        "\t Drive to the checkered%C"
        "\t Exit When you are to%C"
        "\t leave, or complete your%C"
        "\t Training for a reward.",
    "Quickly tap (%VHOP)%C"
        "\t to do a short%C"
        "\t bunny hop",
    "Hold and release%C"
        "\t (%VHOP) to%C"
        "\t do a high bunny hop",
    "Quickly tap (R) to%C"
        "\t throw a paper right",
    "Hold and release (R)%C"
        "\t to throw a Power%C"
        "\t Paper right",
    "Press and hold%C"
        "\t accelerate(%VACC)%C"
        "\t and brake (%VBRA)%C"
        "\t at the same time%C"
        "\t while turning to do%C"
        "\t a powerslide",
    "Throw a paper%C"
        "\t at a mailbox",
    "You delivered to%C"
        "\t that subscriber",
    "Throw a paper%C"
        "\t at a porch",
    "You delivered to%C"
        "\t that subscriber",
    "Drive off a ramp and%C"
        "\t jump(%VHOP) when you reach%C"
        "\t the top",
    "Try jumping(%VHOP)%C"
        "\t and pushing%C"
        "\t left to spin in mid-air.",
    "Try jumping(%VHOP)%C"
        "\t and pushing%C"
        "\t up to do a forward flip",
    "Try jumping(%VHOP)%C"
        "\t and pushing%C"
        "\t down to do a back flip",
    "To spin faster%C"
        "\t while jumping,%C"
        "\t press and hold brake(%VBRA)%C"
        "\t and accelerate(%VACC)%C"
        "\t at the same time",
    "To perform pose stunts,%C"
        "\t press and hold jump(%VHOP) plus%C"
        "\t a direction on the%C"
        "\t control stick while in%C"
        "\t the air",
    "Good Job.Now ride to the %C"
        "\t %SYELCheckered Exit Zone %C"
        "\t %SWHTOr stay and practice Stunts.%C"
        "\t Secret:  Enough stunt points%C"
        "\t will earn bonus subscribers!",
    "",
    "Well done",
    "Congratulations",
    "Wow, that was cool",
    NULL,
};

// Whether the player has done one of the actions `bits`.
static inline u32 didAction(Player* player, u32 bits) {
    return player->actions & bits;
}

Tutorial::Tutorial() {
    gTutorial = this;
    exitReached = 0;
}

Tutorial::~Tutorial() {
    gTutorial = NULL;
}

void Tutorial::start(s32 arg) {
    showing = 0;
    unkC = arg;
    step = 0;
    timer = 0;
    player = gPlayer;
}

void Tutorial::release() {
}

void Tutorial::testAccelerate() {
    if (player->actions & PLAYERACT_ACCELERATE) {
        closeBox();
    }
}

void Tutorial::testBrake() {
    if (player->actions & PLAYERACT_BRAKE) {
        closeBox();
    }
}

void Tutorial::testAnySpin() {
    if (didAction(player, PLAYERACT_TURN_LEFT) || didAction(player, PLAYERACT_TURN_RIGHT)) {
        closeBox();
    }
}

void Tutorial::testShortHop() {
    if (player->actions & PLAYERACT_SHORT_HOP) {
        closeBox();
    }
}

void Tutorial::testHighHop() {
    if (player->actions & PLAYERACT_FULL_HOP) {
        closeBox();
    }
}

void Tutorial::testThrowRight() {
    player->showArrowRight();
    if (player->actions & PLAYERACT_THROW_RIGHT) {
        closeBox();
        player->hideArrow();
    }
}

void Tutorial::testThrowLeft() {
    player->showArrowLeft();
    if (player->actions & PLAYERACT_THROW_LEFT) {
        closeBox();
        player->hideArrow();
    }
}

void Tutorial::testPowerThrowRight() {
    player->showArrowRight();
    if (player->actions & PLAYERACT_POWER_THROW_RIGHT) {
        closeBox();
        player->hideArrow();
    }
}

void Tutorial::testPowerThrowLeft() {
    player->showArrowLeft();
    if (player->actions & PLAYERACT_POWER_THROW_LEFT) {
        closeBox();
        player->hideArrow();
    }
}

void Tutorial::testPowerslide() {
    if ((didAction(player, PLAYERACT_SKID_LEFT) || didAction(player, PLAYERACT_SKID_RIGHT)) &&
        didAction(player, PLAYERACT_ACCELERATE) && didAction(player, PLAYERACT_BRAKE)) {
        closeBox();
    }
}

// Runs the current step while the round is on and not paused.
void Tutorial::update(s32 dt) {
    RoundClock* clock = gRoundClock;
    UiManager* hub = gUiManager;
    s32 paused = FALSE;
    if (clock->running == 0 || hub->paused != 0 || clock->isPaused() != 0) {
        paused = TRUE;
    }
    if (paused) {
        return;
    }
    if (showing == 0) {
        runTimedStep(dt, 2000);
    }
    if (player->isInControl() == 0) {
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
            testShortHop();
            break;
        case 3:
            testHighHop();
            break;
        case 4:
            testThrowRight();
            break;
        case 5:
            testPowerThrowRight();
            break;
        case 6:
            testPowerslide();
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

void Tutorial::pauseForStep() {
    if ((gGameSettings->difficulty ^ 2) != 0) {
        RoundClock* clock = gRoundClock;
        UiManager* hub = gUiManager;
        gInputRouter->setMode(0);
        clock->setPaused(1);
        hub->showScreen("TUDY");
    }
}

void Tutorial::resumeRound() {
    InputRouter* router = gInputRouter;
    RoundClock* clock = gRoundClock;
    gUiManager->hideScreen();
    clock->setPaused(0);
    router->setMode(1);
    if (gPlayer != NULL) {
        gPlayer->unpause();
    }
}

// Starts step `step` and, unless the difficulty is 2, pauses the round on the "TUDY" screen.
void Tutorial::startStep(s32 step) {
    if (this->step != step) {
        this->step = step;
        showing = 1;
        timer = 0;
        pauseForStep();
    }
}

// Ends the tutorial's pause: the hub's tutorial screen closes and the round runs again.
void Tutorial::endPause() {
    timer = 0;
    player->actions = 0;
    resumeRound();
    showing = 0;
}

void Tutorial::closeBox() {
    showing = 0;
    gObjectNameTable->find("DUMY")->playSound(0xFA);
}

// Draws the step's text in its box.
void Tutorial::draw() {
    RoundClock* clock = gRoundClock;
    UiManager* hub = gUiManager;
    s32 off = FALSE;
    if (clock->running == 0 || hub->paused != 0) {
        off = TRUE;
    }
    if (!off && exitReached == 0) {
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
            text->color = 1;
            text->drawFormatted(gTutorialTexts[step], dumy, 0.0f, 6.0f, 1.0f, 0);
        }
    }
}

// After `duration` ms the next step starts (its box opens); the last step stays closed.
void Tutorial::runTimedStep(s32 dt, s32 duration) {
    if (step == 18) {
        showing = 0;
    } else {
        timer += dt;
        if (timer > duration) {
            nextStep();
            timer = 0;
            player->actions = 0;
            showing = 1;
            if (step == 18) {
                showing = 0;
            }
        }
    }
}

void Tutorial::addTime(s32 dt) {
    char unused[16];
    timer += dt;
}

void Tutorial::nextStep() {
    step++;
}

void Tutorial::testBundle(s32 dt) {
    s8 max = player->getVar(OBB_VAR_MAXPAPERS);
    s8 cur = player->getVar(OBB_VAR_PAPERS);
    if (cur == max) {
        player->setVar(OBB_VAR_PAPERS, cur - 1);
    }
    if (player->actions & PLAYERACT_BUNDLE) {
        closeBox();
    }
}

void Tutorial::testMailboxDelivery(s32 dt) {
    if (player->actions & PLAYERACT_HIT_MAILBOX) {
        closeBox();
    }
}

void Tutorial::testPorchDelivery(s32 dt) {
    if (player->actions & PLAYERACT_HIT_PORCH) {
        closeBox();
    }
}

void Tutorial::testWindow(s32 dt) {
    if (player->actions & PLAYERACT_HIT_WINDOW) {
        closeBox();
    }
}

void Tutorial::testTrashCan(s32 dt) {
    if (player->actions & PLAYERACT_HIT_TRASH_CAN) {
        closeBox();
    }
}

void Tutorial::testTurbo(s32 dt) {
    if (player->actions & PLAYERACT_TURBO) {
        closeBox();
    }
}

void Tutorial::testUsePowerup(s32 dt) {
    if (player->actions & PLAYERACT_USE_POWERUP) {
        closeBox();
    }
}

void Tutorial::testRampJump(s32 dt) {
    u32 a = player->actions;
    s32 done = FALSE;
    if (a & PLAYERACT_RAMP_JUMP) {
        done = a & PLAYERACT_ACCELERATE;
    }
    if (done) {
        closeBox();
    }
}

void Tutorial::testSpin(s32 dt) {
    s32 done;
    u32 a = player->actions;
    done = FALSE;
    if (a & PLAYERACT_RAMP_JUMP) {
        u32 bit = a & PLAYERACT_TURN_LEFT;
        done = bit != 0;
    }
    if (done) {
        closeBox();
    }
}

void Tutorial::testBackFlip(s32 dt) {
    s32 done;
    u32 a = player->actions;
    done = FALSE;
    if (a & PLAYERACT_RAMP_JUMP) {
        u32 bit = a & PLAYERACT_LEAN_BACK;
        done = bit != 0;
    }
    if (done) {
        closeBox();
    }
}

void Tutorial::testFastSpin(s32 dt) {
    Player* p = player;
    s32 done = FALSE;
    s32 still = FALSE;
    if (p->backGrounded == 0) {
        still = p->frontGrounded == 0;
    }
    if (still) {
        s32 moving = FALSE;
        if (p->skidLeftHeld != 0 || p->skidRightHeld != 0) {
            moving = TRUE;
        }
        if (moving) {
            done = TRUE;
        }
    }
    if (done) {
        closeBox();
    }
}

void Tutorial::testPoseStunt(s32 dt) {
    Player* p = player;
    if ((p->pose1Held | p->pose2Held | p->pose3Held | p->pose4Held) != 0) {
        closeBox();
    }
}

void Tutorial::testForwardFlip(s32 dt) {
    if (gGameSettings->difficulty != 0) {
        s32 done;
        u32 a = player->actions;
        done = FALSE;
        if (a & PLAYERACT_RAMP_JUMP) {
            u32 bit = a & PLAYERACT_LEAN_FORWARD;
            done = bit != 0;
        }
        if (!done) {
            return;
        }
    }
    closeBox();
}
