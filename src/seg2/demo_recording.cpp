#include "common.h"
#include "src/seg2/demo_recording.h"

DemoRecording* gDemoRecording = NULL;

DemoEvent::DemoEvent() {
    code = -1;
    time = 0;
}

DemoEvent::~DemoEvent() {
}

DemoFrame::DemoFrame() {
    count = 0;
    items = NULL;
    cursor = 0;
    hold = 0;
    for (s32 i = 1; i >= 0; i--) {
        stick[i] = 0;
    }
}

DemoFrame::~DemoFrame() {
}

void DemoFrame::func_800CB6E4() {
}

void DemoFrame::release() {
    gDemoRecording->freeEvents(items, count);
    cursor = 0;
    items = NULL;
    count = 0;
}

void DemoFrame::rewind() {
    cursor = 0;
}

DemoEvent* DemoFrame::nextEvent() {
    if (count - 2 < cursor) {
        return NULL;
    }
    cursor++;
    return &items[cursor];
}

void DemoFrame::addEvent(s32 a, s32 b) {
    DemoEvent* item;
    if (items == NULL) {
        item = gDemoRecording->allocEvents(1);
        items = item;
        count = 1;
    } else {
        item = gDemoRecording->allocEvents(1);
        count++;
    }
    item->code = a;
    item->time = b;
    cursor = count - 1;
}

DemoRecording::DemoRecording() {
    seed = 1;
    lastFrame = 0;
    count = 0;
    entries = NULL;
    cur = 0;
    held = 0;
    unk14 = 0;
    done = 0;
    poolSize = 0;
    pool = NULL;
    poolUsed = 0;
    level = 0;
    gDemoRecording = this;
}

DemoRecording::~DemoRecording() {
    gDemoRecording = NULL;
}

void DemoRecording::clearFinished() {
    done = 0;
}

void DemoRecording::allocate(s32 count, s32 poolSize) {
    entries = new DemoFrame[count];
    this->count = count;
    cur = 0;
    pool = new DemoEvent[poolSize];
    this->poolSize = poolSize;
    poolUsed = 0;
}

DemoEvent* DemoRecording::allocEvents(s32 n) {
    poolUsed += n;
    return &pool[poolUsed - n];
}

void DemoRecording::freeEvents(DemoEvent* items, s32 count) {
}

void DemoRecording::rewind() {
    for (s32 i = 0; i < count; i++) {
        entries[i].rewind();
    }
    cur = 0;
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
        if (eb->stick[i] != ea->stick[i]) {
            return 1;
        }
    }
    return 0;
}

s32 DemoRecording::isFinished() {
    return done;
}

void DemoRecording::finish() {
    done = 1;
}

DemoFrame* DemoRecording::getFrame() {
    if (cur < count) {
        return &entries[cur];
    }
    return NULL;
}

DemoFrame* DemoRecording::advance() {
    if (held >= entries[cur].hold) {
        if (count - 3 < cur) {
            done = 1;
        }
        held = 0;
        cur++;
        return &entries[cur];
    }
    held++;
    return &entries[cur];
}

void DemoRecording::setHeader(s32 a, s32 b) {
    level = a;
    seed = b;
}

void DemoRecording::recordFrame() {
}

void DemoRecording::setStick(f32* v) {
    for (s32 i = 0; i < 2; i++) {
        entries[cur].stick[i] = v[i];
    }
}

void DemoRecording::addEvent(s32 a, s32 b) {
    entries[cur].addEvent(a, b);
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
    lastFrame = 0;
}
