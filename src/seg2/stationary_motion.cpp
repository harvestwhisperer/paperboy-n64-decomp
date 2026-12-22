#include "common.h"
#include "types/stationary_motion.h"
#include "types/scripted_object.h"
#include "ids/tokens/obb.h"

// Stops the object; one with flags bit 16 is stood upright, keeping its heading.
void StationaryMotion::begin() {
    static const Vec3f worldUp = { 0.0f, 0.0f, 1.0f };
    Vec3f vel;
    Vec3f dir;
    Vec3f side;
    Vec3f up;

    memset(&vel, 0, sizeof(vel));
    obj->setMotion(&vel, 0.0f);
    if (obj->isPaper()) {
        up = worldUp;
        obj->getOrientation(&dir, &side);
        side.x = dir.y * up.z - dir.z * up.y;
        side.y = dir.z * up.x - dir.x * up.z;
        side.z = dir.x * up.y - dir.y * up.x;
        obj->turnTo(&dir, &side);
    }
}

void StationaryMotion::update(s32 dt) {
    Vec3f vel;

    memset(&vel, 0, sizeof(vel));
    obj->setMotion(&vel, 0.0f);
}

StationaryMotion::StationaryMotion() {
    kind = OBB_MS_Stationary;
    obj = NULL;
}

StationaryMotion::~StationaryMotion() {
}
