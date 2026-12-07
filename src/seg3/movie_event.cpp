#include "common.h"
#include "types/movie_event.h"
#include "src/seg3/movie_event.h"

// The drafts' destructor is the key function and emits the vtable itself.
#ifndef NON_MATCHING
INCLUDE_RODATA("src/seg3/movie_event", _vt.10MovieEvent);
#endif

// qsort order of event pointers by end time.
int MovieEvent_CompareEnd(const void* a, const void* b) {
    u32 ea = (*(MovieEvent**)a)->end;
    u32 eb = (*(MovieEvent**)b)->end;
    if (ea > eb) {
        return 1;
    }
    if (ea < eb) {
        return -1;
    }
    return 0;
}

// qsort order of event pointers by start time.
int MovieEvent_CompareStart(const void* a, const void* b) {
    u32 sa = (*(MovieEvent**)a)->start;
    u32 sb = (*(MovieEvent**)b)->start;
    if (sa > sb) {
        return 1;
    }
    if (sa < sb) {
        return -1;
    }
    return 0;
}

void MovieEvent::stop(Movie* movie, MovieListener* listener) {
    active = FALSE;
    if (listener != NULL) {
        listener->onEventStop(movie, this, this);
    }
}

void MovieEvent::begin(Movie* movie, MovieListener* listener) {
    active = TRUE;
    if (listener != NULL) {
        listener->onEventStart(movie, this, this);
    }
}

void MovieEvent::drawTranslucent(GolRenderDevice*) {
}

void MovieEvent::draw(GolRenderDevice*) {
}

void MovieEvent::update(s32) {
}

void MovieEvent::clear() {
    name[0] = '\0';
    start = 0;
    end = 0;
    prev = NULL;
    next = NULL;
    active = FALSE;
}

#ifdef NON_MATCHING
// differs: matches; needs its atlas name (_._10MovieEvent)
MovieEvent::~MovieEvent() {
    clear();
}
#else
INCLUDE_ASM("src/seg3/movie_event", _._10MovieEvent);
#endif

#ifdef NON_MATCHING
// differs: matches; needs its atlas name (__10MovieEvent; its vtable _vt.10MovieEvent)
MovieEvent::MovieEvent() {
    clear();
}
#else
INCLUDE_ASM("src/seg3/movie_event", __10MovieEvent);
#endif

s32 MovieEvent::isActive() {
    return active;
}

u32 MovieEvent::getDuration() {
    return end - start;
}

u32 MovieEvent::getEnd() {
    return end;
}

u32 MovieEvent::getStart() {
    return start;
}

void MovieEvent::setNext(MovieEvent* e) {
    next = e;
}

MovieEvent* MovieEvent::getNext() {
    return next;
}

void MovieEvent::setPrev(MovieEvent* e) {
    prev = e;
}

MovieEvent* MovieEvent::getPrev() {
    return prev;
}
