#include "common.h"
#include "types/flee_motion.h"
#include "ids/tokens/obb.h"

FleeMotion::FleeMotion() {
    kind = OBB_MS_Flee;
    obj = NULL;
}

FleeMotion::~FleeMotion() {
}
