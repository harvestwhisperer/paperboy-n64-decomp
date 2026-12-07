#include "common.h"
#include "types/unk_800EADD0.h"
#include "types/unk_80128FD8.h"
#include "types/unk_800B6950.h"
#include "types/unk_800CFBA0.h"
#include "types/game.h"
#include "src/seg2/tu_94390.h"
#include "src/seg2/tu_967F0.h"
#include "src/seg2/tu_97030.h"
#include "src/seg2/tu_9D0B0.h"
#include "src/seg2/tu_A2C70.h"
#include "src/seg2/tu_CA860.h"
#include "src/seg2/tu_B2220.h"
#include "src/seg2/tu_DBE20.h"

INCLUDE_RODATA("src/seg2/tu_B2220", D_800B8520);

// Steps 2..6: wait for one of the player's actions, then close the box.
static inline void waitTrick(Unk_800EADD0* t) {
    if (t->player->actions & 0x200) {
        t->func_800EA884();
    }
}

static inline void waitJump(Unk_800EADD0* t) {
    if (t->player->actions & 0x400) {
        t->func_800EA884();
    }
}

static inline void waitThrowLeft(Unk_800EADD0* t) {
    t->player->func_80105F88();
    if (t->player->actions & 0x4000) {
        t->func_800EA884();
        t->player->func_80105F30();
    }
}

static inline void waitThrowRight(Unk_800EADD0* t) {
    t->player->func_80105F88();
    if (t->player->actions & 0x1000) {
        t->func_800EA884();
        t->player->func_80105F30();
    }
}

static inline void waitSpeed(Unk_800EADD0* t) {
    u32 a = t->player->actions;
    s32 done = FALSE;
    if (((a & 0x10) || (a & 0x20) == 0x20) && (a & 1) && (a & 2)) {
        done = TRUE;
    }
    if (done) {
        t->func_800EA884();
    }
}

#ifdef NON_MATCHING
// differs: the step-6 test folds 0x10|0x20 into one mask; D_801274D0 not in a0 for func_800CFB3C
// Runs the current step while the round is on and not paused.
void Unk_800EADD0::func_800E9E40(s32 dt) {
    Unk_800CFBA0* clock = D_801274D0;
    Unk_800B6950* hub = D_80128010;
    s32 paused = FALSE;
    if (clock->running == 0 || hub->unkB4 != 0 || clock->func_800CFB3C() != 0) {
        paused = TRUE;
    }
    if (paused) {
        return;
    }
    if (showing == 0) {
        func_800EA80C(dt, 2000);
    }
    if (player->func_80106140() == 0) {
        return;
    }
    switch (step) {
        case 0:
            func_800EA80C(dt, 9000);
            break;
        case 1:
            func_800EA80C(dt, 12000);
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
            func_800EA6E0(dt);
            break;
        case 9:
            func_800EA684(dt);
            break;
        case 11:
            func_800EA4AC(dt);
            break;
        case 12:
            func_800EA440(dt);
            break;
        case 13:
            func_800EA24C(dt);
            break;
        case 14:
            func_800EA3D0(dt);
            break;
        case 15:
            func_800EA33C(dt);
            break;
        case 16:
            func_800EA2D0(dt);
            break;
        case 17:
            showing = 1;
            func_800EA80C(dt, 7000);
            break;
        case 8:
        case 10:
            showing = 1;
            func_800EA80C(dt, 2000);
            break;
    }
}
#else
INCLUDE_ASM("src/seg2/tu_B2220", func_800E9E40);
#endif

// Pauses the round on the hub's "TUDY" screen while the step's text is up (not on difficulty 2).
static inline void pauseForStep() {
    if ((D_801274A0->difficulty ^ 2) != 0) {
        Unk_800CFBA0* clock = D_801274D0;
        Unk_800B6950* hub = D_80128010;
        D_80127700->func_800D5914(0);
        clock->func_800CFAE4(1);
        hub->func_800DCED4("TUDY");
    }
}

// Closes the box: the "DUMY" object plays its closing animation (0xFA).
static inline void closeBox(Unk_800EADD0* t) {
    t->showing = 0;
    ((Unk_800B8BC8*)D_80127310->func_800CC3B8("DUMY"))->vfunc44(0xFA);
}

