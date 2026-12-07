#ifndef UNK_800B4B20_H
#define UNK_800B4B20_H

#pragma interface

#include "common.h"
#include "types/unk_800B9300.h"
#include "types/vector.h"

struct GolCameraBase;

// tu_984C0's round object with a camera (unk14C): the base of tu_98F50's Unk_800B4F90 (the
// paperboy's bike, D_8012765C) and tu_9BBD0's Unk_800B5308 (D_80127660). It keeps a position,
// two direction vectors (0x15C, 0x168: the rows of its orientation, func_800D0594) and two
// offsets (0x174, 0x180) blended by func_800D00E0, and steering state (0x18C..0x1D4) that the
// rider's input handler (tu_9CD20's Unk_800B56C8) drives through slots 61 and 63..78.
class Unk_800B4B20 : public Unk_800B9300 {
  public:
    /* 0x14C */ GolCameraBase* camera;
    /* 0x150 */ Vec3f unk150;
    /* 0x15C */ Vec3f unk15C;
    /* 0x168 */ Vec3f unk168;
    /* 0x174 */ Vec3f unk174;
    /* 0x180 */ Vec3f unk180;
    /* 0x18C */ f32 unk18C;
    /* 0x190 */ f32 unk190;
    /* 0x194 */ f32 unk194;
    /* 0x198 */ f32 unk198;
    /* 0x19C */ f32 unk19C;
    /* 0x1A0 */ f32 unk1A0;
    /* 0x1A4 */ f32 unk1A4;
    /* 0x1A8 */ f32 unk1A8;
    /* 0x1AC */ f32 unk1AC;
    /* 0x1B0 */ f32 unk1B0;
    /* 0x1B4 */ f32 unk1B4;
    /* 0x1B8 */ f32 unk1B8;
    /* 0x1BC */ f32 unk1BC;
    /* 0x1C0 */ f32 unk1C0;
    /* 0x1C4 */ f32 unk1C4;
    /* 0x1C8 */ f32 unk1C8;
    /* 0x1CC */ f32 unk1CC;
    /* 0x1D0 */ f32 unk1D0;
    /* 0x1D4 */ s32 unk1D4;
    /* 0x1D8 */ f32 unk1D8;
    /* 0x1DC */ f32 unk1DC;

    Unk_800B4B20();
    virtual ~Unk_800B4B20();
    void vfunc24() asm("func_800D0848");
    void vfunc57() asm("func_800D0874");
    virtual void vfunc60(s32 dt, s32 b) asm("func_800D086C");
    virtual void vfunc61(s32 a, f32 b, f32 c, s32 d) asm("func_800D0864");
    virtual void vfunc62(GolCameraBase* camera) asm("func_800D0840");
    virtual void vfunc63() asm("func_800D0AE8");
    virtual void vfunc64() asm("func_800D0AE0");
    virtual void vfunc65() asm("func_800D0AD8");
    virtual void vfunc66() asm("func_800D0AD0");
    virtual void vfunc67() asm("func_800D0AC8");
    virtual void vfunc68() asm("func_800D0AC0");
    virtual void vfunc69() asm("func_800D0AB8");
    virtual void vfunc70() asm("func_800D0AB0");
    virtual void vfunc71() asm("func_800D0AA8");
    virtual void vfunc72() asm("func_800D0AA0");
    virtual void vfunc73() asm("func_800D0A98");
    virtual void vfunc74() asm("func_800D0A90");
    virtual void vfunc75() asm("func_800D0A88");
    virtual void vfunc76() asm("func_800D0A80");
    virtual void vfunc77() asm("func_800D0A78");
    virtual void vfunc78() asm("func_800D0A70");

    void func_800D00E0(s32 dt) asm("func_800D00E0");
    void func_800D0338(f32 value) asm("func_800D0338");
    void func_800D0340(Vec3f* out) asm("func_800D0340");
    void func_800D0430(f32 angle) asm("func_800D0430");
    void func_800D04D0(Vec3f* point, Vec3f* out) asm("func_800D04D0");
    void func_800D0514(Vec3f* v) asm("func_800D0514");
    void func_800D0534(Vec3f* out) asm("func_800D0534");
    void func_800D0554(Vec3f* v) asm("func_800D0554");
    void func_800D0574(Vec3f* out) asm("func_800D0574");
    void func_800D0594(Mat3f* out) asm("func_800D0594");
    void func_800D0658(Vec3f* out) asm("func_800D0658");
    void func_800D0678(Vec3f* out) asm("func_800D0678");
    void func_800D0698() asm("func_800D0698");
    void func_800D06C4() asm("func_800D06C4");
    void func_800D07CC() asm("func_800D07CC");
    f32 func_800D0A24() asm("func_800D0A24");
    void func_800D0A30(Vec3f* v) asm("func_800D0A30");
    void func_800D0A50(Vec3f* v) asm("func_800D0A50");
    void func_800D0AF0() asm("func_800D0AF0");
    void func_800D0AF8() asm("func_800D0AF8");
    void func_800D0B00() asm("func_800D0B00");
    void func_800D0B08() asm("func_800D0B08");
    void func_800D0B18() asm("func_800D0B18");
    void func_800D0B20() asm("func_800D0B20");
    void func_800D0B30() asm("func_800D0B30");
    void func_800D0B38() asm("func_800D0B38");
    void func_800D0B48() asm("func_800D0B48");
    void func_800D0B50() asm("func_800D0B50");
    GolCameraBase* func_800D0B60() asm("func_800D0B60");
};
SIZE_ASSERT(Unk_800B4B20, 0x1E0);

#endif
