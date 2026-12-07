#ifndef MESSAGE_ENTITY_H
#define MESSAGE_ENTITY_H

#include "common.h"
#include "types/gol_world_entity.h"
#include "types/dispatch_message.h"

// A GolWorldEntity with one more (empty) virtual and a virtual destructor (tu_98440); the base
// of DispatchEntity (tu_92F70) and, through it, of the player's world entity (tu_BFF50).
class MessageEntity : public GolWorldEntity {
  public:
    MessageEntity();
    // Receives a message from the dispatcher (tu_93D30).
    virtual void onMessage(DispatchMessage msg);
    virtual ~MessageEntity();
};

#endif
