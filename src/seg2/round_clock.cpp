#include "common.h"
#include "types/game.h"
#include "types/level_table.h"
#include "types/scripted_object.h"
#include "types/round_clock.h"
#include "types/input_router.h"
#include "types/route.h"
#include "src/seg2/level_table.h"
#include "src/seg2/game_settings.h"
#include "src/seg2/round_clock.h"
#include "src/seg2/camera_driver.h"
#include "src/seg2/chase_camera.h"
#include "src/seg2/input_router.h"
#include "types/game_object_manager.h"
#include "src/seg2/game_object_manager.h"
#include "src/seg2/scripted_object.h"
#include "src/seg2/player.h"
#include "ids/sounds.h"
#include "ids/tokens/obb.h"

RoundClock* gRoundClock = NULL;
s32 D_801274D4 = 15;
u32 gFrameTimeIndex = 0;
u32 gLastFrameTime = 0;
u32 gSpanTimerTotal = 0;
s32 gSpanTimerCurrent = 0;
u32 gSpanTimerCount = 0xFFFFFFFF;
u32 gFrameTimes[15] = { 0 };

TimedEvent::TimedEvent() {
    id = 0;
    time = 0;
    repeat = 0;
    period = 0;
    kind = 0x27;
    next = NULL;
    arg = 0;
}

TimedEvent::~TimedEvent() {
}

void TimedEvent::copy(TimedEvent* src) {
    id = src->id;
    time = src->time;
    repeat = src->repeat;
    period = src->period;
    kind = src->kind;
    arg = src->arg;
}

RoundClock::RoundClock()
    : unk4(150), slow(0), slowLeft(0), dt(0), dtSeconds(0), clock(0), unk40(0), frames(0), fps(0),
      rate(1.0f) {
    gRoundClock = this;
}

RoundClock::~RoundClock() {
    gRoundClock = NULL;
}

static inline s32 levelKind(LevelInfo* level) {
    return level->kind;
}

// Fills the clock in for the current level: its time limit, the events all free.
void RoundClock::reset() {
    LevelInfo* level = gLevelTable->levels[gGameSubContext->levelIndex];
    s32 t = level->getTimeLimit();
    s32 i;

    unk0 = 0;
    held = 0;
    slow = 0;
    slowLeft = 0;
    limit = t;
    left = t;
    shown = t;
    elapsed = 0;
    if (levelKind(level) == 7) {
        endDelay = 9;
    } else {
        endDelay = 4;
    }
    clock = 0;
    unk40 = 0;
    dt = 0;
    dtSeconds = 0;
    frames = 0;
    fps = 0;
    running = 1;
    ending = 0;
    this->timed = 1;
    lastId = 0;
    active = NULL;
    free = NULL;
    unk50 = 0;
    unk54 = 0;
    rate = 1.0f;
    for (i = 0; i < 256; i++) {
        freeEvent(&events[i]);
    }
}

// Ends the round: keeps the level's best grade, and has the player react to it.
void RoundClock::endRound() {
    GameSubContext* sub = gGameSubContext;
    LevelRecord* entry;
    Player* player;
    Route* o;
    s32 grade;
    s32 n;
    s32 total;

    onRoundEnd();
    grade = gLevelTable->updateGrade();
    entry = &sub->levelRecords[sub->levelIndex];
    if ((s32)entry->bestGrade < grade) {
        entry->bestGrade = grade;
    }
    player = gPlayer;
    player->playSound(S_WOBBLE);
    switch (grade) {
        case 0:
            if (gLevelTable->isGoalMet() == 0) {
                o = gRoute;
                n = o->getCount();
                if (n > 0) {
                    o->updateStats();
                    total = o->subscribers;
                    if (n != total) {
                        o->updateStats();
                        s32 delivered = o->delivered;
                        if ((u8)o->getThreshold(0) >= total - delivered) {
                            player->setRoundResult(100);
                        } else {
                            player->setRoundResult(0);
                        }
                    } else {
                        player->setRoundResult(100);
                    }
                } else {
                    player->setRoundResult(0);
                }
            } else {
                player->setRoundResult(100);
            }
            break;
        case 1:
            player->setRoundResult(50);
            break;
        case 2:
            player->setRoundResult(75);
            break;
        case 3:
            player->setRoundResult(100);
            break;
        default:
            gPlayer->setRoundResult(100);
            break;
    }
    startEnding();
}

