#include "common.h"
#include "types/n64_material.h"

void N64Material::load() {
    if (flags & 1) {
        unload();
    }
    flags |= 1;
}

void N64Material::unload() {
}
