#include "common.h"
#pragma implementation "collision_grid_link.h"
#include "types/collision_grid_link.h"

CollisionGridLink::CollisionGridLink() {
    cur = -1;
    next = -1;
    flags = 0;
    last = 0;
    lastTime = 0;
}

CollisionGridLink::~CollisionGridLink() {
}

void CollisionGridLink::reset() {
    nodes[0].clear();
    nodes[1].clear();
    cur = -1;
    next = -1;
    flags = 0;
    last = 0;
    lastTime = 0;
}

// Sets the current value: GRIDLINK_ODD or GRIDLINK_EVEN; GRIDLINK_TWO_BANDS while it differs from the
// requested one.
void CollisionGridLink::setLowBand(s32 value) {
    cur = value;
    if (value & 1) {
        flags = (flags & ~GRIDLINK_EVEN) | GRIDLINK_ODD;
    } else {
        flags = (flags & ~GRIDLINK_ODD) | GRIDLINK_EVEN;
    }
    if (cur != next) {
        flags |= GRIDLINK_TWO_BANDS;
    } else {
        flags &= ~GRIDLINK_TWO_BANDS;
    }
}

s32 CollisionGridLink::getLowBand() {
    return cur;
}

// Requests `value`; GRIDLINK_TWO_BANDS while it differs from the current one.
void CollisionGridLink::setHighBand(s32 value) {
    next = value;
    if (cur != value) {
        flags |= GRIDLINK_TWO_BANDS;
    } else {
        flags &= ~GRIDLINK_TWO_BANDS;
    }
}

s32 CollisionGridLink::getHighBand() {
    return next;
}
