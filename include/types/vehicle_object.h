#ifndef VEHICLE_OBJECT_H
#define VEHICLE_OBJECT_H

#include "common.h"
#include "types/scripted_object.h"

// Object class 13 (OBJCLASS_VEHICLE): the cars, trucks and jeeps, and other movers such as rolling tires.
// Only forwards three virtuals to ScriptedObject.
class VehicleObject : public ScriptedObject {
  public:
    VehicleObject();
    virtual ~VehicleObject();
    virtual void release();
    virtual void advance(s32 dt);
    virtual void reset();
};

#endif
