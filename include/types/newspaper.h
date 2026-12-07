#ifndef NEWSPAPER_H
#define NEWSPAPER_H

#include "common.h"
#include "types/scripted_object.h"

// newspaper's subclass of ScriptedObject with a start point (made by game_object_manager's makeNewspaper);
// scripted_object reads how far it is from there.
class Newspaper : public ScriptedObject {
  public:
    /* 0x14C */ Vec3f start;

    f32 getThrowDistance();
    Newspaper();
    virtual ~Newspaper();
    virtual void release();
    virtual void advance(s32 dt);
    virtual void reset();
    void getThrowPos(Vec3f* out);
    void setThrowPos(Vec3f* v);
};
SIZE_ASSERT(Newspaper, 0x158);

#endif
