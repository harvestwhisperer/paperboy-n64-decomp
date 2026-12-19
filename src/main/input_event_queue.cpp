#include "common.h"
#include "types/util/input_event_queue.h"
#include "src/main/input_event_queue.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

s32 gInputEventQueueHeapId = -1;

s32 InputEventQueue::nextIndex(s32 index) {
    return (index + 1) % this->capacity;
}

u8 InputEventQueue::isAllocated() {
    return this->allocated;
}

s32 InputEventQueue::isEmpty() {
    return this->count == 0;
}

s32 InputEventQueue::isFull() {
    return this->count == this->capacity;
}

void InputEventQueue::setHeapId(s32 heapId) {
    gInputEventQueueHeapId = heapId;
}

s32 InputEventQueue::prevIndex(s32 index) {
    s32 i = index - 1;

    if (i < 0) {
        i = this->capacity;
    }
    return i;
}

InputEventQueue::InputEventQueue() {
    this->init();
}

InputEventQueue::~InputEventQueue() {
    this->release();
}

void InputEventQueue::init() {
    this->clear();
    this->allocated = 0;
    this->entries = NULL;
    this->capacity = 0;
}

s32 InputEventQueue::allocate(s32 capacity) {
    this->release();
    if (gInputEventQueueHeapId == -1) {
        return 0;
    }
    u32 size = capacity * sizeof(InputEvent);
    Heap_PushId(gInputEventQueueHeapId);
    this->entries = (InputEvent*)new u8[size];
    Heap_PopId();
    if (this->entries == NULL) {
        __assert("", 0, 0, 0);
    }
    memset(this->entries, 0, size);
    this->capacity = capacity;
    this->allocated = 1;
    return 1;
}

s32 InputEventQueue::release() {
    if (!this->allocated) {
        return 1;
    }
    if (this->entries != NULL) {
        delete[] this->entries;
    }
    this->clear();
    this->allocated = 0;
    this->entries = NULL;
    this->capacity = 0;
    return 1;
}

// Takes the oldest entry.
InputEvent* InputEventQueue::pop() {
    s32 i = this->head;
    InputEvent* e = &this->entries[i];

    if (this->count == 0) {
        return NULL;
    }
    this->head = nextIndex(i);
    this->count--;
    return e;
}

// Takes back the newest entry.
InputEvent* InputEventQueue::popNewest() {
    s32 i = this->tail;

    i--;
    if (i < 0) {
        i = this->capacity;
    }
    this->tail = i;
    InputEvent* e = &this->entries[i];
    if (this->count == 0) {
        return NULL;
    }
    this->count--;
    return e;
}

InputEvent* InputEventQueue::push(InputDevice* dev, s32 code, s32 time) {
    InputEvent* e = &this->entries[this->tail];

    if (this->isFull()) {
        return NULL;
    }
    e->dev = dev;
    e->code = code;
    e->time = time;
    e->repeat = 0;
    e->pressed = 0;
    this->count++;
    this->tail = nextIndex(this->tail);
    return e;
}

InputEvent* InputEventQueue::onPressed(InputDevice* dev, s32 code, s32 time) {
    InputEvent* e = push(dev, code, time);

    if (e != NULL) {
        e->pressed = 1;
    }
    return e;
}

InputEvent* InputEventQueue::onReleased(InputDevice* dev, s32 code, s32 time) {
    return push(dev, code, time);
}

InputEvent* InputEventQueue::onRepeat(InputDevice* dev, s32 code, s32 time) {
    InputEvent* e = push(dev, code, time);

    if (e != NULL) {
        e->pressed = 1;
        e->repeat = 1;
    }
    return e;
}

void InputEventQueue::clear() {
    this->tail = 0;
    this->head = 0;
    this->count = 0;
}
