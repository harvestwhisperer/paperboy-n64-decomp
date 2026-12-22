#include "common.h"
#include "types/n64_material.h"

void N64Material::load() {
    if (flags & MATERIAL_LOADED) {
        unload();
    }
    flags |= MATERIAL_LOADED;
}

void N64Material::unload() {
}
