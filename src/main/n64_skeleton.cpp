#include "common.h"
#include "src/main/pak_note_name.h"
#include "types/scene/n64_skeleton.h"
#include "src/main/n64_skeleton.h"
#include "src/main/heap_pool_global.h"
#include "src/main/math.h"

// Built -O3 (Makefile O3_SRCS): the functions small enough to inline are deferred to the end of the
// TU and emitted in reverse order of definition; buildBoneMatrices and buildScaledBoneMatrices come
// out in place. So the source order of the small ones is the reverse of the ROM's.

// The heap of the node arrays.
s32 gSkeletonHeapId = -1;

// libultra's guMtxF2L on a node's world matrix: float matrix to the RSP's fixed-point Mtx.
static inline void Transform_worldToMtx(GolTransform* node, Mtx* m) {
    s32 i;
    s32 j;
    s32* ai = (s32*)&m->m[0][0];
    s32* af = (s32*)&m->m[2][0];
    i = 0;
    do {
        j = 0;
        do {
            s32 e1 = FTOFIX32(node->world.m[i][j * 2]);
            s32 e2 = FTOFIX32(node->world.m[i][j * 2 + 1]);
            *(ai++) = (e1 & 0xFFFF0000) | ((e2 >> 16) & 0xFFFF);
            *(af++) = ((e1 << 16) & 0xFFFF0000) | (e2 & 0xFFFF);
            j++;
        } while (j < 2);
        i++;
    } while (i < 4);
}

// The node a node hangs off, NULL for a root.
static inline GolTransform* Transform_parent(GolTransform* node) {
    return (GolTransform*)node->parent;
}

// Recomputes a node's world matrix: its own times its parent's, or times `root` without one.
static inline void Transform_update(GolTransform* node, Mat4f* root) {
    if (Transform_parent(node) == NULL) {
        mat4_mul_affine(node->local.m, root->m, node->world.m);
    } else {
        mat4_mul_affine(node->local.m, Transform_parent(node)->world.m, node->world.m);
    }
}

// Copies the rotation and translation of a matrix (all but its last column).
static inline void Mat4f_copyAffine(Mat4f* dst, Mat4f* src) {
    dst->m[0][0] = src->m[0][0];
    dst->m[0][1] = src->m[0][1];
    dst->m[0][2] = src->m[0][2];
    dst->m[1][0] = src->m[1][0];
    dst->m[1][1] = src->m[1][1];
    dst->m[1][2] = src->m[1][2];
    dst->m[2][0] = src->m[2][0];
    dst->m[2][1] = src->m[2][1];
    dst->m[2][2] = src->m[2][2];
    dst->m[3][0] = src->m[3][0];
    dst->m[3][1] = src->m[3][1];
    dst->m[3][2] = src->m[3][2];
}

GolTransform* N64Skeleton::getNodes() {
    return this->nodes;
}

N64Skeleton::N64Skeleton() {
    this->nodes = NULL;
}

N64Skeleton::~N64Skeleton() {
    this->clear();
}

void N64Skeleton::clear() {
    if (this->nodes != NULL) {
        delete[] this->nodes;
        this->nodes = NULL;
    }
    this->GolSkeletonBase::clear();
}

void N64Skeleton::allocTransforms() {
    Heap_PushId(gSkeletonHeapId);
    this->nodes = new GolTransform[this->count];
    Heap_PopId();
    if (this->nodes == NULL) {
        __assert("", 0, 0, 0);
    }
}

GolTransform* N64Skeleton::getTransform(s32 index) {
    return &this->nodes[index];
}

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

// Recomputes every node's world matrix; parentless nodes hang off `root`.
void N64Skeleton::pose(Mat4f* root) {
    for (u32 i = 0; i < this->count; i++) {
        Transform_update(&this->nodes[i], root);
    }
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

void N64Skeleton::vfunc12() {
}

s32 N64Skeleton::indexOf(GolTransform* node) {
    return node - this->nodes;
}

void N64Skeleton_SetHeapId(s32 heapId) {
    gSkeletonHeapId = heapId;
}

// Recomputes every node's world matrix (parentless nodes hang off `root`) and writes it out as
// an RSP matrix, one per node.
void N64Skeleton::buildBoneMatrices(Mat4f* root, Mtx* out) {
    GolTransform* node = this->getNodes();
    GolTransform* end = node + this->count;

    while (node < end) {
        Transform_update(node, root);
        Transform_worldToMtx(node, out);
        node++;
        out++;
    }
}

// Like buildBoneMatrices, but the hierarchy is built without the root, each node's translation is
// scaled by `scale`, and only then is the root applied.
void N64Skeleton::buildScaledBoneMatrices(Mat4f* root, Mtx* out, f32 scale) {
    GolTransform* node = this->getNodes();
    GolTransform* end = node + this->count;

    while (node < end) {
        if (Transform_parent(node) == NULL) {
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
            mat4_mul_affine(node->local.m, Transform_parent(node)->world.m, node->world.m);
        }
        node++;
    }

    node = this->nodes;
    while (node < end) {
        Mat4f m;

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
        Transform_worldToMtx(node, out);
        node++;
        out++;
    }
}
