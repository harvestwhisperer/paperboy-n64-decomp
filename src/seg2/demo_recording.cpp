#include "common.h"
#pragma implementation "demo_recording.h"
#include "src/seg2/demo_recording.h"

DemoRecording* gDemoRecording = NULL;

// The elements' members, inlined below and emitted at the end of the TU in reverse order.

inline DemoEvent::DemoEvent() {
    unk0 = -1;
    unk4 = 0;
}

inline DemoEvent::~DemoEvent() {
}

inline DemoFrame::DemoFrame() {
    count = 0;
    items = NULL;
    cursor = 0;
    unkC = 0;
    for (s32 i = 1; i >= 0; i--) {
        unk10[i] = 0;
    }
}

inline DemoFrame::~DemoFrame() {
}

inline void DemoFrame::func_800CB6E4() {
}

inline void DemoFrame::release() {
    gDemoRecording->freeEvents(items, count);
    cursor = 0;
    items = NULL;
    count = 0;
}

inline void DemoFrame::rewind() {
    cursor = 0;
}

inline DemoEvent* DemoFrame::nextEvent() {
    if (count - 2 < cursor) {
        return NULL;
    }
    cursor++;
    return &items[cursor];
}

inline void DemoFrame::addEvent(s32 a, s32 b) {
    DemoEvent* item;
    if (items == NULL) {
        item = gDemoRecording->allocEvents(1);
        items = item;
        count = 1;
    } else {
        item = gDemoRecording->allocEvents(1);
        count++;
    }
    item->unk0 = a;
    item->unk4 = b;
    cursor = count - 1;
}

void DemoRecording::release() {
    for (s32 i = 0; i < count; i++) {
        entries[i].release();
    }
    delete[] entries;
    delete[] pool;
    cur = 0;
    entries = NULL;
    count = 0;
    unk0 = 0;
}

void DemoRecording::addEvent(s32 a, s32 b) {
    entries[cur].addEvent(a, b);
}

void DemoRecording::setStick(f32* v) {
    for (s32 i = 0; i < 2; i++) {
        entries[cur].unk10[i] = v[i];
    }
}

void DemoRecording::recordFrame() {
}

void DemoRecording::setHeader(s32 a, s32 b) {
    unk28 = a;
    unk2C = b;
}

DemoFrame* DemoRecording::advance() {
    if (sub >= entries[cur].unkC) {
        if (count - 3 < cur) {
            done = 1;
        }
        sub = 0;
        cur++;
        return &entries[cur];
    }
    sub++;
    return &entries[cur];
}

DemoFrame* DemoRecording::getFrame() {
    if (cur < count) {
        return &entries[cur];
    }
    return NULL;
}

void DemoRecording::finish() {
    done = 1;
}

s32 DemoRecording::isFinished() {
    return done;
}

s32 DemoRecording::framesDiffer(s32 a, s32 b) {
    if (a < 0) {
        return 1;
    }
    DemoFrame* eb = (DemoFrame*)(b * sizeof(DemoFrame) + (u32)entries);
    if (eb->count > 0) {
        return 1;
    }
    DemoFrame* ea = (DemoFrame*)(a * sizeof(DemoFrame) + (u32)entries);
    if (ea->count > 0) {
        return 1;
    }
    for (s32 i = 0; i < 2; i++) {
        if (eb->unk10[i] != ea->unk10[i]) {
            return 1;
        }
    }
    return 0;
}

void DemoRecording::rewind() {
    for (s32 i = 0; i < count; i++) {
        entries[i].rewind();
    }
    cur = 0;
}

void DemoRecording::freeEvents(DemoEvent* items, s32 count) {
}

DemoEvent* DemoRecording::allocEvents(s32 n) {
    poolUsed += n;
    return &pool[poolUsed - n];
}

void DemoRecording::allocate(s32 count, s32 poolSize) {
    entries = new DemoFrame[count];
    this->count = count;
    cur = 0;
    pool = new DemoEvent[poolSize];
    this->poolSize = poolSize;
    poolUsed = 0;
}

void DemoRecording::clearFinished() {
    done = 0;
}

DemoRecording::~DemoRecording() {
    gDemoRecording = NULL;
}

DemoRecording::DemoRecording() {
    unk2C = 1;
    unk0 = 0;
    count = 0;
    entries = NULL;
    cur = 0;
    sub = 0;
    unk14 = 0;
    done = 0;
    poolSize = 0;
    pool = NULL;
    poolUsed = 0;
    unk28 = 0;
    gDemoRecording = this;
}

