#ifndef MESSAGE_DISPATCHER_H
#define MESSAGE_DISPATCHER_H

#include "common.h"
#include "types/dispatch_entity.h"
#include "types/dispatch_message.h"

// A listener: an object that receives the messages with key `key`.
struct MessageListener {
    /* 0x0 */ DispatchEntity* obj;
    /* 0x4 */ s32 key;
    /* 0x8 */ MessageListener* next;
};
SIZE_ASSERT(MessageListener, 0xC);

// A registered sender: its object, its type and the listeners of that one object.
struct MessageSender {
    /* 0x0 */ DispatchEntity* obj;
    /* 0x4 */ s32 type;
    /* 0x8 */ MessageListener* listeners;
};
SIZE_ASSERT(MessageSender, 0xC);

// MessageDispatcher::send's receivers.
#define SEND_TO_FIRST 0x1       // msg.a
#define SEND_TO_SECOND 0x2      // msg.b, with the message's objects swapped

// message_dispatcher: the message dispatcher (its one instance is gMessageDispatcher). Objects register in a slot
// (their DispatchEntity::slot) with a type; listeners subscribe to one object's slot or to every object of a
// type, for one message key.
class MessageDispatcher {
  public:
    /* 0x0 */ s32 typeCount;
    /* 0x4 */ MessageListener** typeListeners;
    /* 0x8 */ s32 slotCount;
    /* 0xC */ MessageSender* slots;

    void send(DispatchMessage msg, s32 flags);
    void subscribeType(DispatchEntity* obj, s32 type, s32 key);
    void subscribeSlot(DispatchEntity* obj, s32 slot, s32 key);
    void registerObject(DispatchEntity* obj, s32 type);
    void release();
    void allocate(s32 typeCount, s32 slotCount);
    ~MessageDispatcher();
    MessageDispatcher();
};
SIZE_ASSERT(MessageDispatcher, 0x10);

#endif