// Draws the step's text in its box.
void Unk_800EADD0::func_800EA0DC() {
    Unk_800CFBA0* clock = D_801274D0;
    Unk_800B6950* hub = D_80128010;
    s32 off = FALSE;
    if (clock->running == 0 || hub->unkB4 != 0) {
        off = TRUE;
    }
    if (!off && hidden == 0) {
        Unk_801158A8* text = D_80129060;
        Vec3f pos = { 0.0f, 2.5f, 0.0f };
        text->scale = 1.0f;
        if (showing != 0 && step != 0) {
            Unk_800B8BC8* box = (Unk_800B8BC8*)D_80127310->func_800CC3B8("TBOX");
            box->vfunc32(&pos, 1);
            box->func_800FA544();
            box->vfunc27();
            box->func_800FA530();
            Unk_800B8BC8* dumy = (Unk_800B8BC8*)D_80127310->func_800CC3B8("DUMY");
            text->unk14 = 1;
            text->func_80114BB0(D_80128634[step], dumy, 0.0f, 6.0f, 1.0f, 0);
        }
    }
}

void Unk_800EADD0::func_800EA24C(s32 dt) {
    if (D_801274A0->difficulty != 0) {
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
    closeBox(this);
}

void Unk_800EADD0::func_800EA2D0(s32 dt) {
    Unk_80128FD8* p = player;
    if ((p->unk184 | p->unk188 | p->unk18C | p->unk190) != 0) {
        closeBox(this);
    }
}

void Unk_800EADD0::func_800EA33C(s32 dt) {
    Unk_80128FD8* p = player;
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
        closeBox(this);
    }
}

void Unk_800EADD0::func_800EA3D0(s32 dt) {
    s32 done;
    u32 a = player->actions;
    done = FALSE;
    if (a & 0x10000000) {
        u32 bit = a & 0x08000000;
        done = bit != 0;
    }
    if (done) {
        closeBox(this);
    }
}

void Unk_800EADD0::func_800EA440(s32 dt) {
    s32 done;
    u32 a = player->actions;
    done = FALSE;
    if (a & 0x10000000) {
        u32 bit = a & 4;
        done = bit != 0;
    }
    if (done) {
        closeBox(this);
    }
}

void Unk_800EADD0::func_800EA4AC(s32 dt) {
    u32 a = player->actions;
    s32 done = FALSE;
    if (a & 0x10000000) {
        done = a & 1;
    }
    if (done) {
        closeBox(this);
    }
}

void Unk_800EADD0::func_800EA514(s32 dt) {
    if (player->actions & 0x02000000) {
        closeBox(this);
    }
}

void Unk_800EADD0::func_800EA570(s32 dt) {
    if (player->actions & 0x100000) {
        closeBox(this);
    }
}

void Unk_800EADD0::func_800EA5CC(s32 dt) {
    if (player->actions & 0x01000000) {
        closeBox(this);
    }
}

void Unk_800EADD0::func_800EA628(s32 dt) {
    if (player->actions & 0x800000) {
        closeBox(this);
    }
}

void Unk_800EADD0::func_800EA684(s32 dt) {
    if (player->actions & 0x400000) {
        closeBox(this);
    }
}

void Unk_800EADD0::func_800EA6E0(s32 dt) {
    if (player->actions & 0x200000) {
        closeBox(this);
    }
}

void Unk_800EADD0::func_800EA73C(s32 dt) {
    s8 max = player->func_80100FF0(0x38);
    s8 cur = player->func_80100FF0(0x37);
    if (cur == max) {
        player->func_80101030(0x37, cur - 1);
    }
    if (player->actions & 0x80000) {
        closeBox(this);
    }
}

void Unk_800EADD0::func_800EA7E4() {
    step++;
}

#ifdef NON_MATCHING
// differs: the ROM allocates an empty 16-byte frame
void Unk_800EADD0::func_800EA7F4(s32 dt) {
    timer += dt;
}
#else
INCLUDE_ASM("src/seg2/tu_B2220", func_800EA7F4);
#endif

// Starts the next step: its box opens.
static inline void nextStep(Unk_800EADD0* t) {
    t->func_800EA7E4();
    t->timer = 0;
    t->player->actions = 0;
    t->showing = 1;
}

// Advances the step timer.
static inline void addTime(Unk_800EADD0* t, s32 dt) {
    t->timer += dt;
}

