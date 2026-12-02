#ifndef RENDER_GOL_RENDER_DEVICE_H
#define RENDER_GOL_RENDER_DEVICE_H

#include "common.h"
#include "types/gol_surface_format.h"
#include "types/gol_name_table.h"
#include "types/vector.h"

class Unk_800025D0;
class Unk_80002918;
class GolSurface;

// An entry of GolRenderDevice's four resource lists (unk34..unk40): a name table with a link.
struct Unk_80024F30 : GolNameTable {
    /* 0x0C */ s32 unkC;
    /* 0x10 */ Unk_80024F30* next;

    virtual void vfunc4() = 0;
    virtual UNK vfunc5() = 0;
    virtual UNK vfunc6() = 0;
    virtual UNK vfunc7() = 0;
    virtual UNK vfunc8() = 0;
};

struct Unk_80025E7C_Inner {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ // vptr

    virtual UNK vfunc1() = 0;
    virtual UNK vfunc2() = 0;
    virtual UNK vfunc3() = 0;
    virtual UNK vfunc4() = 0;
    virtual UNK vfunc5() = 0;
    virtual UNK vfunc6() = 0;
    virtual UNK vfunc7() = 0;
    virtual UNK vfunc8() = 0;
    virtual void vfunc9(f32* a, f32* b) = 0;
    virtual UNK vfunc10() = 0;
    virtual UNK vfunc11() = 0;
    virtual UNK vfunc12() = 0;
    virtual UNK vfunc13() = 0;
    virtual UNK vfunc14() = 0;
    virtual UNK vfunc15() = 0;
    virtual UNK vfunc16() = 0;
    virtual UNK vfunc17(UNK) = 0;
};

// GolRenderDevice::unk8.
struct Unk_8002699C {
    /* 0x00 */ Unk_80025E7C_Inner* inner;
    /* 0x04 */ u8 pad4[0x2C];
    /* 0x30 */ u32 data[51];
};

// What Unk_80025E7C::vfunc6 fills in.
struct Unk_80025E7C_Geom {
    /* 0x00 */ s32 status;
    /* 0x04 */ s32 idx;
    /* 0x08 */ f32 vec_a[3];
    /* 0x14 */ f32 pad14;
    /* 0x18 */ f32 vec_b[3];
};

// What Unk_80025E7C::vfunc23 returns.
struct Unk_80025E7C_Item {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ // vptr

    virtual UNK vfunc1() = 0;
    virtual UNK vfunc2() = 0;
    virtual UNK vfunc3() = 0;
    virtual UNK vfunc4() = 0;
    virtual UNK vfunc5() = 0;
    virtual UNK vfunc6() = 0;
    virtual Unk_80025E7C_Inner* vfunc7(s32) = 0;
};

// The object GolRenderDevice::vfunc41/vfunc42 shade (vptr at 0x30, like GolWorldEntity).
struct Unk_80025E7C {
    /* 0x00 */ char pad0[0x30];
    /* 0x30 */ // vptr

    virtual UNK vfunc1() = 0;
    virtual UNK vfunc2() = 0;
    virtual UNK vfunc3() = 0;
    virtual UNK vfunc4() = 0;
    virtual UNK vfunc5() = 0;
    virtual void vfunc6(void* src, Unk_80025E7C_Geom* out) = 0;
    virtual UNK vfunc7() = 0;
    virtual UNK vfunc8() = 0;
    virtual UNK vfunc9() = 0;
    virtual UNK vfunc10() = 0;
    virtual UNK vfunc11() = 0;
    virtual UNK vfunc12() = 0;
    virtual UNK vfunc13() = 0;
    virtual void vfunc14(f32* in, f32* out) = 0;
    virtual UNK vfunc15() = 0;
    virtual UNK vfunc16() = 0;
    virtual void vfunc17(f32* in, f32* out) = 0;
    virtual UNK vfunc18() = 0;
    virtual UNK vfunc19() = 0;
    virtual UNK vfunc20() = 0;
    virtual UNK vfunc21() = 0;
    virtual UNK vfunc22() = 0;
    virtual Unk_80025E7C_Item* vfunc23(s32 idx) = 0;
    virtual void vfunc24(s32 idx) = 0;
};

class GolRenderDevice {
  public:
    /* 0x000 */ s32 flags;
    /* 0x004 */ u16 unk4;
    /* 0x006 */ u16 unk6;
    /* 0x008 */ Unk_8002699C* unk8;
    /* 0x00C */ s32 unkC;
    /* 0x010 */ s32 unk10;
    /* 0x014 */ s32 unk14;
    /* 0x018 */ s32 unk18;
    /* 0x01C */ s32 unk1C;
    /* 0x020 */ s32 unk20;
    /* 0x024 */ s32 unk24;
    /* 0x028 */ s32 unk28;
    /* 0x02C */ u32 unk2C;
    /* 0x030 */ GolSurfaceFormat* unk30;
    /* 0x034 */ Unk_80024F30* unk34;
    /* 0x038 */ Unk_80024F30* unk38;
    /* 0x03C */ Unk_80024F30* unk3C;
    /* 0x040 */ Unk_80024F30* unk40;
    /* 0x044 */ s32 unk44;
    /* 0x048 */ u8 unk48[0xCC];
    /* 0x114 */ s32 unk114;
    /* 0x118 */ u32 unk118;
    /* 0x11C */ s32 unk11C;
    /* 0x120 */ s32 unk120[3];
    /* vtable at 0x12C */

