#pragma implementation "unk_800CFBA0.h"
#include "common.h"
#include "types/game.h"
#include "types/unk_800B4860.h"
#include "types/unk_800B9300.h"
#include "types/unk_800CFBA0.h"
#include "types/unk_800D5E54.h"
#include "types/unk_800F7678.h"
#include "src/seg2/tu_94AA0.h"
#include "src/seg2/tu_967F0.h"
#include "src/seg2/tu_97030.h"
#include "src/seg2/tu_984C0.h"
#include "src/seg2/tu_98F50.h"
#include "src/seg2/tu_9D0B0.h"
#include "src/seg2/tu_B38C0.h"
#include "types/unk_800B8730.h"
#include "src/seg2/tu_BA380.h"
#include "src/seg2/tu_C2F00.h"
#include "src/seg2/tu_CA860.h"

// The event's members, emitted at the end of the TU in reverse order.
inline Unk_800CFC7C::Unk_800CFC7C() {
    id = 0;
    time = 0;
    repeat = 0;
    period = 0;
    kind = 0x27;
    next = NULL;
    arg = 0;
}

inline Unk_800CFC7C::~Unk_800CFC7C() {
}

inline void Unk_800CFC7C::func_800CFC24(Unk_800CFC7C* src) {
    id = src->id;
    time = src->time;
    repeat = src->repeat;
    period = src->period;
    kind = src->kind;
    arg = src->arg;
}


// Fills the clock in for the current level: its time limit, the events all free.
void Unk_800CFBA0::func_800CEC50() {
    Unk_800CDEF0* level = D_80127330->levels[D_8006AB10->unkE4];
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
    if (level->unk24 == 7) {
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
        func_800CF9CC(&events[i]);
    }
}

