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

// Sets the current value: flags 0x10 if it is odd, else 0x8; 0x20 while it differs from the
// requested one.
void CollisionGridLink::setLowBand(s32 value) {
    cur = value;
    if (value & 1) {
        flags = (flags & ~0x8) | 0x10;
    } else {
        flags = (flags & ~0x10) | 0x8;
    }
    if (cur != next) {
        flags |= 0x20;
    } else {
        flags &= ~0x20;
    }
}

s32 CollisionGridLink::getLowBand() {
    return cur;
}

// Requests `value`; flags 0x20 while it differs from the current one.
void CollisionGridLink::setHighBand(s32 value) {
    next = value;
    if (cur != value) {
        flags |= 0x20;
    } else {
        flags &= ~0x20;
    }
}

s32 CollisionGridLink::getHighBand() {
    return next;
}
