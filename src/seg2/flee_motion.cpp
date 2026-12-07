#include "common.h"
#include "types/flee_motion.h"

FleeMotion::~FleeMotion() {
}

FleeMotion::FleeMotion() {
    kind = 0x31;
    obj = NULL;
}
