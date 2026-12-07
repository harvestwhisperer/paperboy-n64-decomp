#ifndef ROUND_CLOCK_H
#define ROUND_CLOCK_H

// The event's inline members are emitted (global) in round_clock.
#pragma interface

#include "common.h"

class GameSession;
class ScriptedObject;

// A timed event of RoundClock's queue (0x1C bytes): it fires at `time` (ms of the round,
// RoundClock::clock) with `kind`/`arg` (handleEvent), then `repeat` more times every
// `period` ms.
class TimedEvent {
  public:
    /* 0x00 */ s32 id;
    /* 0x04 */ u32 time;
    /* 0x08 */ s32 repeat;
    /* 0x0C */ u32 period;
    /* 0x10 */ s32 kind; // 0x27 when built
    /* 0x14 */ TimedEvent* next;
    /* 0x18 */ ScriptedObject* arg; // the object whose script gets `kind`

    // Inline, defined in round_clock.
    TimedEvent();
    ~TimedEvent();
    void copy(TimedEvent* src);
};
SIZE_ASSERT(TimedEvent, 0x1C);

// round_clock: the round's clock (one instance, gRoundClock; the game session's unk28): the time
// limit and what is left of it in seconds, the elapsed time in ms (slowed to a sixth while
// `slow` lasts), the frame rate, and a queue of timed events (`events`, kept sorted by time in
// `active`, the unused ones in `free`).
class RoundClock {
  public:
    /* 0x0000 */ s32 unk0;
    /* 0x0004 */ s32 unk4;       // 0x96 when built
    /* 0x0008 */ s32 unk8;
    /* 0x000C */ s32 slow;       // set: time runs at a sixth for `slowLeft` ms
    /* 0x0010 */ u32 slowLeft;
    /* 0x0014 */ s32 limit;      // seconds
    /* 0x0018 */ s32 unk18;      // 4, or 9 on a kind-7 level
    /* 0x001C */ s32 left;       // seconds: limit - elapsed / 1000
    /* 0x0020 */ s32 elapsed;    // ms
    /* 0x0024 */ u32 dt;         // ms of the last frame
    /* 0x0028 */ f32 dtSeconds;
    /* 0x002C */ s32 shown;      // `left` while positive
    /* 0x0030 */ s32 unk30;
    /* 0x0034 */ s32 running;
    /* 0x0038 */ s32 unk38;
    /* 0x003C */ u32 clock;      // ms, not slowed
    /* 0x0040 */ s32 unk40;
    /* 0x0044 */ s32 frames;
    /* 0x0048 */ f32 fps;
    /* 0x004C */ f32 rate;       // fps / 30, 0.5..1.5
    /* 0x0050 */ s32 unk50;
    /* 0x0054 */ s32 unk54;
    /* 0x0058 */ s32 lastId;
    /* 0x005C */ TimedEvent events[0x100];
    /* 0x1C5C */ TimedEvent* active;
    /* 0x1C60 */ TimedEvent* free;

    void reset();
    void endRound();
    void update(u32 dt);
    void updateFrameRate();
    void reschedule(TimedEvent* event, s32 delay);
    void addSecondsWhileRunning(s32 seconds);
    void onRoundEnd();
    void func_800CF5C0() asm("func_800CF5C0");
    void warnLastSeconds();
    void func_800CF5FC() asm("func_800CF5FC");
    void warnThirtySeconds();
    void stop();
    void func_800CF644() asm("func_800CF644");
    // The same function as game_session_clock calls it, with an argument it ignores.
    void func_800CF644(GameSession* unused) asm("func_800CF644");
    void release();
    void unqueue(TimedEvent* event);
    void fireDueEvents(u32 dt);
    void cancel(TimedEvent* event);
    TimedEvent* findEvent(s32 id);
    void queue(TimedEvent* event);
    TimedEvent* allocEvent();
    void freeEvent(TimedEvent* event);
    void endSlowTime();
    void startSlowTime(u32 ms);
    void addSeconds(s32 seconds);
    void addSubscriberTime();
    void setPaused(s32 on);
    s32 isPaused();
    ~RoundClock();
    RoundClock();
};
SIZE_ASSERT(RoundClock, 0x1C64);

#endif
