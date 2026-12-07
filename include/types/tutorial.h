#ifndef TUTORIAL_H
#define TUTORIAL_H

#include "common.h"

class Player;

// tutorial: the tutorial (one instance, gTutorial; the level state makes it for the first
// level of a game). Each step shows its text (gTutorialTexts[step]) on the "DUMY" object under the
// "TBOX" box until the player does what it asks (the player's `actions` bits) or, for the
// timed steps, until its time is up; then the box closes (`showing` 0) and after two seconds
// the next step starts.
class Tutorial {
  public:
    /* 0x00 */ s32 step;    // 0..18; 18 is the end
    /* 0x04 */ s32 showing; // the step's text is up
    /* 0x08 */ Player* player;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 timer;   // ms
    /* 0x14 */ s32 hidden;  // tested by the level table (level_table) on level 0

    Tutorial();
    ~Tutorial();

    void update(s32 dt); // update
    void draw();        // draw
    void testForwardFlip(s32 dt);
    void testPoseStunt(s32 dt);
    void testFastSpin(s32 dt);
    void testBackFlip(s32 dt);
    void testSpin(s32 dt);
    void testRampJump(s32 dt);
    void func_800EA514(s32 dt) asm("func_800EA514");
    void func_800EA570(s32 dt) asm("func_800EA570");
    void func_800EA5CC(s32 dt) asm("func_800EA5CC");
    void func_800EA628(s32 dt) asm("func_800EA628");
    void testPorchDelivery(s32 dt);
    void testMailboxDelivery(s32 dt);
    void func_800EA73C(s32 dt) asm("func_800EA73C");
    void nextStep();                 // next step
    void addTime(s32 dt);           // advances the timer
    void runTimedStep(s32 dt, s32 duration);
    void closeBox();                 // closes the box
    void endPause();                 // stops the tutorial's pause
    void startStep(s32 step);         // starts a step
    void resumeRound();
    void pauseForStep();
    void testPowerslide();
    void testPowerThrowLeft();
    void testPowerThrowRight();
    void testThrowLeft();
    void testThrowRight();
    void testHighHop();
    void testShortHop();
    void testAnySpin();
    void testBrake();
    void testAccelerate();
    void release();
    void start(s32 arg);          // starts the tutorial
};
SIZE_ASSERT(Tutorial, 0x18);

#endif
