#include "common.h"
#include "types/n64_material_set.h"

void N64Material::func_8002EB00() {
}

void N64Material::func_8002EB08() {
    if (flags & 1) {
        func_8002EB00();
    }
    flags |= 1;
}
