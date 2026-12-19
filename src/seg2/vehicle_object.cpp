#include "common.h"
#include "types/vehicle_object.h"

void VehicleObject::reset() {
    ScriptedObject::reset();
}

void VehicleObject::advance(s32 dt) {
    ScriptedObject::advance(dt);
}

void VehicleObject::release() {
    ScriptedObject::release();
}

VehicleObject::VehicleObject() {
}

VehicleObject::~VehicleObject() {
}
