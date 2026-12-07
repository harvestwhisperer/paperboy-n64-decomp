#include "common.h"
#include "src/main/pak_note_name.h"
#include "types/scene/n64_skeleton.h"
#include "src/main/n64_skeleton.h"
#include "src/main/heap_pool_global.h"
#include "src/main/math.h"

INCLUDE_RODATA("src/main/n64_skeleton", D_80003130);

#ifdef NON_MATCHING
// Recomputes every node's world matrix (parentless nodes hang off `root`) and writes it out as
// an RSP matrix, one per node.
void N64Skeleton::buildBoneMatrices(Mat4f* root, Mtx* out) {  // differs: the ROM keeps &node->local/&node->world as induction pointers and tests the parent the other way
    GolTransform* node;
    GolTransform* end = this->nodes + this->count;

    for (node = this->nodes; node < end; node++, out++) {
        s32 i, j;
        s32 e1, e2;
        s32* ai;
        s32* af;

        mat4_mul_affine(node->local.m,
                      node->parent == NULL ? root->m : ((GolTransform*)node->parent)->world.m,
                      node->world.m);

        ai = (s32*)&out->m[0][0];
        af = (s32*)&out->m[2][0];
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 2; j++) {
                e1 = (s32)(node->world.m[i][j * 2] * 65536.0f);
                e2 = (s32)(node->world.m[i][j * 2 + 1] * 65536.0f);
                *(ai++) = (e1 & 0xFFFF0000) | ((e2 >> 16) & 0xFFFF);
                *(af++) = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
            }
        }
    }
}
#else
INCLUDE_ASM("src/main/n64_skeleton", buildBoneMatrices__11N64SkeletonP5Mat4fP3Mtx);
#endif

#ifdef NON_MATCHING
// Like buildBoneMatrices, but the hierarchy is built without the root, each node's translation is
// scaled by `scale`, and only then is the root applied.
void N64Skeleton::buildScaledBoneMatrices(Mat4f* root, Mtx* out, f32 scale) {  // differs: unverified draft
    GolTransform* node;
    GolTransform* end = this->nodes + this->count;

    for (node = this->nodes; node < end; node++) {
        if (node->parent == NULL) {
            node->world.m[0][0] = node->local.m[0][0];
            node->world.m[0][1] = node->local.m[0][1];
            node->world.m[0][2] = node->local.m[0][2];
            node->world.m[1][0] = node->local.m[1][0];
            node->world.m[1][1] = node->local.m[1][1];
            node->world.m[1][2] = node->local.m[1][2];
            node->world.m[2][0] = node->local.m[2][0];
            node->world.m[2][1] = node->local.m[2][1];
            node->world.m[2][2] = node->local.m[2][2];
            node->world.m[3][0] = node->local.m[3][0];
            node->world.m[3][1] = node->local.m[3][1];
            node->world.m[3][2] = node->local.m[3][2];
        } else {
            mat4_mul_affine(node->local.m, ((GolTransform*)node->parent)->world.m,
                          node->world.m);
        }
    }

    for (node = this->nodes; node < end; node++, out++) {
        Mat4f m;
        s32 i, j;
        s32 e1, e2;
        s32* ai;
        s32* af;

        m.m[0][0] = node->world.m[0][0];
        m.m[0][1] = node->world.m[0][1];
        m.m[0][2] = node->world.m[0][2];
        m.m[1][0] = node->world.m[1][0];
        m.m[1][1] = node->world.m[1][1];
        m.m[1][2] = node->world.m[1][2];
        m.m[2][0] = node->world.m[2][0];
        m.m[2][1] = node->world.m[2][1];
        m.m[2][2] = node->world.m[2][2];
        m.m[3][0] = node->world.m[3][0] * scale;
        m.m[3][1] = node->world.m[3][1] * scale;
        m.m[3][2] = node->world.m[3][2] * scale;
        mat4_mul_affine(m.m, root->m, node->world.m);

        ai = (s32*)&out->m[0][0];
        af = (s32*)&out->m[2][0];
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 2; j++) {
                e1 = (s32)(node->world.m[i][j * 2] * 65536.0f);
                e2 = (s32)(node->world.m[i][j * 2 + 1] * 65536.0f);
                *(ai++) = (e1 & 0xFFFF0000) | ((e2 >> 16) & 0xFFFF);
                *(af++) = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
            }
        }
    }
}
#else
INCLUDE_ASM("src/main/n64_skeleton", buildScaledBoneMatrices__11N64SkeletonP5Mat4fP3Mtxf);
#endif

