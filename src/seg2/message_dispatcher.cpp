#include "common.h"
#include "src/seg2/message_dispatcher.h"

s32 gMessageDispatcherNextSlot = 0;
MessageDispatcher* gMessageDispatcher = NULL;

// Hands msg to msg.a, then to the listeners of msg.a's slot and of its type that wait for key
// msg.c.
static inline void MessageDispatcher_send(MessageDispatcher* self, DispatchMessage& msg) {
    msg.a->onMessage(msg);
    s32 slot = msg.a->dispatchSlot;
    s32 type;
    if (slot == -1) {
        type = -1;
    } else {
        type = self->slots[slot].type;
    }
    if (slot != -1) {
        for (MessageListener* n = self->slots[slot].listeners; n != NULL; n = n->next) {
            if (n->key == msg.c) {
                n->obj->onMessage(msg);
            }
        }
    }
    if (type != -1) {
        for (MessageListener* n = self->typeListeners[type]; n != NULL; n = n->next) {
            if (n->key == msg.c) {
                n->obj->onMessage(msg);
            }
        }
    }
}

// Sends msg to its first object's side (SEND_TO_FIRST), then, from the other's point of view
// (a and b swapped), to the second's (SEND_TO_SECOND).
void MessageDispatcher::send(DispatchMessage msg, s32 flags) {
    if (msg.a != NULL && (flags & SEND_TO_FIRST)) {
        MessageDispatcher_send(this, msg);
    }
    DispatchEntity* tmp = msg.b;
    msg.b = msg.a;
    msg.a = tmp;
    if (msg.a != NULL && (flags & SEND_TO_SECOND)) {
        MessageDispatcher_send(this, msg);
    }
}

MessageDispatcher::MessageDispatcher() {
    gMessageDispatcher = this;
}

MessageDispatcher::~MessageDispatcher() {
    gMessageDispatcher = NULL;
}

void MessageDispatcher::allocate(s32 typeCount, s32 slotCount) {
    this->typeCount = typeCount;
    this->slotCount = slotCount;
    typeListeners = new MessageListener*[this->typeCount];
    slots = new MessageSender[this->slotCount];
    s32 i;
    for (i = 0; i < typeCount; i++) {
        typeListeners[i] = NULL;
    }
    for (i = 0; i < slotCount; i++) {
        slots[i].listeners = NULL;
    }
}

void MessageDispatcher::release() {
    s32 i;
    MessageListener* n;
    MessageListener* dead;
    for (i = 0; i < typeCount; i++) {
        n = typeListeners[i];
        while (n != NULL) {
            dead = n;
            n = n->next;
            delete dead;
        }
    }
    delete[] typeListeners;
    for (i = 0; i < slotCount; i++) {
        n = slots[i].listeners;
        while (n != NULL) {
            dead = n;
            n = n->next;
            delete dead;
        }
    }
    delete[] slots;
}

void MessageDispatcher::registerObject(DispatchEntity* obj, s32 type) {
    s32 i = gMessageDispatcherNextSlot;
    slots[i].obj = obj;
    gMessageDispatcherNextSlot = i + 1;
    slots[i].type = type;
    obj->dispatchSlot = i;
}

void MessageDispatcher::subscribeSlot(DispatchEntity* obj, s32 slot, s32 key) {
    MessageListener* n = new MessageListener;
    n->obj = obj;
    n->key = key;
    n->next = slots[slot].listeners;
    slots[slot].listeners = n;
}

void MessageDispatcher::subscribeType(DispatchEntity* obj, s32 type, s32 key) {
    MessageListener* n = new MessageListener;
    n->obj = obj;
    n->key = key;
    n->next = typeListeners[type];
    typeListeners[type] = n;
}
