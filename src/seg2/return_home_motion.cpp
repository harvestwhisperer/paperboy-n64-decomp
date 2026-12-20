#include "common.h"
#include "types/return_home_motion.h"
#include "types/scripted_object.h"
#include "ids/tokens/obb.h"

// Back home, at rest.
void ReturnHomeMotion::begin() {
    obj->setMotion(&obj->GameObject::dir, 0.0f);
    obj->moveTo(&obj->offset, 0);
    obj->turnTo(&obj->GameObject::dir, &obj->up);
}

void ReturnHomeMotion::update(s32 dt) {
}

ReturnHomeMotion::ReturnHomeMotion() {
    kind = OBB_MS_ReturnHome;
    obj = NULL;
}

ReturnHomeMotion::~ReturnHomeMotion() {
}