// Advances the clock by `ms` (a sixth of it while slowed), counts the time left down (warning
// sounds at 30 s and the last 6 s), ends the round when the time is up, fires the due events.
void RoundClock::update(u32 ms) {
    s32 before;

    if (slow) {
        if (!(ms < slowLeft)) {
            endSlowTime();
        } else {
            slowLeft -= ms;
        }
        elapsed += ms / 6;
    } else {
        elapsed += ms;
    }
    dt = ms;
    dtSeconds = ms * 0.001f;
    before = left;
    clock += ms;
    left = limit - elapsed / 1000;
    GameSubContext* sub = gGameSubContext;
    if (left > 0) {
        shown = left;
    } else if (left == 0 && shown == 1) {
        shown = 0;
    }
    if (sub->timed != 0) {
        s32 r = FALSE;
        if (levelKind(gGameSubContext->levelInfo) == 7) {
            r = gLevelTable->isGoalMet() != 0;
        }
        endDelay = r ? 9 : 4;
        if (left < -endDelay) {
            ending = 0;
            running = 0;
        } else if (this->timed) {
            if (left < 31 && before >= 31) {
                warnThirtySeconds();
            }
            if ((u32)(left - 1) < 6 && left < before) {
                warnLastSeconds();
            }
            if (running) {
                s32 end = FALSE;
                if (left <= 0 || gLevelTable->isGoalMet() != 0 ||
                    (gGameSubContext->playingDemo != 0 && clock > 30000)) {
                    end = TRUE;
                }
                if (end) {
                    endRound();
                }
            }
        }
    } else if (running) {
        if (gLevelTable->isGoalMet() != 0) {
            endRound();
            left = 0;
        }
    } else if (left < -endDelay) {
        ending = 0;
        running = 0;
    }
    fireDueEvents(ms);
}

// Measures the frame rate over the last 15 frames.
void RoundClock::updateFrameRate(s32 dt) {
    u32 now;
    s32 sum;
    u32 i;
    u32* p;

    frames++;
    now = osGetTime() * 64 / 3000;
    gFrameTimes[gFrameTimeIndex % 15] = now - gLastFrameTime;
    gFrameTimeIndex = (gFrameTimeIndex + 1) % 15;
    sum = 0;
    for (i = 0, p = gFrameTimes; i < 15; i++) {
        sum += *p++;
    }
    fps = 15000000.0f / sum;
    rate = fps / 30.0f;
    gLastFrameTime = now;
    if (rate < 0.5f) {
        rate = 0.5f;
    } else if (rate > 1.5f) {
        rate = 1.5f;
    }
}

s32 RoundClock::isPaused() {
    return gGameSubContext->clockPaused;
}

static inline InputRouter* inputRouter() {
    return gInputRouter;
}

void RoundClock::setPaused(s32 on) {
    GameSubContext* sub = gGameSubContext;
    InputRouter* t = inputRouter();
    sub->clockPaused = on;
    if (on) {
        t->pauseRumble(0);
        t->checkRumblePaks();
    } else {
        t->resumeRumble(0);
    }
}

// Unless GameSubContext::autoRun is set, adds gSecondsPerSubscriber seconds per gRoute subscriber.
void RoundClock::addSubscriberTime() {
    if (gGameSubContext->autoRun == 0) {
        Route* o = gRoute;
        o->updateStats();
        limit += gSecondsPerSubscriber * o->subscribers;
    }
    left = limit;
    shown = limit;
}

// Adds `seconds` to the time limit.
void RoundClock::addSeconds(s32 seconds) {
    s32 l = left + seconds;
    limit += seconds;
    left = l;
    shown = l;
}

// Slows the time for `ms` more.
void RoundClock::startSlowTime(u32 ms) {
    slow = 1;
    slowLeft += ms;
    gGameObjectManager->slowAll(ms);
}

// Ends the slow time.
void RoundClock::endSlowTime() {
    slow = 0;
    slowLeft = 0;
    gGameObjectManager->endSlowMotion();
}

void RoundClock::freeEvent(TimedEvent* e) {
    if (e != NULL) {
        e->next = free;
        free = e;
    }
}

// Takes an unused event, or NULL.
TimedEvent* RoundClock::allocEvent() {
    TimedEvent* e = free;
    if (e != NULL) {
        free = e->next;
    }
    return e;
}

// Queues a copy of `ev` (its time relative to now) under a new id, given back in ev->id.
void RoundClock::queue(TimedEvent* ev) {
    TimedEvent* n;
    TimedEvent* prev;
    TimedEvent* cur;

    cancel(ev);
    n = allocEvent();
    if (n != NULL) {
        n->id = ev->id = ++lastId;
        n->time = ev->time + clock;
        n->repeat = ev->repeat;
        n->period = ev->period;
        n->arg = ev->arg;
        n->kind = ev->kind;
        prev = NULL;
        for (cur = active; cur != NULL && cur->time < n->time; cur = cur->next) {
            prev = cur;
        }
        n->next = cur;
        if (prev != NULL) {
            prev->next = n;
        } else {
            active = n;
        }
    }
}

