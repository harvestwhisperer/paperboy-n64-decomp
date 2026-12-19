#include "common.h"
#include "types/character_object.h"

void CharacterObject::reset() {
    ScriptedObject::reset();
}

void CharacterObject::advance(s32 dt) {
    ScriptedObject::advance(dt);
}

void CharacterObject::release() {
    ScriptedObject::release();
}

CharacterObject::CharacterObject() {
}

CharacterObject::~CharacterObject() {
}
