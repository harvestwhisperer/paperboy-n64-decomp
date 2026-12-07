#ifndef SRC_SEG2_MESSAGE_DISPATCHER_H
#define SRC_SEG2_MESSAGE_DISPATCHER_H

#include "common.h"
#include "types/message_dispatcher.h"

// The next free dispatcher slot.
extern s32 gMessageDispatcherNextSlot;
// The message dispatcher (set by its constructor, cleared by its destructor).
extern MessageDispatcher* gMessageDispatcher;

#endif
