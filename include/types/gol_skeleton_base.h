#ifndef GOL_SKELETON_BASE_H
#define GOL_SKELETON_BASE_H

#include "common.h"
#include "types/gol_name_table.h"
#include "types/camera/gol_transform.h"
#include "types/vector.h"

class GolFileParser;

// A skeleton database (".sdb", seg2 gol_skeleton_base): a GolNameTable of `count` named transforms that
// the subclass owns (vfunc4 allocates them, vfunc7 returns one), linked into a hierarchy.
// vfunc5 reads it from a text or binary file, vfunc6 copies another one; `frame` counts up
// (nextFrame, wrapping before -1).
class GolSkeletonBase : public GolNameTable {
  public:
    /* 0x0C */ s32 frame;  // pose stamp: GolAnimatedEntity poses a hierarchy once per frame
    /* 0x10 */ s32 count;  // the number of transforms
    /* 0x14 */ s32 unk14;

    GolSkeletonBase();
    virtual ~GolSkeletonBase();
    virtual void init(u32 size);
    virtual void clear();
    virtual void allocTransforms() = 0;
    virtual void load(const char* path, s32 binary);
    virtual void copyFrom(GolSkeletonBase* src);
    virtual GolTransform* getTransform(s32 index) = 0;
    virtual s32 indexOf(GolTransform* node);
    virtual void poseAffine(f32* root);
    virtual void pose(Mat4f* root);
    virtual void getNodeMatrix(s32 index, f32* out);
    virtual void vfunc12() asm("func_80124E68");

    void readBlock(GolFileParser* file);
    void mirrorY();
    void directionToRoot(s32 index, Vec3f* src, Vec3f* out);
    void pointToRoot(s32 index, Vec3f* src, Vec3f* out);
    void func_80125104(s32 v) asm("func_80125104");
    s32 func_8012510C() asm("func_8012510C");
    s32 getCount();
    GolTransform* findTransform(const char* name);
    s32 isLoaded();
    s32 nextFrame();
    s32 getFrame();
};
SIZE_ASSERT(GolSkeletonBase, 0x18);

#endif
