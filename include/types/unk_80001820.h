#ifndef UNK_80001820_H
#define UNK_80001820_H

// The vtable stays asm (INCLUDE_RODATA in tu_1F7F0, between the float literals): this keeps
// the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/gol_model_entity.h"
#include "types/gol_camera_base.h"
#include "types/gol_name_table.h"
#include "types/cmb_model_part_data.h"
#include "types/cmb_model_part_track_data.h"

// tu_11B40's animation set (an .adb database): one CmbModelPartData per animation (`anims`,
// `animCount`) and, for animation a and part p, the track tracks[anims[a].field20 + p].
// Its methods are in tu_11B40 (W2); only the fields tu_1F7F0 reads are named here.
struct Unk_80000FA0 : GolNameTable {
    /* 0x0C */ CmbModelPartTrackData trackData;
    /* 0x20 */ CmbModelPartTrack* tracks;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ CmbModelPartData* anims;
    /* 0x2C */ u32 animCount;
};

// The skeleton an animated entity poses: part p is vfunc7(p), a GolTransformBase.
struct Unk_8001EBF0 : WorldNode {
    /* 0x0C */ s32 frame;     // bumped once per pose, so each entity sharing it poses once
    /* 0x10 */ u32 partCount;
};

// An animated model entity: plays animation `animIndex` of an Unk_80000FA0 on a skeleton,
// optionally blending into a second animation (`blendAnim`, flags 0x20000).
struct Unk_80001820 : GolModelEntity {
    /* 0x84 */ Unk_8001EBF0* skeleton[N_ANIM_SLOTS];
    /* 0x88 */ s32 posedFrame[N_ANIM_SLOTS];
    /* 0x8C */ Unk_80000FA0* animSet[N_ANIM_SLOTS];
    /* 0x90 */ f32 time;
    /* 0x94 */ f32 speed;
    /* 0x98 */ u16 animIndex;
    /* 0x9C */ Vec3f animVel;
    /* 0xA8 */ s32 unkA8;
    /* 0xAC */ f32 blendTime;
    /* 0xB0 */ f32 blendSpeed;
    /* 0xB4 */ u16 blendAnim;
    /* 0xB8 */ Vec3f blendVel;
    /* 0xC4 */ s32 unkC4;
    /* 0xC8 */ f32 blend;
    /* 0xCC */ f32 blendRate;

    void vfunc4(s32 dt) asm("func_8001F3A8");
    void vfunc6(Vec3f* point, GolWorldEntity_FrustumResult* result) asm("func_8001FC50");
    void vfunc20(s32 index) asm("func_8001F790");
    void vfunc22() asm("func_8001FF9C");
    // func_8002009C (slot 23: skeleton i) and func_8001EBF0 (slot 24: poses slot i) take an
    // index that GolModelEntity's declarations lack; they are defined as free functions.
    s32 vfunc23() asm("func_8002009C");
    void vfunc24() asm("func_8001EBF0");

    void func_8001F038(u16 anim, s32 blendFrames, f32 startTime, s32 a4, s32 a5, s32 loop) asm("func_8001F038");
    void func_8001F9DC(s32 index, s32 part, s32 anim, f32* outRot) asm("func_8001F9DC");
    void func_8001FA58(s32 index, s32 part, s32 anim, Vec3f* outPos) asm("func_8001FA58");
    void func_8001FAD4(s32 index, s32 part, s32 anim, s32 frame, f32* outRot) asm("func_8001FAD4");
    void func_8001FB54(s32 index, s32 part, s32 anim, s32 frame, Vec3f* outPos) asm("func_8001FB54");
    s32 func_8001FBD4() asm("func_8001FBD4");
    void func_8001FD7C(s32 anim, s32 startFrame) asm("func_8001FD7C");
    void func_8001FEB8(s32 anim) asm("func_8001FEB8");
    void func_8001FED4(Unk_8001EBF0* skel, Unk_80000FA0* set, f32 radius) asm("func_8001FED4");
    void func_8001FEFC(GolModelBase* model, Unk_8001EBF0* skel, Unk_80000FA0* set, f32 radius) asm("func_8001FEFC");
    void func_8001FF28() asm("func_8001FF28");
    void func_8001FF48() asm("func_8001FF48");
    void func_8001FFC8(Unk_8001EBF0* skel, Unk_80000FA0* set, f32 radius) asm("func_8001FFC8");
    void func_80020004(GolModelBase* model, Unk_8001EBF0* skel, Unk_80000FA0* set, f32 radius) asm("func_80020004");
    Unk_80001820();
    Unk_80000FA0* func_80020088(s32 index) asm("func_80020088");
    s32 func_800200B0() asm("func_800200B0");
    f32 func_800200C0() asm("func_800200C0");
    f32 func_800200F4() asm("func_800200F4");
    f32 func_80020104() asm("func_80020104");
    f32 func_80020130() asm("func_80020130");
    void func_8002013C(f32 v) asm("func_8002013C");
    void func_80020144(f32 v) asm("func_80020144");
    f32 func_8002014C() asm("func_8002014C");
    f32 func_80020178() asm("func_80020178");
    void func_80020184(f32 v) asm("func_80020184");
    f32 func_8002018C() asm("func_8002018C");
    f32 func_80020198() asm("func_80020198");
    s32 func_800201A4() asm("func_800201A4");
    u16 func_800201C4() asm("func_800201C4");
    u16 func_800201F0() asm("func_800201F0");
    void func_800201FC(u16 anim, s32 loop) asm("func_800201FC");
    void func_80020234() asm("func_80020234");
    void func_8002024C() asm("func_8002024C");
    void func_80020260() asm("func_80020260");
    void func_80020278() asm("func_80020278");
    void func_8002028C() asm("func_8002028C");
    void func_800202A4() asm("func_800202A4");
    s32 func_800202B8() asm("func_800202B8");
    s32 func_800202E0() asm("func_800202E0");
    s32 func_800202F0() asm("func_800202F0");
    s32 func_80020300() asm("func_80020300");
    s32 func_80020310() asm("func_80020310");
    s32 func_80020320() asm("func_80020320");
    void func_80020330(f32 frame) asm("func_80020330");
    void func_8002036C(f32 t) asm("func_8002036C");
    void func_800203A0(f32 frame) asm("func_800203A0");
    void func_800203DC(f32 t) asm("func_800203DC");
};
SIZE_ASSERT(Unk_80001820, 0xD0);

#endif
