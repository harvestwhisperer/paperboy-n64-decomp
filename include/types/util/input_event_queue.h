#ifndef INPUT_EVENT_QUEUE_H
#define INPUT_EVENT_QUEUE_H

#include "common.h"
#include "types/input/input_device.h"

// One queued input event: the arguments of the InputDevice::Callback slot that queued it.
struct InputEvent {
    /* 0x00 */ InputDevice* dev;
    /* 0x04 */ s32 code;    // the device's code; the button is its low half (read as a u16)
    /* 0x08 */ s32 time;    // the device's timestamp
    /* 0x0C */ u8 pressed;  // set by onPressed and onRepeat
    /* 0x0D */ u8 repeat;   // set by onRepeat

    u32 getCodeType(); // the code's top four bits, the kind of control (Input_GetCodeType)
};
SIZE_ASSERT(InputEvent, 0x10);

// A fixed-size ring buffer of input events (FIFO, with a LIFO pop), allocated from
// the heap gInputEventQueueHeapId. As a device's callback it queues every event it receives.
class InputEventQueue : public InputDevice::Callback {
  public:
    /* 0x04 */ u8 allocated;
    /* 0x08 */ InputEvent* entries;
    /* 0x0C */ s32 head;
    /* 0x10 */ s32 tail;
    /* 0x14 */ s32 capacity;
    /* 0x18 */ s32 count;

    InputEvent* onPressed(InputDevice* dev, s32 code, s32 time);
    InputEvent* onReleased(InputDevice* dev, s32 code, s32 time);
    InputEvent* onRepeat(InputDevice* dev, s32 code, s32 time);
    virtual ~InputEventQueue();
    virtual s32 allocate(s32 capacity);
    virtual s32 release();

    InputEventQueue();
    void clear();
    InputEvent* push(InputDevice* dev, s32 code, s32 time);
    InputEvent* popNewest();
    InputEvent* pop();
    void init();
    s32 prevIndex(s32 index);
    static void setHeapId(s32 heapId);
    s32 isFull();
    s32 isEmpty();
    u8 isAllocated();
    s32 nextIndex(s32 index);
};
SIZE_ASSERT(InputEventQueue, 0x1C);

#endif
