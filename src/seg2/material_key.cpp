#include "common.h"
#include "types/material_key.h"
#include "types/render/gol_render_device.h"
#include "src/main/pak_note_name.h"

void MaterialKey::clear() {
    material = NULL;
    value = 0;
}

void MaterialKey::setByName(GolRenderDevice* dev, const char* name, s32 value) {
    material = (GolMaterial*)dev->findMaterial(name);
    if (material == NULL) {
        char msg[40];
        strcpy(msg, "Unable to find named material: ");
        s32 len = strlen(msg);
        strncpy(msg + len, name, 8);
        msg[len + 8] = '\0';
        __assert("", 0, 0, 0);
    }
    this->value = value;
}

MaterialKey::MaterialKey() {
    material = NULL;
    value = 0;
}

// The linker filled the rest of the word after the TU's last literal with junk.
#if defined(VERSION_PAL)
RODATA_JUNK("0x6D, 0x65, 0x64");
#else
RODATA_JUNK("0x59, 0x00, 0x00");
#endif
