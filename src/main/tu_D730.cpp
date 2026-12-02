#include "common.h"
#include "PR/os.h"
#include "segment_symbols.h"
#include "types/app.h"
#include "types/render/gol_render_device.h"
#include "src/main/tu_39890.h"
#include "src/main/tu_43DD0.h"
#include "src/main/tu_7FE0.h"

// The compiler's static constructor and destructor of D_80079460 (an Unk_80003278 holding an
// Unk_800025D0). The compiler writes them after a TU's functions, so they are a TU of their
// own (research/decomp/main_tu_D730.md).
INCLUDE_ASM("src/main/tu_D730", func_8000CB30);

INCLUDE_ASM("src/main/tu_D730", func_8000CB60);

s32 Unk_80000B78::vfunc14(s32 flags) {
    s32 v = 0x80;
    if (flags & 0x10) {
        v = 0x1080;
    }
    if (flags & 0x40) {
        v |= 0x8;
    }
    if (osTvType == 0) {
        v |= 0x10;
    } else if (osTvType == 2) {
        v |= 0x100000;
    }
    return v;
}

N64ControllerSystem* Unk_80000B78::vfunc13() {
    return &this->subD0E8;
}

s32 Unk_80000B78::vfunc12() {
    OSTime t = osGetTime();
    u32 lo = t;
    u64 dt = lo - this->unk11AA8;
    this->unk90 = dt / 0xB71B;
    if (this->unk94 < this->unk90) {
        this->unk90 = this->unk94;
    }
    this->unk11AA8 = lo;
    this->unk8C = lo / 1000000;
    this->subD0E8.poll(this->unk90);
    return 1;
}

void Unk_80000B78::vfunc11() {
}

s32 Unk_80000B78::vfunc9(s32 a, s32 b, s32 c, s32 d) {
    if (this->unk0 & 2) {
        this->vfunc7();
        this->vfunc10();
    }
    this->unk7C = a;
    this->unk80 = b;
    this->unk84 = c;
    this->unk0 = (this->unk0 & ~0x7A) | (d & 0x78);
    s32 r = this->vfunc14(this->unk0);
    s32 result = this->unk70->vfunc4(a, b, c, r);
    GolRenderDevice* device = *(GolRenderDevice**)((u8*)this->unk70 + 0x1C);
    this->unk78 = (s32)device;
    this->unk74 = (s32)device->vfunc6();
    this->unk0 |= 2;
    this->vfunc6();
    return result;
}

void Unk_80000B78::func_8000CDD8() {
    Unk_80000AE0* io = &this->io[0];
    if (io->func_80048A40((s32)jam_ROM_START, romfill_ROM_START - jam_ROM_START, 0x82, 0x8000)) {
        __assert("", 0, 0, 0);
    }
    GolFileSource* archive = &this->archives[0];
    this->unk68 = 1;
    archive->open(io);
    D_800763F8 = archive;
    D_800763FC = 1;
}

void Unk_80000B78::vfunc5() {
    this->unk6C = 0;
    this->unk70 = NULL;
}

void Unk_80000B78::vfunc4() {
    this->unk6C = &this->inner;
    this->unk70 = func_80039420(&this->inner);
}

void Unk_80000B78::vfunc7() {
    this->subD0E8.shutdown();
}

void Unk_80000B78::vfunc6() {
    N64ControllerSystem* sub = &this->subD0E8;
    sub->sched = (OSSched*)((u8*)this->unk70 + 0x20);
    sub->func_80046BC0();
}

void Unk_80000B78::vfunc3() {
    this->vfunc10();
    this->unk0 = 0;
}

void Unk_80000B78::vfunc10() {
    Unk_8000C780* h = this->unk70;
    this->unk74 = 0;
    this->unk78 = 0;
    if (h != NULL && (h->unkC & 1)) {
        h->vfunc5();
    }
    this->unk0 &= ~2;
}

void Unk_80000B78::vfunc2(const char* name, s32 doInit) {
    if (this->unk0 & 1) {
        this->vfunc3();
    }
    if (doInit) {
        this->func_8000CDD8();
    }
    this->vfunc4();
    this->unk0 |= 1;
    u32 t = osGetTime();
    this->unk11AA8 = t;
    this->unk8C = t / 1000000;
}

Unk_80000B78::~Unk_80000B78() {
    this->vfunc3();
}

Unk_80000B78::Unk_80000B78() {
    this->unk11AA8 = 0;
}
