#include "common.h"
#include "PR/os_libc.h"
#include "types/gol_font_base.h"
#include "types/gol_string.h"
#include "types/gol_texture.h"
#include "types/render/gol_render_device.h"
#include "src/main/tu_18120.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_7FE0.h"

INCLUDE_RODATA("src/main/tu_18120", D_800014F0);

INCLUDE_RODATA("src/main/tu_18120", D_80001530);

void GolFontBase::vfunc1(const char* arg1, GolRenderDevice* arg2) {
    GolSurfaceFormat fmt;

    GolImgFile* ctx;
    if (this->unk28 & 0x10) {
        ctx = &D_80070508;
    } else {
        ctx = &D_8006F630;
    }

    ctx->vfunc3(arg1);

    this->unk18 = ctx->unk44;

    D_8008CA40.flags = this->unk28;
    D_8006F624 = &D_8008CA40;

    if (this->unk28 & 0x20) {
        D_8008CA40.unk30 = this->unk34;
        D_8008CA40.unk30.a = 0;
        D_8008CA40.flags |= 0x800;
    }

    D_8006F624->vfunc16(arg2, ctx);

    fmt = D_8006F624->hdr;

    ctx->vfunc4();

    func_800176EC(arg1);
    func_800179CC(this, arg2, &fmt);

    this->vfunc2(arg2, &fmt);

    func_80017DA8();
    qsort(this->unk24, this->unk20, 0xC, func_8001908C);

    D_8006F624->flags = 0;
    D_8006F624->vfunc15();
}

#ifdef NON_MATCHING
// differs: register allocation and the branch layout around the first assert (paperboy-n64 draft)
void GolFontBase::func_800176EC(const char* arg1) {
    char buf[256];
    u8* addr;
    s32 pitch;
    u32 i = 1;

    s32* glyphBuf = new s32[this->unk18];
    if (glyphBuf == NULL) {
        __assert(D_80001530, NULL, 0, NULL);
    }
    D_8006F624->vfunc2(&addr, &pitch, 1);
    func_80019800(glyphBuf, addr, pitch);
    s32 r = func_80019648(this, glyphBuf, addr, pitch, 0);
    this->unk14 = r;
    this->unk24[0].unk2 = 0;
    this->unk24[0].unkA = this->unk14;
    s32 x = r + 1;
    for (; i < this->unk20; i++) {
        if (i != 1) {
            x += func_80019648(this, glyphBuf, addr, pitch, x);
        }
        this->unk24[i].unk2 = x;
        this->unk24[i].unkA = func_80019724(this, glyphBuf, addr, pitch, x);
        if (this->unk24[i].unkA == 0) {
            sprintf(buf, "Incomplete font image: %s\nmissing character %x\n", arg1, this->unk24[i].unk0);
            __assert(D_80001530, NULL, 0, NULL);
        }
        x += this->unk24[i].unkA;
    }
    D_8006F624->vfunc3();
    delete[] glyphBuf;
}
#else
INCLUDE_ASM("src/main/tu_18120", func_800176EC);
#endif

INCLUDE_ASM("src/main/tu_18120", func_800178D0);

INCLUDE_ASM("src/main/tu_18120", func_800179CC);

void GolFontBase::func_80017DA8() {
    Rect16970 rect;
    u8* addr;
    s32 pitch;
    s32 ch = 0;

    GolSurface* src = this->vfunc3(ch);
    rect.unk4 = 0;
    rect.unkC = this->unk18;
    D_8006F624->vfunc2(&addr, &pitch, 1);
    src->vfunc2(&addr, &pitch, 2);

    for (u32 i = 0; i < this->unk20; i++) {
        if (this->unk24[i].unk4 != ch) {
            src->vfunc3();
            ch = this->unk24[i].unk4;
            src = this->vfunc3(ch);
            src->vfunc2(&addr, &pitch, 2);
        }
        rect.unk0 = this->unk24[i].unk2;
        rect.unk8 = rect.unk0 + this->unk24[i].unkA;
        src->vfunc10(this->unk24[i].unk6, this->unk24[i].unk8, &D_8008CA40, &rect);
    }
    src->vfunc3();
    D_8006F624->vfunc3();
}

