#ifndef UNK_800B4F90_H
#define UNK_800B4F90_H

#pragma interface

#include "common.h"
#include "types/unk_800B4B20.h"
#include "types/unk_800EFF10.h"

// One row of the bike's handling table D_80127540, picked by the gear (`gear`, 0..6).
struct Unk_800B4F90_Params {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 viewAngle;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
};
SIZE_ASSERT(Unk_800B4F90_Params, 0x24);


// tu_98F50's Unk_800B4B20: the paperboy's bike (one instance D_8012765C). Slot 60 is its
// physics step; slots 63..78 set the rider's inputs (0x420..0x42C); `gear` selects a row of the
// handling table D_80127540.
class Unk_800B4F90 : public Unk_800B4B20 {
  public:
    /* 0x1E0 */ Unk_800B9300* unk1E0; // the object it follows
    /* 0x1E4 */ Vec3f unk1E4;
    /* 0x1F0 */ Vec3f unk1F0;
    /* 0x1FC */ Vec3f unk1FC;
    /* 0x208 */ Vec3f unk208;
    /* 0x214 */ Vec3f unk214;
    /* 0x220 */ Vec3f unk220;
    /* 0x22C */ f32 unk22C;
    /* 0x230 */ f32 unk230;
    /* 0x234 */ void* unk234;
    /* 0x238 */ f32 unk238;
    /* 0x23C */ Vec3f unk23C;
    /* 0x248 */ Vec3f unk248;
    /* 0x254 */ Vec3f unk254;
    /* 0x260 */ f32 unk260;
    /* 0x264 */ f32 unk264;
    /* 0x268 */ f32 unk268;
    /* 0x26C */ f32 unk26C;
    /* 0x270 */ Vec3f unk270;
    /* 0x27C */ Vec3f unk27C;
    /* 0x288 */ f32 unk288;
    /* 0x28C */ f32 unk28C;
    /* 0x290 */ f32 unk290;
    /* 0x294 */ f32 unk294;
    /* 0x298 */ f32 unk298;
    /* 0x29C */ f32 unk29C;
    /* 0x2A0 */ f32 unk2A0;
    /* 0x2A4 */ Vec3f unk2A4;
    /* 0x2B0 */ f32 unk2B0;
    /* 0x2B4 */ s32 gear;
    /* 0x2B8 */ u32 unk2B8;
    /* 0x2BC */ s32 unk2BC;
    /* 0x2C0 */ s32 unk2C0;
    /* 0x2C4 */ f32 springPos; // a damped spring (func_800D3138)
    /* 0x2C8 */ f32 springVel;
    /* 0x2CC */ f32 springMass;
    /* 0x2D0 */ f32 springDamping;
    /* 0x2D4 */ f32 springStiffness;
    /* 0x2D8 */ s32 unk2D8;
    /* 0x2DC */ Unk_800EFEBC unk2DC;
    /* 0x348 */ Unk_800EFEBC unk348;
    /* 0x3B4 */ Unk_800EFEBC unk3B4;
    /* 0x420 */ f32 unk420;
    /* 0x424 */ f32 unk424;
    /* 0x428 */ f32 unk428;
    /* 0x42C */ f32 unk42C;
    /* 0x430 */ f32 unk430;
    /* 0x434 */ f32 unk434;
    /* 0x438 */ f32 unk438;
    /* 0x43C */ Vec3f unk43C;
    /* 0x448 */ Vec3f unk448;
    /* 0x454 */ f32 unk454;
    /* 0x458 */ Unk_800B9300* unk458;
    /* 0x45C */ s32 unk45C;
    /* 0x460 */ s32 unk460;

    Unk_800B4F90() asm("__12Unk_800B4F90");
    virtual ~Unk_800B4F90();
    s32 vfunc27() asm("func_800D30E8");
    void vfunc32(Vec3f* pos, s32 b) asm("func_800D2FF0");
    void vfunc60(s32 dt, s32 selected) asm("func_800D268C");
    void vfunc61(s32 a, f32 b, f32 c, s32 d) asm("func_800D3474");
    void vfunc62(GolCameraBase* camera) asm("func_800D351C");
    void vfunc63() asm("func_800D2FE0");
    void vfunc64() asm("func_800D2FD8");
    void vfunc65() asm("func_800D2FC8");
    void vfunc66() asm("func_800D2FC0");
    void vfunc67() asm("func_800D2FB0");
    void vfunc68() asm("func_800D2FA8");
    void vfunc69() asm("func_800D2F98");
    void vfunc70() asm("func_800D2F90");
    void vfunc71() asm("func_800D2F80");
    void vfunc72() asm("func_800D2F78");
    void vfunc73() asm("func_800D2F68");
    void vfunc74() asm("func_800D2F60");
    void vfunc75() asm("func_800D2F50");
    void vfunc76() asm("func_800D2F48");
    void vfunc77() asm("func_800D2F38");
    void vfunc78() asm("func_800D2F30");

    void func_800D0B70(s32 gear) asm("func_800D0B70");
    void func_800D0F74() asm("func_800D0F74");
    void func_800D11D0(s32 dt) asm("func_800D11D0");
    void func_800D1DE8() asm("func_800D1DE8");
    void func_800D1F6C(s32 dt) asm("func_800D1F6C");
    void func_800D2DF4(Unk_800B8BC8* other) asm("func_800D2DF4");
    void func_800D3138(s32 dt) asm("func_800D3138");
    void func_800D3198() asm("func_800D3198");
    void func_800D3224() asm("func_800D3224");
    s32 func_800D32F0() asm("func_800D32F0");
    void func_800D33BC() asm("func_800D33BC");
    void func_800D3490() asm("func_800D3490");
    void func_800D34E4(Unk_800B9300* target) asm("func_800D34E4");
    void func_800D35B8(s32 gear) asm("func_800D35B8");
    void func_800D3638() asm("func_800D3638");
    void func_800D3714(Vec3f* out) asm("func_800D3714");
    void func_800D3734(Vec3f* v) asm("func_800D3734");
    void func_800D3754(Vec3f* v) asm("func_800D3754");
    void func_800D3774(f32 value) asm("func_800D3774");
    void func_800D377C(Vec3f* v) asm("func_800D377C");
    void func_800D379C(f32 value) asm("func_800D379C");
    s32 func_800D37B0() asm("func_800D37B0");
    void func_800D37BC(f32 value) asm("func_800D37BC");
    void func_800D37C4() asm("func_800D37C4");
    void func_800D37CC() asm("func_800D37CC");
};
SIZE_ASSERT(Unk_800B4F90, 0x464);

#endif
