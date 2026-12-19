#ifndef BRIGHT_OBJECT_H
#define BRIGHT_OBJECT_H

#include "common.h"
#include "types/scripted_object.h"

// Object class 10 (OBJCLASS_BRIGHT): doors, porch steps, mailboxes. Nothing of its own; makeBrightObject
// gives it full brightness.
class BrightObject : public ScriptedObject {
  public:
    BrightObject();
    virtual ~BrightObject();
    virtual void release();
    virtual void advance(s32 steps);
    virtual void reset();
};
SIZE_ASSERT(BrightObject, 0x14C);

#endif