INCLUDE_ASM("src/main/tu_18120", func_80017F80);

INCLUDE_ASM("src/main/tu_18120", func_800183AC);

INCLUDE_ASM("src/main/tu_18120", func_800187B0);

INCLUDE_ASM("src/main/tu_18120", func_80018A1C);

INCLUDE_ASM("src/main/tu_18120", func_80018B94);

INCLUDE_ASM("src/main/tu_18120", func_80018F2C);

INCLUDE_ASM("src/main/tu_18120", func_80018F6C);

void func_80018F90(void* arg0, Rect16970* a1, Rect16970* a2, Rect16970* a3, f32 sx, f32 sy) {
    s32 lo, hi;
    lo = a1->unkC;
    hi = a3->unkC;
    if (lo < hi) {
        f32 f = sy * (f32)(hi - lo);
        a3->unkC = lo;
        a2->unkC -= (s32)f;
    }
    lo = a1->unk4;
    hi = a3->unk4;
    if (hi < lo) {
        f32 f = sy * (f32)(lo - hi);
        a3->unk4 = lo;
        a2->unk4 += (s32)f;
    }
    lo = a1->unk8;
    hi = a3->unk8;
    if (lo < hi) {
        f32 f = sx * (f32)(hi - lo);
        a3->unk8 = lo;
        a2->unk8 -= (s32)f;
    }
    {
        s32 lo2 = a1->unk0, hi2 = a3->unk0;
        if (hi2 < lo2) {
            f32 f = sx * (f32)(lo2 - hi2);
            a3->unk0 = lo2;
            a2->unk0 += (s32)f;
        }
    }
}

void func_80019080(s32 heap) {
    D_8006F620 = heap;
}

int func_8001908C(const void* a, const void* b) {
    u16 x = ((const GolFontBase_Glyph*)a)->unk0;
    u16 y = ((const GolFontBase_Glyph*)b)->unk0;
    if (x > y) {
        return 1;
    }
    if (x == y) {
        return 0;
    }
    return -1;
}

INCLUDE_ASM("src/main/tu_18120", func_800190B8);

INCLUDE_ASM("src/main/tu_18120", func_80019250);

