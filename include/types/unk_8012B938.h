#ifndef UNK_8012B938_H
#define UNK_8012B938_H

// The vtable stays asm (INCLUDE_RODATA in tu_103CB0, before the float literals of the
// functions after it): this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/gol_camera_base.h"
#include "types/unk_800B7570.h"

// tu_103CB0: the title screen's element (vtable D_8012B938, constructor func_8013C454, made by
// Unk_800B6950::func_800DF614): it flies the menu camera from the level's start view
// (D_801274C0's eye, target and up) while turning the scene round `axis` by `angle` until the
// view has faced forward six times, closing the camera window to its final size; then it
// starts music track 0x38. After two seconds it shows "%VABT:GO", and while no Rumble Pak is
// found (D_80127700->func_800D5D3C, polled each second) "If Using a Rumble Pak%Cinsert it now".
class Unk_8012B938 : public Unk_800B7570 {
  public:
    /* 0x184 */ u8 pad184[4];
    /* 0x188 */ Vec3f eye;
    /* 0x194 */ Vec3f startEye;
    /* 0x1A0 */ Vec3f unk1A0;
    /* 0x1AC */ f32 unk1AC;      // 0.05
    /* 0x1B0 */ Vec3f axis;      // the camera's up
    /* 0x1BC */ Vec3f target;
    /* 0x1C8 */ Vec3f startTarget;
    /* 0x1D4 */ f32 angle;       // the scene's turn
    /* 0x1D8 */ CameraWindow window;
    /* 0x1E8 */ s32 unk1E8;
    /* 0x1EC */ s32 done;        // the window has reached its size
    /* 0x1F0 */ s32 prompt;      // "%VABT:GO" and the Rumble Pak prompt are up
    /* 0x1F4 */ s32 timer;       // ms until the prompt
    /* 0x1F8 */ s32 turning;
    /* 0x1FC */ s32 showTitle;   // draws D_80127950's title
    /* 0x200 */ u32 facings;     // times the view faced forward
    /* 0x204 */ s32 rumbleTimer; // ms since the Rumble Pak was last looked for
    /* 0x208 */ s32 rumble;      // a Rumble Pak is in
    /* 0x20C */ s32 musicStarted;

    Unk_8012B938() asm("func_8013C454");
    virtual ~Unk_8012B938();
    void vfunc24() asm("func_8013C488");
    void vfunc26(s32 steps) asm("func_8013BF28");
    s32 vfunc27() asm("func_8013BB28");
    void vfunc57() asm("func_8013C5C4");
    void vfunc60() asm("func_8013C210");
    void vfunc61() asm("func_8013C40C");
    void vfunc62() asm("func_8013C670");
    s32 vfunc63() asm("func_8013C404");
    void vfunc64() asm("func_8013C668");
    s32 vfunc65() asm("func_8013C3FC");
    void vfunc66() asm("func_8013C660");
    s32 vfunc67() asm("func_8013C648");
    void vfunc68() asm("func_8013C640");
    s32 vfunc69() asm("func_8013C658");
    void vfunc70() asm("func_8013C650");
    void vfunc71() asm("func_8013C638");
    void vfunc72() asm("func_8013C630");
    void vfunc73() asm("func_8013C628");
    void vfunc74() asm("func_8013C620");

    void func_8013B980() asm("func_8013B980");
    void func_8013C3AC() asm("func_8013C3AC");
    void func_8013C4A4() asm("func_8013C4A4");
    void func_8013C524() asm("func_8013C524");
    s32 func_8013C614() asm("func_8013C614");
};
SIZE_ASSERT(Unk_8012B938, 0x210);

#endif