// The queued event `id`, or NULL.
TimedEvent* RoundClock::findEvent(s32 id) {
    TimedEvent* e;

    for (e = active; e != NULL; e = e->next) {
        if (e->id == id) {
            return e;
        }
    }
    return NULL;
}

// Moves the queued event ev->id to ev->time (relative to when it was queued) plus `delay`.
void RoundClock::reschedule(TimedEvent* ev, s32 delay) {
    TimedEvent* e = findEvent(ev->id);

    if (e != NULL) {
        TimedEvent tmp;
        tmp.copy(e);
        tmp.time = ev->time - (clock - tmp.time) + delay;
        unqueue(e);
        queue(&tmp);
        ev->id = tmp.id;
    }
}

// Cancels the queued event ev->id.
void RoundClock::cancel(TimedEvent* ev) {
    TimedEvent* e = findEvent(ev->id);

    if (e != NULL) {
        unqueue(e);
    }
}

// Fires the events that are due, requeueing the repeating ones.
void RoundClock::fireDueEvents(u32 ms) {


    while (active != NULL && active->time <= clock) {
        TimedEvent* e = active;
        TimedEvent* prev = NULL;
        if (e->repeat == 0) {
            active = e->next;
            e->next = free;
            free = e;
        } else {
            TimedEvent* cur;

            e->repeat--;
            e->time += e->period;
            active = e->next;
            for (cur = active; cur != NULL && cur->time < e->time; cur = cur->next) {
                prev = cur;
            }
            e->next = cur;
            if (prev == NULL) {
                active = e;
            } else {
                prev->next = e;
            }
        }
        e->arg->handleEvent(e->kind);
    }
}

// Takes `e` off the queue into the unused events.
void RoundClock::unqueue(TimedEvent* e) {
    TimedEvent* prev;
    TimedEvent* cur;

    if (e != NULL && active != NULL) {
        prev = NULL;
        if (active != e) {
            for (prev = active; (cur = prev->next) != e; prev = cur) {
            }
        }
        if (prev != NULL) {
            prev->next = e->next;
        } else {
            active = active->next;
        }
        if (e != NULL) {
            e->next = free;
            free = e;
        }
    }
}

void RoundClock::release() {
}

// Stops the clock: the limit becomes the time taken.
void RoundClock::startEnding() {
    if (running) {
        running = 0;
        slow = 0;
        slowLeft = 0;
        ending = 1;
        limit = elapsed / 1000;
        gGameObjectManager->endSlowMotion();
        gPlayer->unfreeze();
        gGameObjectManager->broadcast(OBB_EV_LevelOver);
        gChaseCamera->applyZoomPreset(6);
        gChaseCamera->setBlendRate(5.0f);
    }
    gInputRouter->checkRumblePaks();
}

void RoundClock::stop() {
    running = 0;
    ending = 0;
}

void RoundClock::warnThirtySeconds() {
    gPlayer->playSound(S_CURSMOVE);
}

void RoundClock::func_800CF5FC() {
}

void RoundClock::warnLastSeconds() {
    gPlayer->playSound(S_Hit1);
}

void RoundClock::func_800CF5C0() {
}

void RoundClock::onRoundEnd() {
}

// Adds `seconds` to the time limit while the round runs.
void RoundClock::addSecondsWhileRunning(s32 seconds) {
    s32 ok = FALSE;

    if (left > 0 && gGameSubContext->headlineRun == 0) {
        ok = running != 0;
    }
    if (ok) {
        limit += seconds;
        left = limit - clock / 1000;
    }
}

void SpanTimer_Reset(void) {
    gSpanTimerCount = 0;
    gSpanTimerTotal = 0;
    gSpanTimerCurrent = 0;
}

// Starts a timed span.
void SpanTimer_Start(void) {
    gSpanTimerCurrent = -SpanTimer_Now();
}

// Ends a timed span.
void SpanTimer_End(void) {
    gSpanTimerCurrent += SpanTimer_Now();
    gSpanTimerTotal += gSpanTimerCurrent;
    gSpanTimerCount++;
}

// The mean of the timed spans.
u32 SpanTimer_GetMean(void) {
    return gSpanTimerTotal / gSpanTimerCount;
}

void SpanTimer_Invalidate(void) {
    gSpanTimerCount = 0xFFFFFFFF;
}

u32 SpanTimer_Now(void) {
    return osGetTime();
}
