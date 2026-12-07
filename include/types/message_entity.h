#ifndef MESSAGE_ENTITY_H
#define MESSAGE_ENTITY_H

#include "common.h"
#include "types/gol_world_entity.h"
#include "types/dispatch_message.h"

// A GolWorldEntity with one more (empty) virtual and a virtual destructor (message_entity); the base
// of DispatchEntity (dispatch_entity) and, through it, of the player's world entity (game_object).
class MessageEntity : public GolWorldEntity {
  public:
    MessageEntity();
    // Receives a message from the dispatcher (message_dispatcher).
    virtual void onMessage(DispatchMessage msg);
    virtual ~MessageEntity();
};

#endif
