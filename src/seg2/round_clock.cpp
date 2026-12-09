#pragma implementation "round_clock.h"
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

// The event's members, emitted at the end of the TU in reverse order.
inline TimedEvent::TimedEvent() {
    id = 0;
    time = 0;
    repeat = 0;
    period = 0;
    kind = 0x27;
    next = NULL;
    arg = 0;
}

inline TimedEvent::~TimedEvent() {
}

inline void TimedEvent::copy(TimedEvent* src) {
    id = src->id;
    time = src->time;
    repeat = src->repeat;
    period = src->period;
    kind = src->kind;
    arg = src->arg;
}


// Fills the clock in for the current level: its time limit, the events all free.
void RoundClock::reset() {
    LevelInfo* level = gLevelTable->levels[gGameSubContext->levelIndex];
    s32 t = level->func_800CDE04();
    s32 i;

    unk0 = 0;
    unk8 = 0;
    slow = 0;
    slowLeft = 0;
    limit = t;
    left = t;
    shown = t;
    elapsed = 0;
    if (level->kind == 7) {
        unk18 = 9;
    } else {
        unk18 = 4;
    }
    clock = 0;
    unk40 = 0;
    dt = 0;
    dtSeconds = 0;
    frames = 0;
    fps = 0;
    running = 1;
    unk38 = 0;
    unk30 = 1;
    lastId = 0;
    active = NULL;
    free = NULL;
    unk50 = 0;
    unk54 = 0;
    rate = 1.0f;
    for (i = 0; i < 0x100; i++) {
        freeEvent(&events[i]);
    }
}

