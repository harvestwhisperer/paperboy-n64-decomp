#ifndef COLLIDE_OBJECT_H
#define COLLIDE_OBJECT_H

#include "common.h"
#include "types/scripted_object.h"

// collide_object's subclass of ScriptedObject carrying a second world object (`carried`, made by
// game_object_manager's makeCollideObject): it moves and turns with this one and is handed back to the
// factory on release.
class CollideObject : public ScriptedObject {
  public:
    /* 0x14C */ WorldObject* carried;

    virtual void turnTo(Vec3f* dir, Vec3f* up);
    virtual void moveTo(Vec3f* pos, s32 arg);
    void setCollider(WorldObject* obj);
    virtual ~CollideObject();
    CollideObject();
    virtual void release();
    virtual void advance(s32 dt);
    virtual void reset();
    WorldObject* getCollider();
};
SIZE_ASSERT(CollideObject, 0x150);

#endif
