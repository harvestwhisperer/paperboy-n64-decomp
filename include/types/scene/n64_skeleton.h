#ifndef SCENE_UNK_80003140_H
#define SCENE_UNK_80003140_H
// The vtable is an INCLUDE_RODATA in n64_skeleton (its literals and vtable order is open): this keeps
// the compiler from emitting it where the destructor, the key function, is defined.
#pragma interface

#include "common.h"
#include <PR/mbi.h>
#include <PR/gbi.h>
#include "types/gol_name_table.h"
#include "types/camera/gol_transform.h"
#include "types/vector.h"
#include "types/gol_skeleton_base.h"

// A hierarchy of `count` GolTransform nodes (a skeleton): world matrices from a root matrix, and
// RSP matrices for drawing them.
class N64Skeleton : public GolSkeletonBase {
  public:
    /* 0x18 */ GolTransform* nodes;

    virtual ~N64Skeleton();
    N64Skeleton();
    void buildBoneMatrices(Mat4f* root, Mtx* out);
    void buildScaledBoneMatrices(Mat4f* root, Mtx* out, f32 scale);
    s32 indexOf(GolTransform* node);
    void vfunc12() asm("func_80037C4C");
    void getNodeMatrix(s32 index, f32* out);
    void pose(Mat4f* root);
    void poseAffine(f32* root);
    GolTransform* getTransform(s32 index);
    void allocTransforms();
    void clear();
    GolTransform* getNodes();
};
SIZE_ASSERT(N64Skeleton, 0x1C);

#endif
