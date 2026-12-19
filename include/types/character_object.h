#ifndef CHARACTER_OBJECT_H
#define CHARACTER_OBJECT_H

#include "common.h"
#include "types/scripted_object.h"

// Object class 15 (OBJCLASS_CHARACTER): the people and the animals. Only forwards three virtuals to
// ScriptedObject.
class CharacterObject : public ScriptedObject {
  public:
    CharacterObject();
    virtual ~CharacterObject();
    virtual void release();
    virtual void advance(s32 dt);
    virtual void reset();
};

#endif