// Ends the round: keeps the level's best grade, and has the player react to it.
#ifdef NON_MATCHING
void Unk_800CFBA0::func_800CED50()  {  // differs: the subtraction is scheduled before the func_800F6ED0 call
    GameSubContext* sub = D_8006AB10;
    Unk_800CAFA0* entry;
    Unk_80128FD8* player;
    Unk_800F7678* o;
    s32 grade;
    s32 n;
    s32 total;

    func_800CF5B8();
    grade = D_80127330->func_800CD8A8();
    entry = &sub->unk98[sub->unkE4];
    if ((s32)entry->unk140 < grade) {
        entry->unk140 = grade;
    }
    player = D_80128FD8;
    player->vfunc44(0xE0);
    switch (grade) {
        case 0:
            if (D_80127330->func_800CCD18() == 0) {
                o = D_80128720;
                n = o->func_800F77A0();
                if (n > 0) {
                    o->func_800F6A30();
                    total = o->subscribers;
                    if (n != total) {
                        o->func_800F6A30();
                        if (total - o->delivered <= (u8)o->func_800F6ED0(0)) {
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
            D_80128FD8->func_80105F10(0x64);
            break;
    }
    func_800CF644();
}
#else
INCLUDE_ASM("src/seg2/tu_97030", func_800CED50);
#endif

// Advances the clock by `ms` (a sixth of it while slowed), counts the time left down (warning
// sounds at 30 s and the last 6 s), ends the round when the time is up, fires the due events.
void Unk_800CFBA0::func_800CEEFC(u32 ms) {
    s32 before;

    if (slow) {
        if (!(ms < slowLeft)) {
            func_800CF9E8();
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
    GameSubContext* sub = D_8006AB10;
    if (left > 0) {
        shown = left;
    } else if (left == 0 && shown == 1) {
        shown = 0;
    }
    if (sub->unkC8 != 0) {
        s32 r = FALSE;
        if (((Unk_800CDEF0*)D_8006AB10->unk5DC)->unk24 == 7) {
            r = D_80127330->func_800CCD18() != 0;
        }
        unk18 = r ? 9 : 4;
        if (left < -unk18) {
            unk38 = 0;
            running = 0;
        } else if (unk30) {
            if (left < 0x1F && before >= 0x1F) {
                func_800CF604();
            }
            if ((u32)(left - 1) < 6 && left < before) {
                func_800CF5C8();
            }
            if (running) {
                s32 end = FALSE;
                if (left <= 0 || D_80127330->func_800CCD18() != 0 ||
                    (D_8006AB10->unk168 != 0 && clock > 30000)) {
                    end = TRUE;
                }
                if (end) {
                    func_800CED50();
                }
            }
        }
    } else if (running) {
        if (D_80127330->func_800CCD18() != 0) {
            func_800CED50();
            left = 0;
        }
    } else if (left < -unk18) {
        unk38 = 0;
        running = 0;
    }
    func_800CF778(ms);
}

// Measures the frame rate over the last 15 frames.
#ifdef NON_MATCHING
void Unk_800CFBA0::func_800CF190()  {  // differs: the table address is loaded earlier
    u32 now;
    s32 sum;
    u32 i;
    u32* p;

    frames++;
    now = osGetTime() * 64 / 3000;
    D_801274EC[D_801274D8 % 15] = now - D_801274DC;
    D_801274D8 = (D_801274D8 + 1) % 15;
    sum = 0;
    p = D_801274EC;
    for (i = 0; i < 15; i++) {
        sum += *p++;
    }
    fps = 15000000.0f / sum;
    rate = fps / 30.0f;
    D_801274DC = now;
    if (rate < 0.5f) {
        rate = 0.5f;
    } else if (rate > 1.5f) {
        rate = 1.5f;
    }
}
#else
INCLUDE_ASM("src/seg2/tu_97030", func_800CF190);
#endif

// The queued event `id`, or NULL.
static inline Unk_800CFC7C* findEvent(Unk_800CFBA0* clock, s32 id) {
    Unk_800CFC7C* e;

    for (e = clock->active; e != NULL; e = e->next) {
        if (e->id == id) {
            return e;
        }
    }
    return NULL;
}

// Takes an unused event, or NULL.
static inline Unk_800CFC7C* allocEvent(Unk_800CFBA0* clock) {
    Unk_800CFC7C* e = clock->free;
    if (e != NULL) {
        clock->free = e->next;
    }
    return e;
}

// Queues a copy of `ev` (its time relative to now) under a new id, given back in ev->id.
static inline void queueEvent(Unk_800CFBA0* clock, Unk_800CFC7C* ev) {
    Unk_800CFC7C* n;
    Unk_800CFC7C* prev;
    Unk_800CFC7C* cur;

    clock->func_800CF850(ev);
    n = allocEvent(clock);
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
void Unk_800CFBA0::func_800CF2D0(Unk_800CFC7C* ev, s32 delay) {
    Unk_800CFC7C* e = findEvent(this, ev->id);

    if (e != NULL) {
        Unk_800CFC7C tmp;
        tmp.func_800CFC24(e);
        tmp.time = ev->time - (clock - tmp.time) + delay;
        func_800CF710(e);
        queueEvent(this, &tmp);
        ev->id = tmp.id;
    }
}

u32 func_800CF464(void) {
    return osGetTime();
}

void func_800CF484(void) {
    D_801274E8 = 0xFFFFFFFF;
}

// The mean of the timed spans.
u32 func_800CF494(void) {
    return D_801274E0 / D_801274E8;
}

// Ends a timed span.
#ifdef NON_MATCHING
void func_800CF4C0(void)  {  // differs: two adds in the other order
    D_801274E4 += func_800CF464();
    D_801274E8 += 1;
    D_801274E0 += D_801274E4;
}
#else
INCLUDE_ASM("src/seg2/tu_97030", func_800CF4C0);
#endif

// Starts a timed span.
void func_800CF510(void) {
    D_801274E4 = -func_800CF464();
}

void func_800CF53C(void) {
    D_801274E8 = 0;
    D_801274E0 = 0;
    D_801274E4 = 0;
}

// Adds `seconds` to the time limit while the round runs.
void Unk_800CFBA0::func_800CF558(s32 seconds) {
    s32 ok = FALSE;

    if (left > 0 && D_8006AB10->unk18 == 0) {
        ok = running != 0;
    }
    if (ok) {
        limit += seconds;
        left = limit - clock / 1000;
    }
}

void Unk_800CFBA0::func_800CF5B8() {
}

void Unk_800CFBA0::func_800CF5C0() {
}

void Unk_800CFBA0::func_800CF5C8() {
    D_80128FD8->vfunc44(0xA1);
}

void Unk_800CFBA0::func_800CF5FC() {
}

void Unk_800CFBA0::func_800CF604() {
    D_80128FD8->vfunc44(0xD8);
}

void Unk_800CFBA0::func_800CF638() {
    running = 0;
    unk38 = 0;
}

// Stops the clock: the limit becomes the time taken.
void Unk_800CFBA0::func_800CF644(Unk_800B1938* unused) {
    if (running) {
        running = 0;
        slow = 0;
        slowLeft = 0;
        unk38 = 1;
        limit = elapsed / 1000;
        func_800EB708(D_801286E0);
        D_80128FD8->vfunc42();
        ((Unk_800B8730*)D_801286E0)->func_800F362C(0x36);
        D_8012765C->func_800D0B70(6);
        D_8012765C->func_800D0338(5.0f);
    }
    D_80127700->func_800D5ABC();
}

void Unk_800CFBA0::func_800CF708() {
}

// Takes `e` off the queue into the unused events.
void Unk_800CFBA0::func_800CF710(Unk_800CFC7C* e) {
    Unk_800CFC7C* prev;
    Unk_800CFC7C* cur;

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
void Unk_800CFBA0::func_800CF778(u32 ms)  {  // differs: registers differ in the requeue loop
    Unk_800CFC7C* e;
    Unk_800CFC7C* prev;
    Unk_800CFC7C* cur;

    while (1) {
        Unk_800CFC7C* head = active;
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
        ((Unk_800B9300*)e->arg)->func_800FB8D0(e->kind);
    }
}
#else
INCLUDE_ASM("src/seg2/tu_97030", func_800CF778);
#endif

// Cancels the queued event ev->id.
void Unk_800CFBA0::func_800CF850(Unk_800CFC7C* ev) {
    Unk_800CFC7C* e = findEvent(this, ev->id);

    if (e != NULL) {
        func_800CF710(e);
    }
}

Unk_800CFC7C* Unk_800CFBA0::func_800CF8A8(s32 id) {
    return findEvent(this, id);
}

void Unk_800CFBA0::func_800CF8DC(Unk_800CFC7C* ev) {
    queueEvent(this, ev);
}

Unk_800CFC7C* Unk_800CFBA0::func_800CF9B0() {
    return allocEvent(this);
}

void Unk_800CFBA0::func_800CF9CC(Unk_800CFC7C* e) {
    if (e != NULL) {
        e->next = free;
        free = e;
    }
}

// Ends the slow time.
void Unk_800CFBA0::func_800CF9E8() {
    slow = 0;
    slowLeft = 0;
    func_800EB708(D_801286E0);
}

// Slows the time for `ms` more.
void Unk_800CFBA0::func_800CFA14(u32 ms) {
    slow = 1;
    slowLeft += ms;
    func_800EB710(D_801286E0, ms);
}

// Adds `seconds` to the time limit.
void Unk_800CFBA0::func_800CFA4C(s32 seconds) {
    s32 l = left + seconds;
    limit += seconds;
    left = l;
    shown = l;
}

// Unless GameSubContext::unk10 is set, adds D_80127490 seconds per D_80128720 subscriber.
void Unk_800CFBA0::func_800CFA6C() {
    if (D_8006AB10->unk10 == 0) {
        Unk_800F7678* o = D_80128720;
        o->func_800F6A30();
        limit += D_80127490 * o->subscribers;
    }
    left = limit;
    shown = limit;
}

#ifdef NON_MATCHING
void Unk_800CFBA0::func_800CFAE4(s32 on)  {  // differs: D_8006AB10 is loaded before D_80127700
    GameSubContext* sub = D_8006AB10;
    Unk_800D5E54* t = D_80127700;

    sub->unk5CC = on;
    if (on) {
        t->func_800D5BD4(0);
        t->func_800D5ABC();
    } else {
        t->func_800D5B20(0);
    }
}
#else
INCLUDE_ASM("src/seg2/tu_97030", func_800CFAE4);
#endif

s32 Unk_800CFBA0::func_800CFB3C() {
    return D_8006AB10->unk5CC;
}

Unk_800CFBA0::~Unk_800CFBA0() {
    D_801274D0 = NULL;
}
asm(".globl func_800CFB50\n.set func_800CFB50, _._12Unk_800CFBA0\n");

Unk_800CFBA0::Unk_800CFBA0()
    : unk4(0x96), slow(0), slowLeft(0), dt(0), dtSeconds(0), clock(0), unk40(0), frames(0), fps(0),
      rate(1.0f) {
    D_801274D0 = this;
}

asm(".globl func_800CFC24\n.set func_800CFC24, func_800CFC24__12Unk_800CFC7CP12Unk_800CFC7C\n"
    ".globl func_800CFC58\n.set func_800CFC58, _._12Unk_800CFC7C\n"
    ".globl func_800CFC7C\n.set func_800CFC7C, __12Unk_800CFC7C\n");
