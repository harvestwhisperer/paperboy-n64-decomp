#include "common.h"
#include "types/motion_state.h"

MotionState::~MotionState() {
}

MotionState::MotionState() {
    kind = 0x27;
    obj = NULL;
}

void MotionState::update(s32 dt) {
}

void MotionState::begin() {
}

void MotionState::setParam(MotionState_Arg arg) {
}

void MotionState::stop() {
}

void MotionState::init(s32 kind, ScriptedObject* obj) {
    this->kind = kind;
    this->obj = obj;
}

s32 MotionState::getKind() {
    return kind;
}

void MotionState::reset() {
}

void MotionState::reverse() {
}
