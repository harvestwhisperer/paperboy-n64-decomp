#include "common.h"
#include "types/unk_800BC3F0.h"
#include "types/unk_800BC330.h"
#include "types/unk_800BC418.h"
#include "types/unk_800BC480.h"
#include "types/unk_800BC4E0.h"
#include "types/unk_800BC640.h"
#include "types/game.h"
#include "types/app.h"
#include "src/main/tu_7FE0.h"
#include "src/seg2/tu_DDF60.h"

void Unk_800BC3F0::func_80115B80(Unk_800BC580* obj) {
    delete obj;
}

Unk_800BC3F0::~Unk_800BC3F0() {
    D_801294E0 = NULL;
}

Unk_800BC3F0::Unk_800BC3F0() {
    device = NULL;
    factory = NULL;
    D_801294E0 = this;
}

Unk_800BC580* Unk_800BC3F0::func_80115C20(Unk_800C79C0* desc, u8 variant) {
    Unk_800BC580* obj = new Unk_800BC640;
    obj->vfunc6(desc, variant, binary);
    return obj;
}

Unk_800BC580* Unk_800BC3F0::func_80115C98(Unk_800C79C0* desc, u8 variant) {
    Unk_800BC580* obj = new Unk_800BC4E0;
    obj->vfunc6(desc, variant, binary);
    return obj;
}

Unk_800BC580* Unk_800BC3F0::func_80115D10(Unk_800C79C0* desc, u8 variant) {
    Unk_800BC580* obj = new Unk_800BC330;
    obj->vfunc6(desc, variant, binary);
    return obj;
}

Unk_800BC580* Unk_800BC3F0::func_80115D88(Unk_800C79C0* desc, u8 variant) {
    Unk_800BC580* obj = new Unk_800BC418;
    obj->vfunc6(desc, variant, binary);
    return obj;
}

Unk_800BC580* Unk_800BC3F0::func_80115E00(Unk_800C79C0* desc, u8 variant) {
    Unk_800BC580* obj = new Unk_800BC480;
    obj->vfunc6(desc, variant, binary);
    return obj;
}

void Unk_800BC3F0::func_80115E78() {
    device = NULL;
    factory = NULL;
}

// Takes the render device and the platform factory from the application, and whether the
// game reads binary files.
void Unk_800BC3F0::func_80115E84() {
    GolRenderDevice* dev = (GolRenderDevice*)D_8006AB04->unk48->unk78;
    Unk_80003278* f = D_8006AB04->unk48->unk6C;
    device = dev;
    factory = f;
    if (D_8006AB04->unk10) {
        binary = TRUE;
    } else {
        binary = FALSE;
    }
}

Unk_800BC3F0* Unk_800BC3F0::func_80115EC0() {
    return D_801294E0;
}

// The constructor's and destructor's atlas names until the atlas has the compiler's.
asm(".globl func_80115BDC\n.set func_80115BDC, __12Unk_800BC3F0\n"
    ".globl func_80115BB0\n.set func_80115BB0, _._12Unk_800BC3F0");
