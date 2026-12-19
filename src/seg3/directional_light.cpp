#include "common.h"
#include "types/directional_light.h"

DirectionalLight::DirectionalLight() {
    dir.x = 0;
    dir.y = 0;
    dir.z = -1.0f;
}

// Sets the direction (normalised).
void DirectionalLight::setDirection(Vec3f* v) {
    vec3_normalize(v, &dir);
}