    GolRenderDevice();
    virtual s32 vfunc1() asm("func_8002515C");
    virtual void vfunc2() asm("func_80025050");
    virtual ~GolRenderDevice();
    virtual void vfunc4(struct GolSurfaceFormat* req, struct GolSurfaceFormat* out, s32 flag) asm("func_80025238");
    virtual UNK vfunc5(UNK) = 0;
    virtual GolSurface* vfunc6() = 0;
    virtual UNK vfunc7(UNK) = 0;
    virtual UNK vfunc8(UNK) = 0;
    virtual UNK vfunc9(UNK) = 0;
    virtual void vfunc10() asm("func_80026310");
    virtual void vfunc11() asm("func_80026414");
    virtual void vfunc12(s32 val) asm("func_80026400");
    virtual void vfunc13(s32 val) asm("func_800263C0");
    virtual void vfunc14() asm("func_800263A0");
    virtual void vfunc15() asm("func_80026398");
    virtual void vfunc16() asm("func_80026388");
    virtual void vfunc17() asm("func_80026380");
    virtual void vfunc18() asm("func_8002636C");
    virtual void vfunc19() asm("func_80026354");
    virtual s32 vfunc20() asm("func_8002634C");
    virtual void vfunc21() asm("func_80026344");
    virtual void vfunc22(UNK, UNK arg) asm("func_80026318");
    virtual UNK vfunc23(s32 idx) = 0;
    virtual void vfunc24(UNK) = 0;
    virtual void vfunc25() asm("func_800263B8");
    virtual UNK vfunc26(UNK) = 0;
    virtual UNK vfunc27(UNK) = 0;
    virtual UNK vfunc28(UNK) = 0;
    virtual UNK vfunc29(UNK) = 0;
    virtual UNK vfunc30(UNK) = 0;
    virtual UNK vfunc31(UNK) = 0;
    virtual UNK vfunc32(UNK) = 0;
    virtual UNK vfunc33(UNK) = 0;
    virtual UNK vfunc34(UNK) = 0;
    virtual void vfunc35(UNK arg) = 0;
    virtual UNK vfunc36(UNK) = 0;
    virtual void vfunc37() asm("func_800264E4");
    virtual void vfunc38() asm("func_800264DC");
    virtual void vfunc39() asm("func_800264D4");
    virtual void vfunc40() asm("func_800264CC");
    virtual void vfunc41(Unk_80025E7C* arg1) asm("func_80025E7C");
    virtual void vfunc42(Unk_80025E7C* arg1, Vec3f* arg2, Vec3f* arg3, Vec3f* arg4) asm("func_800260AC");
    virtual void vfunc43(Unk_80025E7C* arg, f32 f1, f32 f2) asm("func_800264A0");
    virtual UNK vfunc44(UNK) = 0;
    virtual UNK vfunc45(UNK) = 0;
    virtual void vfunc46(s16 a, s16 b) asm("func_80026488");
    virtual void vfunc47() asm("func_80026474");
    virtual void vfunc48(const char* src) asm("func_80026450");
    virtual void vfunc49() asm("func_80026438");
    virtual void vfunc50() asm("func_800263B0");
    virtual void vfunc51() asm("func_800263A8");
    virtual UNK vfunc52(UNK) = 0;
    virtual UNK vfunc53(UNK) = 0;
    virtual UNK vfunc54(UNK) = 0;
    virtual UNK vfunc55(UNK) = 0;
    virtual UNK vfunc56(UNK) = 0;
    virtual UNK vfunc57(UNK) = 0;
    virtual UNK vfunc58(UNK) = 0;
    virtual void vfunc59() asm("func_80026390");
    virtual UNK vfunc60(UNK) = 0;
    virtual void vfunc61() asm("func_800264EC");
    virtual UNK vfunc62(UNK) = 0;
    virtual UNK vfunc63(UNK) = 0;
    virtual UNK vfunc64(UNK) = 0;
    virtual UNK vfunc65(UNK) = 0;
    virtual UNK vfunc66(UNK) = 0;
    virtual UNK vfunc67(UNK) = 0;
    virtual s32 vfunc68() asm("func_800264F4");

