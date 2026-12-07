#include "common.h"
#include "types/visual.h"

s32 Visual::draw() {
    return 0;
}

s32 Visual::update(s32 steps) {
    return 0;
}

void Visual::release() {
}

void Visual::init() {
}

Visual::~Visual() {
}

Visual::Visual() {
    obj = NULL;
}

TrackObj* Visual::getTrackObj() {
    return obj;
}

