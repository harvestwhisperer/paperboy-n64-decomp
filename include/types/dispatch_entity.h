#ifndef DISPATCH_ENTITY_H
#define DISPATCH_ENTITY_H

#include "common.h"
#include "types/message_entity.h"

// tu_92F70's MessageEntity with a word at 0x34 (-1 when built); the player's world entity
// (tu_BFF50) derives from it.
class DispatchEntity : public MessageEntity {
  public:
    /* 0x34 */ s32 unk34; // its slot in the message dispatcher (tu_93D30), -1 if none

    DispatchEntity();
    virtual ~DispatchEntity();
};

#endif