    // non-virtual members
    void func_80024F30() asm("func_80024F30");
    void* func_800264FC(const char* arg) asm("func_800264FC");
    void func_80026560(Unk_80024F30* node) asm("func_80026560");
    void func_800265BC(Unk_80024F30* node) asm("func_800265BC");
    void* func_800265CC(const char* arg) asm("func_800265CC");
    void func_80026630(Unk_80024F30* node) asm("func_80026630");
    void func_8002668C(Unk_80024F30* node) asm("func_8002668C");
    void* func_8002669C(const char* arg) asm("func_8002669C");
    void func_80026700(Unk_80024F30* node) asm("func_80026700");
    void func_8002675C(Unk_80024F30* node) asm("func_8002675C");
    void* func_8002676C(const char* arg) asm("func_8002676C");
    void func_800267D0(Unk_80024F30* node) asm("func_800267D0");
    void func_8002682C(Unk_80024F30* node) asm("func_8002682C");
    s32 func_8002692C() asm("func_8002692C");
    s32 func_8002693C() asm("func_8002693C");
    s32 func_8002694C() asm("func_8002694C");
    s32 func_8002695C() asm("func_8002695C");
    s32 func_8002696C() asm("func_8002696C");
    u16 func_80026978() asm("func_80026978");
    u16 func_80026984() asm("func_80026984");
    s32 func_80026990() asm("func_80026990");
    void func_8002699C(UNK arg) asm("func_8002699C");
    void func_800269D0(u32* dst) asm("func_800269D0");
    void* func_80026A24() asm("func_80026A24");
    s32 func_80026A2C(s32 i) asm("func_80026A2C");
    s32 func_80026A40() asm("func_80026A40");
    s32 func_80026A4C() asm("func_80026A4C");
    Unk_8002699C* func_80026A58() asm("func_80026A58");
    void func_80026A64(u32* dst) asm("func_80026A64");
    s32 func_80026AB8() asm("func_80026AB8");
    s32 func_80026AC4() asm("func_80026AC4");
    s32 func_80026AD0() asm("func_80026AD0");
    s32 func_80026ADC() asm("func_80026ADC");
    s32 func_80026AE8() asm("func_80026AE8");
    s32 func_80026AF4() asm("func_80026AF4");
    s32 func_80026B00() asm("func_80026B00");
    s32 func_80026B0C() asm("func_80026B0C");
    s32 func_80026B18() asm("func_80026B18");
    s32 func_80026B24() asm("func_80026B24");
    s32 func_80026B30() asm("func_80026B30");
    void func_80026B3C(s32 v) asm("func_80026B3C");
};

class N64RenderContext : public GolRenderDevice {
  public:
    /* 0x130 */ char pad130[0xCD50 - 0x130];

    N64RenderContext();
    s32 vfunc1() asm("func_80036A68");
    void vfunc2() asm("func_80036AA0");
    ~N64RenderContext(); // _._16N64RenderContext
    UNK vfunc5(UNK) asm("func_8003758C");
    GolSurface* vfunc6() asm("func_80036A54");
    UNK vfunc7(UNK) asm("func_80037320");
    UNK vfunc8(UNK) asm("func_80036C00");
    UNK vfunc9(UNK) asm("func_80037540");
    void vfunc12(s32 val) asm("func_80036280");
    void vfunc13(s32 val) asm("func_800349E4");
    UNK vfunc23(s32 idx) asm("func_80036C18");
    void vfunc24(UNK) asm("func_80037104");
    UNK vfunc26(UNK) asm("func_80036878");
    UNK vfunc27(UNK) asm("func_800367C4");
    UNK vfunc28(UNK) asm("func_80036710");
    UNK vfunc29(UNK) asm("func_80036674");
    UNK vfunc30(UNK) asm("func_800365E8");
    UNK vfunc31(UNK) asm("func_800364E0");
    UNK vfunc32(UNK) asm("func_80036420");
    UNK vfunc33(UNK) asm("func_80036418");
    UNK vfunc34(UNK) asm("func_80033098");
    void vfunc35(UNK arg) asm("func_8003747C");
    UNK vfunc36(UNK) asm("func_800316E4");
    void vfunc37() asm("func_80033FD8");
    void vfunc39() asm("func_8003636C");
    void vfunc43(Unk_80025E7C* arg, f32 f1, f32 f2) asm("func_80030E88");
    UNK vfunc44(UNK) asm("func_800373C8");
    UNK vfunc45(UNK) asm("func_80031A0C");
    void vfunc46(s16 a, s16 b) asm("func_800362C8");
    void vfunc47() asm("func_800362C0");
    UNK vfunc52(UNK) asm("func_80036A60");
    UNK vfunc53(UNK) asm("func_80036EC4");
    UNK vfunc54(UNK) asm("func_80036ED4");
    UNK vfunc55(UNK) asm("func_80036F74");
    UNK vfunc56(UNK) asm("func_80036EE8");
    UNK vfunc57(UNK) asm("func_80032FC0");
    UNK vfunc58(UNK) asm("func_8003697C");
    UNK vfunc60(UNK) asm("func_8003284C");
    void vfunc61() asm("func_800363A0");
    UNK vfunc62(UNK) asm("func_80036974");
    UNK vfunc63(UNK) asm("func_8003695C");
    UNK vfunc64(UNK) asm("func_80036954");
    UNK vfunc65(UNK) asm("func_8003693C");
    UNK vfunc66(UNK) asm("func_80036934");
    UNK vfunc67(UNK) asm("func_8003692C");

    s32 func_80031B58(Unk_800025D0*, Unk_80002918*, s32, s32) asm("func_80031B58");
};

#endif
