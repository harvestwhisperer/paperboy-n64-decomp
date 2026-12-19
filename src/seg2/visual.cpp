#include "common.h"
#include "types/visual.h"

TrackObj* Visual::getTrackObj() {
    return obj;
}

Visual::Visual() {
    obj = NULL;
}

Visual::~Visual() {
}

void Visual::init() {
}

void Visual::release() {
}

s32 Visual::update(s32 steps) {
    return 0;
}

s32 Visual::draw() {
    return 0;
}
