#include "common.h"
#include "types/motion_state.h"

void MotionState::reverse() {
}

void MotionState::reset() {
}

s32 MotionState::getKind() {
    return kind;
}

void MotionState::init(s32 kind, ScriptedObject* obj) {
    this->kind = kind;
    this->obj = obj;
}

void MotionState::stop() {
}

void MotionState::setParam(MotionState_Arg arg) {
}

void MotionState::begin() {
}

void MotionState::update(s32 dt) {
}

MotionState::MotionState() {
    kind = 0x27;
    obj = NULL;
}

MotionState::~MotionState() {
}
