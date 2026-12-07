#ifndef COLLECTABLE_H
#define COLLECTABLE_H

#include "common.h"
#include "types/scripted_object.h"

// collectable's subclass of ScriptedObject (made by game_object_manager's makeCollectable): each update it tells
// the objects of its list it touches (message 0x3B); vfunc59 hands the player what it carries.
class Collectable : public ScriptedObject {
  public:
    virtual void custom(u8 event);
    virtual ~Collectable();
    Collectable();
    virtual void release();
    virtual void advance(s32 dt);
    virtual void reset();
};

#endif
