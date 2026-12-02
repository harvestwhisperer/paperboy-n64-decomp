#include "common.h"
#include "types/app.h"
#include "types/game.h"
#include "types/gol_font_base.h"
#include "types/render/gol_render_device.h"
#include "types/unk_800029A8.h"
#include "types/unk_800BFDA4.h"
#include "src/main/tu_7FE0.h"
#include "src/seg2/tu_87F60.h"
#include "src/seg2/tu_90C10.h"

// Inlined into func_800BFCCC; defined first, so its literal heads the TU's .rodata.
static inline void loadFonts(Unk_800029A8* fonts, GolRenderDevice* device) {
    fonts->vfunc9(device, "game.fdb", 1);
}

void Unk_800BFDA4::func_800BFB80() {
    y = 20;
}

// Draws a line of text at x 20 and moves down a line.
void Unk_800BFDA4::func_800BFB8C(const char* text) {
    s32 lineY = y;
    char buf[64];
    strcpy(buf, text);
    device->vfunc26(buf, font, 20, lineY, 1.0f, 1.0f, 0, 0);
    y += 16;
}

// Draws text at (x, y).
void Unk_800BFDA4::func_800BFC0C(const char* text, s32 x, s32 y) {
    char buf[64];
    strcpy(buf, text);
    device->vfunc26(buf, font, x, y, 1.0f, 1.0f, 0, 0);
}

void Unk_800BFDA4::func_800BFC8C() {
    platform->vfunc27(fonts);
    device = NULL;
}

// Loads "game.fdb" through the platform's font table and takes its first font.
void Unk_800BFDA4::func_800BFCCC() {
    platform = D_8006AB04->unk48->unk6C;
    device = D_801272D0->device;
    fonts = platform->vfunc14();
    loadFonts(fonts, device);
    font = fonts->vfunc10(0);
    func_800BFB80();
}

#ifdef NON_MATCHING
Unk_800BFDA4::~Unk_800BFDA4() {  // differs: waits for its name (_._12Unk_800BFDA4)
    D_801258B0 = NULL;
}
#else
INCLUDE_ASM("src/seg2/tu_87F60", func_800BFD78);
#endif

Unk_800BFDA4::Unk_800BFDA4() {
    device = NULL;
    D_801258B0 = this;
}