#ifdef NON_MATCHING
// differs: the ROM copies this to a0 again for func_800EA7E4
// After `duration` ms the next step starts (its box opens); the last step stays closed.
void Unk_800EADD0::func_800EA80C(s32 dt, s32 duration) {
    if (step != 18) {
        addTime(this, dt);
        if (duration < timer) {
            nextStep(this);
            if (step == 18) {
                showing = 0;
            }
        }
    } else {
        showing = 0;
    }
}
#else
INCLUDE_ASM("src/seg2/tu_B2220", func_800EA80C);
#endif

void Unk_800EADD0::func_800EA884() {
    closeBox(this);
}

#ifdef NON_MATCHING
// differs: s0/s1 swapped (the clock, the camera)
// Ends the tutorial's pause: the hub's tutorial screen closes and the round runs again.
void Unk_800EADD0::func_800EA8C8() {
    Unk_800CFBA0* clock = D_801274D0;
    Unk_800D5E54* camera;
    timer = 0;
    player->actions = 0;
    camera = D_80127700;
    D_80128010->func_800DE878();
    clock->func_800CFAE4(0);
    camera->func_800D5914(1);
    if (D_80128FD8 != NULL) {
        D_80128FD8->func_80105D84();
    }
    showing = 0;
}
#else
INCLUDE_ASM("src/seg2/tu_B2220", func_800EA8C8);
#endif

// Starts step `step` and, unless the difficulty is 2, pauses the round on the "TUDY" screen.
void Unk_800EADD0::func_800EA958(s32 step) {
    if (this->step != step) {
        this->step = step;
        showing = 1;
        timer = 0;
        pauseForStep();
    }
}

void Unk_800EADD0::func_800EA9E4() {
    Unk_800D5E54* camera = D_80127700;
    Unk_800CFBA0* clock = D_801274D0;
    D_80128010->func_800DE878();
    clock->func_800CFAE4(0);
    camera->func_800D5914(1);
    if (D_80128FD8 != NULL) {
        D_80128FD8->func_80105D84();
    }
}

void Unk_800EADD0::func_800EAA58() {
    pauseForStep();
}

#ifdef NON_MATCHING
// differs: 0x10|0x20 folded into one mask
void Unk_800EADD0::func_800EAACC() {
    waitSpeed(this);
}
#else
INCLUDE_ASM("src/seg2/tu_B2220", func_800EAACC);
#endif

void Unk_800EADD0::func_800EAB24() {
    player->func_80105FE4();
    if (player->actions & 0x800) {
        func_800EA884();
        player->func_80105F30();
    }
}

void Unk_800EADD0::func_800EAB78() {
    waitThrowRight(this);
}

void Unk_800EADD0::func_800EABCC() {
    player->func_80105FE4();
    if (player->actions & 0x2000) {
        func_800EA884();
        player->func_80105F30();
    }
}

void Unk_800EADD0::func_800EAC20() {
    waitThrowLeft(this);
}

void Unk_800EADD0::func_800EAC74() {
    waitJump(this);
}

void Unk_800EADD0::func_800EACA4() {
    waitTrick(this);
}

#ifdef NON_MATCHING
// differs: 4|8 folded into one mask
void Unk_800EADD0::func_800EACD4() {
    u32 a = player->actions;
    s32 done = FALSE;
    if (a & 4) {
        done = TRUE;
    } else if (a & 8) {
        done = TRUE;
    }
    if (done) {
        func_800EA884();
    }
}
#else
INCLUDE_ASM("src/seg2/tu_B2220", func_800EACD4);
#endif

void Unk_800EADD0::func_800EAD1C() {
    if (player->actions & 2) {
        func_800EA884();
    }
}

void Unk_800EADD0::func_800EAD4C() {
    if (player->actions & 1) {
        func_800EA884();
    }
}

void Unk_800EADD0::func_800EAD7C() {
}

void Unk_800EADD0::func_800EAD84(s32 arg) {
    showing = 0;
    unkC = arg;
    step = 0;
    timer = 0;
    player = D_80128FD8;
}

#ifdef NON_MATCHING
// differs: matches; needs its atlas name (_._12Unk_800EADD0)
Unk_800EADD0::~Unk_800EADD0() {
    D_80128630 = NULL;
}
#else
INCLUDE_ASM("src/seg2/tu_B2220", func_800EADA4);
#endif

Unk_800EADD0::Unk_800EADD0() {
    D_80128630 = this;
    hidden = 0;
}
