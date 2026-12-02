#include "common.h"
#include "types/unk_801216E4.h"
#include "types/render/gol_render_device.h"
#include "src/main/tu_7FE0.h"

void Unk_801216E4::func_801215F0() {
    material = NULL;
    value = 0;
}

void Unk_801216E4::func_801215FC(GolRenderDevice* dev, const char* name, s32 value) {
    material = (GolMaterial*)dev->func_800264FC(name);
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

Unk_801216E4::Unk_801216E4() {
    material = NULL;
    value = 0;
}

// The linker filled the rest of the word after the TU's last literal with junk.
#if defined(VERSION_PAL)
RODATA_JUNK("0x6D, 0x65, 0x64");
#else
RODATA_JUNK("0x59, 0x00, 0x00");
#endif