s32 GolFontBase::func_80019398(u16 ch) {
    s32 lo = 0;
    s32 hi = this->unk20 - 1;
    s32 mid;

    for (mid = this->unk20 >> 1; lo <= hi; mid = (lo + hi) >> 1) {
        if (this->unk24[mid].unk0 == ch) {
            break;
        }
        if (ch < this->unk24[mid].unk0) {
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    if (hi < lo) {
        return 0;
    }
    return mid;
}

INCLUDE_ASM("src/main/tu_18120", func_80019408);

INCLUDE_ASM("src/main/tu_18120", func_80019520);

INCLUDE_ASM("src/main/tu_18120", func_80019648);

INCLUDE_ASM("src/main/tu_18120", func_80019724);

void GolFontBase::func_80019800(s32* buf, u8* addr, s32 pitch) {
    u16 depth = D_8006F624->hdr.bitDepth;
    u32 i;

    if (depth == 4) {
        for (i = 0; i < this->unk18; i++, addr += pitch) {
            buf[i] = *addr >> 4;
        }
    } else {
        u32 mask = (1 << depth) - 1;
        for (i = 0; i < this->unk18; i++, addr += pitch) {
            buf[i] = (addr[0] | (addr[1] << 8) | (addr[2] << 16) | (addr[3] << 24)) & mask;
        }
    }
}

void GolFontBase::vfunc9() {
    if (this->unk24 != NULL) {
        delete[] this->unk24;
        this->unk24 = NULL;
    }
    this->unk00 = 0;
    this->unk18 = 0;
    this->unk20 = 0;
    this->unk24 = NULL;
    this->unk14 = 0;
    this->unk38.r = 0xFF;
    this->unk38.g = 0xFF;
    this->unk38.b = 0xFF;
    this->unk38.a = 0xFF;
}

void GolFontBase::func_80019924(s32 arg1) {
    this->unk20 = arg1;
    func_8004B3BC(D_8006F620);
    this->unk24 = new GolFontBase_Glyph[this->unk20];
    func_8004B390();
    if (this->unk24 == NULL) {
        __assert(D_80001530, NULL, 0, NULL);
    }
}

void GolFontBase::func_80019990(const char* a1, GolRenderDevice* a2, u8* color, GolString* str, s32 count) {
    if (this->unk24 != NULL) {
        this->vfunc9();
    }
    func_80019924(count + 1);
    this->unk24[0].unk0 = 0x20;
    for (u32 i = 1; i < this->unk20; i++) {
        this->unk24[i].unk0 = *str->func_8001075C(i - 1);
    }
    this->unk28 = 8;
    if (color != NULL) {
        this->unk28 = 0x28;
        this->unk34.r = color[0];
        this->unk34.g = color[1];
        this->unk34.b = color[2];
        this->unk34.a = color[3];
    }
    this->vfunc1(a1, a2);
}

void GolFontBase::func_80019ABC(const char* a1, GolRenderDevice* a2, u8* color, u8* str, s32 count) {
    if (this->unk24 != NULL) {
        this->vfunc9();
    }
    if (str == NULL) {
        str = D_8006F628;
        count = 0x3F;
    }
    func_80019924(count + 1);
    this->unk24[0].unk0 = 0x20;
    for (u32 i = 1; i < this->unk20; i++) {
        this->unk24[i].unk0 = str[i - 1];
    }
    this->unk28 = 8;
    if (color != NULL) {
        this->unk28 = 0x28;
        this->unk34.r = color[0];
        this->unk34.g = color[1];
        this->unk34.b = color[2];
        this->unk34.a = color[3];
    }
    this->vfunc1(a1, a2);
}

void GolFontBase::func_80019BE8(GolRenderDevice* a1, GolString* str, s32 count) {
    if (this->unk24 != NULL) {
        this->vfunc9();
    }
    func_80019924(count + 1);
    this->unk24[0].unk0 = 0x20;
    for (u32 i = 1; i < this->unk20; i++) {
        this->unk24[i].unk0 = *str->func_8001075C(i - 1);
    }
    GolFontBase_DrawPos pos;
    pos.xy = this->unk2C.coords;
    pos.flag = 0;
    this->vfunc1((const char*)&pos, a1);
}

void GolFontBase::func_80019CDC() {
    this->unk00 = 0;
    this->unk18 = 0;
    this->unk20 = 0;
    this->unk24 = NULL;
    this->unk14 = 0;
    this->unk38.r = 0xFF;
    this->unk38.g = 0xFF;
    this->unk38.b = 0xFF;
    this->unk38.a = 0xFF;
}

GolFontBase::~GolFontBase() {
    GolFontBase::vfunc9();
}

GolFontBase::GolFontBase() {
    func_80019CDC();
    this->unk2C.raw.b[0] = 0;
    this->unk28 = 0;
    this->unk1C = 0;
}

void GolFontBase::func_80019D98(ColorRGBA* arg1) {
    *arg1 = this->unk38;
}

void GolFontBase::func_80019DB0(ColorRGBA* arg1) {
    this->unk38 = *arg1;
}

s32 GolFontBase::func_80019DC8() {
    return this->unk28 & 0x20;
}

void GolFontBase::func_80019DD4(s32 arg1) {
    this->unk1C = arg1;
}

s32 GolFontBase::func_80019DDC() {
    return this->unk1C;
}

s32 GolFontBase::func_80019DE8() {
    return this->unk24 != NULL;
}

s32 GolFontBase::func_80019DF4() {
    return this->unk18;
}

void GolFontBase::func_80019E00(GolFontBase_Bytes8* arg1) {
    this->unk2C.raw = *arg1;
}

void GolFontBase::func_80019E28(ColorRGBA* arg1) {
    this->unk34 = *arg1;
    this->unk28 |= 0x800;
}

void GolFontBase::func_80019E48(u16 arg1) {
    this->unk28 = arg1;
}
