#include "common.h"
#include "types/unk_801476D4.h"

Unk_801476D4::Unk_801476D4() {
    dir.x = 0;
    dir.y = 0;
    dir.z = -1.0f;
}

// Sets the direction (normalised).
void Unk_801476D4::setDirection(Vec3f* v) {
    vec3_normalize(v, &dir);
}
