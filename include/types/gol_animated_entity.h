#ifndef GOL_ANIMATED_ENTITY_H
#define GOL_ANIMATED_ENTITY_H

#include "common.h"
#include "types/scene/n64_skeleton.h"
#include "types/gol_model_entity.h"
#include "types/gol_camera_base.h"
#include "types/gol_name_table.h"
#include "types/cmb_model_part_data.h"
#include "types/cmb_model_part_track_data.h"
#include "types/gol_animation_table.h"

// GolModelEntity::flags bits of an animated entity.
#define ENTITY_PLAYING 0x10000
#define ENTITY_BLENDING 0x20000        // blending into blendAnim
#define ENTITY_LOOPING 0x40000         // animIndex loops
#define ENTITY_FINISHED 0x80000        // animIndex does not loop and has reached its last frame
#define ENTITY_QUEUED 0x100000         // blendAnim starts when animIndex ends (queueAnim)
#define ENTITY_200000 0x200000
#define ENTITY_NEXT_LOOPING 0x400000   // blendAnim loops
#define ENTITY_WRAPPED 0x2000000       // animIndex has looped in the last update

// An animated model entity: plays animation `animIndex` of an GolAnimationTable on a skeleton,
// optionally blending into a second animation (`blendAnim`, ENTITY_BLENDING).
struct GolAnimatedEntity : GolModelEntity {
    /* 0x84 */ N64Skeleton* skeleton[N_ANIM_SLOTS];
    /* 0x88 */ s32 posedFrame[N_ANIM_SLOTS];
    /* 0x8C */ GolAnimationTable* animSet[N_ANIM_SLOTS];
    /* 0x90 */ f32 time;
    /* 0x94 */ f32 speed;
    /* 0x98 */ u16 animIndex;
    /* 0x9C */ Vec3f animVel;
    /* 0xA8 */ s32 animAdvances;
    /* 0xAC */ f32 blendTime;
    /* 0xB0 */ f32 blendSpeed;
    /* 0xB4 */ u16 blendAnim;
    /* 0xB8 */ Vec3f blendVel;
    /* 0xC4 */ s32 blendAdvances;
    /* 0xC8 */ f32 blend;
    /* 0xCC */ f32 blendRate;

    void update(s32 dt);
    void testFrustum(FrustumData* frustum, GolWorldEntity_FrustumResult* result);
    void updateBounds(s32 index);
    void reset();
    GolSkeletonBase* getSkeleton(s32 index);
    void poseSkeleton(s32 index);

    void playAnim(s32 anim, s32 blendFrames, f32 startTime, s32 a4, s32 a5, s32 loop);
    void getEndRotation(s32 index, s32 part, s32 anim, f32* outRot);
    void getEndOffset(s32 index, s32 part, s32 anim, Vec3f* outPos);
    void getRotationAt(s32 index, s32 part, s32 anim, s32 frame, f32* outRot);
    void getOffsetAt(s32 index, s32 part, s32 anim, s32 frame, Vec3f* outPos);
    s32 isFinished();
    void setAnimAt(s32 anim, s32 startFrame);
    void setAnim(s32 anim);
    void attachSkeleton(N64Skeleton* skel, GolAnimationTable* set, f32 radius);
    void attachModelSkeleton(GolModelBase* model, N64Skeleton* skel, GolAnimationTable* set, f32 radius);
    void clearPosedFrames();
    void resetAnim();
    void setup(N64Skeleton* skel, GolAnimationTable* set, f32 radius);
    void setupWithModel(GolModelBase* model, N64Skeleton* skel, GolAnimationTable* set, f32 radius);
    GolAnimatedEntity();
    GolAnimationTable* getAnimTable(s32 index);
    s32 hasWrapped();
    f32 getCurrentFrame();
    f32 getFrame();
    f32 getCurrentTime();
    f32 getTime();
    void setBlendSpeed(f32 v);
    void setSpeed(f32 v);
    f32 getCurrentSpeed();
    f32 getSpeed();
    void setBlendRate(f32 v);
    f32 getBlendRate();
    f32 getBlend();
    s32 getNextAnim();
    u16 getCurrentAnim();
    u16 getAnim();
    void queueAnim(u16 anim, s32 loop);
    void func_80020234() asm("func_80020234");
    void func_8002024C() asm("func_8002024C");
    void clearLoop();
    void setLoop();
    void stopPlaying();
    void startPlaying();
    s32 isCurrentLooping();
    s32 isNextLooping();
    s32 isLooping();
    s32 isLoopSet();
    s32 isBlending();
    s32 isPlaying();
    void setBlendFrame(f32 frame);
    void setBlendTime(f32 t);
    void setFrameIndex(f32 frame);
    void setTime(f32 t);
};
SIZE_ASSERT(GolAnimatedEntity, 0xD0);

#endif
