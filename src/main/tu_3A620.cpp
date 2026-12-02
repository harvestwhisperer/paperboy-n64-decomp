#include "common.h"
#include "types/render/gol_render_device.h"
#include "types/unk_800034F8.h"
#include "src/main/tu_3A620.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_7FE0.h"

s32 D_80074090 = -1;

void Unk_800034F8::vfunc7(s32 idx, GolSurfaceFormat* format, s32 width, s32 height) {
    this->textures[idx].vfunc14(this->device, format, width, height);
}

GolTexture* Unk_800034F8::vfunc11(s32 idx) {
    return &this->textures[idx];
}

void func_80039A94(s32 heap) {
    D_80074090 = heap;
}

void Unk_800034F8::vfunc3() {
    if (this->textures != NULL) {
        delete[] this->textures;
        this->textures = NULL;
    }
    this->Unk_800023D0::vfunc3();
}

void Unk_800034F8::vfunc5() {
    this->func_80028A38();
}

void Unk_800034F8::vfunc4() {
    u32 i = 0;
    if (this->device != NULL) {
        for (; i < this->count; i++) {
            if (this->textures[i].unk22 & 1) {
                Unk_800037A8* tex = &this->textures[i];
                tex->vfunc15();
            }
        }
    }
}

void Unk_800034F8::vfunc6() {
    func_8004B3BC(D_80074090);
    this->textures = new Unk_800037A8[this->count];
    func_8004B390();
    if (this->textures == NULL)
        __assert("", NULL, 0, NULL);
}

Unk_800034F8::~Unk_800034F8() {
    this->vfunc3();
}

Unk_800034F8::Unk_800034F8() {
    this->textures = NULL;
}