// Ends the round: keeps the level's best grade, and has the player react to it.
#ifdef NON_MATCHING
void RoundClock::endRound()  {  // differs: the subtraction is scheduled before the getThreshold call
    GameSubContext* sub = gGameSubContext;
    LevelRecord* entry;
    Player* player;
    Route* o;
    s32 grade;
    s32 n;
    s32 total;

    onRoundEnd();
    grade = gLevelTable->updateGrade();
    entry = &sub->unk98[sub->levelIndex];
    if ((s32)entry->unk140 < grade) {
        entry->unk140 = grade;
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
                        if (total - o->delivered <= (u8)o->getThreshold(0)) {
                            player->func_80105F10(0x64);
                        } else {
                            player->func_80105F10(0);
                        }
                    } else {
                        player->func_80105F10(0x64);
                    }
                } else {
                    player->func_80105F10(0);
                }
            } else {
                player->func_80105F10(0x64);
            }
            break;
        case 1:
            player->func_80105F10(0x32);
            break;
        case 2:
            player->func_80105F10(0x4B);
            break;
        case 3:
            player->func_80105F10(0x64);
            break;
        default:
            gPlayer->func_80105F10(0x64);
            break;
    }
    func_800CF644();
}
#else
INCLUDE_ASM("src/seg2/round_clock", endRound__10RoundClock);
#endif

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
    if (sub->unkC8 != 0) {
        s32 r = FALSE;
        if (((LevelInfo*)gGameSubContext->unk5DC)->kind == 7) {
            r = gLevelTable->isGoalMet() != 0;
        }
        unk18 = r ? 9 : 4;
        if (left < -unk18) {
            unk38 = 0;
            running = 0;
        } else if (unk30) {
            if (left < 0x1F && before >= 0x1F) {
                warnThirtySeconds();
            }
            if ((u32)(left - 1) < 6 && left < before) {
                warnLastSeconds();
            }
            if (running) {
                s32 end = FALSE;
                if (left <= 0 || gLevelTable->isGoalMet() != 0 ||
                    (gGameSubContext->unk168 != 0 && clock > 30000)) {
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
    } else if (left < -unk18) {
        unk38 = 0;
        running = 0;
    }
    fireDueEvents(ms);
}

// Measures the frame rate over the last 15 frames.
#ifdef NON_MATCHING
void RoundClock::updateFrameRate()  {  // differs: the table address is loaded earlier
    u32 now;
    s32 sum;
    u32 i;
    u32* p;

    frames++;
    now = osGetTime() * 64 / 3000;
    gFrameTimes[gFrameTimeIndex % 15] = now - gLastFrameTime;
    gFrameTimeIndex = (gFrameTimeIndex + 1) % 15;
    sum = 0;
    p = gFrameTimes;
    for (i = 0; i < 15; i++) {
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
#else
INCLUDE_ASM("src/seg2/round_clock", updateFrameRate__10RoundClock);
#endif

// The queued event `id`, or NULL.
static inline TimedEvent* findEvent(RoundClock* clock, s32 id) {
    TimedEvent* e;

    for (e = clock->active; e != NULL; e = e->next) {
        if (e->id == id) {
            return e;
        }
    }
    return NULL;
}

// Takes an unused event, or NULL.
static inline TimedEvent* allocEvent(RoundClock* clock) {
    TimedEvent* e = clock->free;
    if (e != NULL) {
        clock->free = e->next;
    }
    return e;
}

// Queues a copy of `ev` (its time relative to now) under a new id, given back in ev->id.
static inline void queueEvent(RoundClock* clock, TimedEvent* ev) {
    TimedEvent* n;
    TimedEvent* prev;
    TimedEvent* cur;

    clock->cancel(ev);
    n = ::allocEvent(clock);
    if (n != NULL) {
        n->id = ev->id = ++clock->lastId;
        n->time = ev->time + clock->clock;
        n->repeat = ev->repeat;
        n->period = ev->period;
        n->arg = ev->arg;
        n->kind = ev->kind;
        prev = NULL;
        for (cur = clock->active; cur != NULL && cur->time < n->time; cur = cur->next) {
            prev = cur;
        }
        n->next = cur;
        if (prev != NULL) {
            prev->next = n;
        } else {
            clock->active = n;
        }
    }
}

// Moves the queued event ev->id to ev->time (relative to when it was queued) plus `delay`.
void RoundClock::reschedule(TimedEvent* ev, s32 delay) {
    TimedEvent* e = ::findEvent(this, ev->id);

    if (e != NULL) {
        TimedEvent tmp;
        tmp.copy(e);
        tmp.time = ev->time - (clock - tmp.time) + delay;
        unqueue(e);
        queueEvent(this, &tmp);
        ev->id = tmp.id;
    }
}

u32 SpanTimer_Now(void) {
    return osGetTime();
}

void SpanTimer_Invalidate(void) {
    gSpanTimerCount = 0xFFFFFFFF;
}

// The mean of the timed spans.
u32 SpanTimer_GetMean(void) {
    return gSpanTimerTotal / gSpanTimerCount;
}

// Ends a timed span.
#ifdef NON_MATCHING
void SpanTimer_End(void)  {  // differs: two adds in the other order
    gSpanTimerCurrent += SpanTimer_Now();
    gSpanTimerCount += 1;
    gSpanTimerTotal += gSpanTimerCurrent;
}
#else
INCLUDE_ASM("src/seg2/round_clock", SpanTimer_End);
#endif

// Starts a timed span.
void SpanTimer_Start(void) {
    gSpanTimerCurrent = -SpanTimer_Now();
}

void SpanTimer_Reset(void) {
    gSpanTimerCount = 0;
    gSpanTimerTotal = 0;
    gSpanTimerCurrent = 0;
}

// Adds `seconds` to the time limit while the round runs.
void RoundClock::addSecondsWhileRunning(s32 seconds) {
    s32 ok = FALSE;

    if (left > 0 && gGameSubContext->unk18 == 0) {
        ok = running != 0;
    }
    if (ok) {
        limit += seconds;
        left = limit - clock / 1000;
    }
}

void RoundClock::onRoundEnd() {
}

void RoundClock::func_800CF5C0() {
}

void RoundClock::warnLastSeconds() {
    gPlayer->playSound(S_Hit1);
}

void RoundClock::func_800CF5FC() {
}

void RoundClock::warnThirtySeconds() {
    gPlayer->playSound(S_CURSMOVE);
}

void RoundClock::stop() {
    running = 0;
    unk38 = 0;
}

// Stops the clock: the limit becomes the time taken.
void RoundClock::func_800CF644(GameSession* unused) {
    if (running) {
        running = 0;
        slow = 0;
        slowLeft = 0;
        unk38 = 1;
        limit = elapsed / 1000;
        gGameObjectManager->endSlowMotion();
        gPlayer->unfreeze();
        gGameObjectManager->broadcast(0x36);
        gChaseCamera->applyZoomPreset(6);
        gChaseCamera->setBlendRate(5.0f);
    }
    gInputRouter->checkRumblePaks();
}

void RoundClock::release() {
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

// Fires the events that are due, requeueing the repeating ones.
#ifdef NON_MATCHING
void RoundClock::fireDueEvents(u32 ms)  {  // differs: registers differ in the requeue loop
    TimedEvent* e;
    TimedEvent* prev;
    TimedEvent* cur;

    while (1) {
        TimedEvent* head = active;
        if (head == NULL || head->time > clock) {
            break;
        }
        e = head;
        prev = NULL;
        if (e->repeat == 0) {
            active = e->next;
            e->next = free;
            free = e;
        } else {
            e->repeat--;
            e->time += e->period;
            cur = e->next;
            active = cur;
            for (; cur != NULL && cur->time < e->time; cur = cur->next) {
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
#else
INCLUDE_ASM("src/seg2/round_clock", fireDueEvents__10RoundClockUl);
#endif

// Cancels the queued event ev->id.
void RoundClock::cancel(TimedEvent* ev) {
    TimedEvent* e = ::findEvent(this, ev->id);

    if (e != NULL) {
        unqueue(e);
    }
}

TimedEvent* RoundClock::findEvent(s32 id) {
    return ::findEvent(this, id);
}

void RoundClock::queue(TimedEvent* ev) {
    queueEvent(this, ev);
}

TimedEvent* RoundClock::allocEvent() {
    return ::allocEvent(this);
}

void RoundClock::freeEvent(TimedEvent* e) {
    if (e != NULL) {
        e->next = free;
        free = e;
    }
}

// Ends the slow time.
void RoundClock::endSlowTime() {
    slow = 0;
    slowLeft = 0;
    gGameObjectManager->endSlowMotion();
}

// Slows the time for `ms` more.
void RoundClock::startSlowTime(u32 ms) {
    slow = 1;
    slowLeft += ms;
    gGameObjectManager->slowAll(ms);
}

// Adds `seconds` to the time limit.
void RoundClock::addSeconds(s32 seconds) {
    s32 l = left + seconds;
    limit += seconds;
    left = l;
    shown = l;
}

// Unless GameSubContext::unk10 is set, adds gSecondsPerSubscriber seconds per gRoute subscriber.
void RoundClock::addSubscriberTime() {
    if (gGameSubContext->unk10 == 0) {
        Route* o = gRoute;
        o->updateStats();
        limit += gSecondsPerSubscriber * o->subscribers;
    }
    left = limit;
    shown = limit;
}

#ifdef NON_MATCHING
void RoundClock::setPaused(s32 on)  {  // differs: gGameSubContext is loaded before gInputRouter
    GameSubContext* sub = gGameSubContext;
    InputRouter* t = gInputRouter;

    sub->unk5CC = on;
    if (on) {
        t->pauseRumble(0);
        t->checkRumblePaks();
    } else {
        t->resumeRumble(0);
    }
}
#else
INCLUDE_ASM("src/seg2/round_clock", setPaused__10RoundClockl);
#endif

s32 RoundClock::isPaused() {
    return gGameSubContext->unk5CC;
}

RoundClock::~RoundClock() {
    gRoundClock = NULL;
}

RoundClock::RoundClock()
    : unk4(0x96), slow(0), slowLeft(0), dt(0), dtSeconds(0), clock(0), unk40(0), frames(0), fps(0),
      rate(1.0f) {
    gRoundClock = this;
}
