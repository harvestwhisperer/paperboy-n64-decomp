#ifndef DISPATCH_ENTITY_H
#define DISPATCH_ENTITY_H

#include "common.h"
#include "types/message_entity.h"

// dispatch_entity's MessageEntity with a word at 0x34 (-1 when built); the player's world entity
// (game_object) derives from it.
class DispatchEntity : public MessageEntity {
  public:
    /* 0x34 */ s32 dispatchSlot; // its slot in the message dispatcher (message_dispatcher), -1 if none

    DispatchEntity();
    virtual ~DispatchEntity();
};

#endif