void N64Skeleton_SetHeapId(s32 heapId) {
    gSkeletonHeapId = heapId;
}

s32 N64Skeleton::indexOf(GolTransform* node) {
    return node - this->nodes;
}

void N64Skeleton::vfunc12() {
}

void N64Skeleton::getNodeMatrix(s32 index, f32* out) {
    GolTransform* node = &this->nodes[index];
    out[0] = node->world.m[0][0];
    out[1] = node->world.m[0][1];
    out[2] = node->world.m[0][2];
    out[3] = node->world.m[1][0];
    out[4] = node->world.m[1][1];
    out[5] = node->world.m[1][2];
    out[6] = node->world.m[2][0];
    out[7] = node->world.m[2][1];
    out[8] = node->world.m[2][2];
    out[9] = node->world.m[3][0];
    out[10] = node->world.m[3][1];
    out[11] = node->world.m[3][2];
}

#ifdef NON_MATCHING
// Recomputes every node's world matrix; parentless nodes hang off `root`.
void N64Skeleton::pose(Mat4f* root) {  // differs: the parentless arm is laid out last
    u32 i;

    for (i = 0; i < this->count; i++) {
        GolTransform* node = &this->nodes[i];

        mat4_mul_affine(node->local.m,
                      node->parent == NULL ? root->m : ((GolTransform*)node->parent)->world.m,
                      node->world.m);
    }
}
#else
INCLUDE_ASM("src/main/n64_skeleton", pose__11N64SkeletonP5Mat4f);
#endif

#ifndef NON_MATCHING  // the drafts of the constructor/destructor below emit the vtable
INCLUDE_RODATA("src/main/n64_skeleton", _vt.11N64Skeleton);
#endif

// Sets the root from a 4x3 matrix (identity when NULL) and updates every node.
void N64Skeleton::poseAffine(f32* root) {
    Mat4f m;

    if (root != NULL) {
        m.m[0][0] = root[0];
        m.m[0][1] = root[1];
        m.m[0][2] = root[2];
        m.m[1][0] = root[3];
        m.m[1][1] = root[4];
        m.m[1][2] = root[5];
        m.m[2][0] = root[6];
        m.m[2][1] = root[7];
        m.m[2][2] = root[8];
        m.m[3][0] = root[9];
        m.m[3][1] = root[10];
        m.m[3][2] = root[11];
    } else {
        m.m[0][1] = 0;
        m.m[0][2] = 0;
        m.m[1][0] = 0;
        m.m[1][2] = 0;
        m.m[2][0] = 0;
        m.m[2][1] = 0;
        m.m[3][0] = 0;
        m.m[3][1] = 0;
        m.m[3][2] = 0;
        m.m[0][0] = 1.0f;
        m.m[1][1] = 1.0f;
        m.m[2][2] = 1.0f;
    }
    m.m[0][3] = 0;
    m.m[1][3] = 0;
    m.m[2][3] = 0;
    m.m[3][3] = 1.0f;
    this->pose(&m);
}

GolTransform* N64Skeleton::getTransform(s32 index) {
    return &this->nodes[index];
}

#ifdef NON_MATCHING
void N64Skeleton::allocTransforms() {  // differs: reads D_80003130 ("") as a literal emitted at its place
    Heap_PushId(gSkeletonHeapId);
    this->nodes = new GolTransform[this->count];
    Heap_PopId();
    if (this->nodes == NULL) {
        __assert("", 0, 0, 0);
    }
}
#else
INCLUDE_ASM("src/main/n64_skeleton", allocTransforms__11N64Skeleton);
#endif

void N64Skeleton::clear() {
    if (this->nodes != NULL) {
        delete[] this->nodes;
        this->nodes = NULL;
    }
    this->GolSkeletonBase::clear();
}

N64Skeleton::~N64Skeleton() {
    this->clear();
}

N64Skeleton::N64Skeleton() {
    this->nodes = NULL;
}

GolTransform* N64Skeleton::getNodes() {
    return this->nodes;
}
