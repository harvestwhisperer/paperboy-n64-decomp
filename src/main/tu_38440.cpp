#include "common.h"
#include "src/main/tu_7FE0.h"
#include "types/scene/unk_80003140.h"
#include "src/main/tu_38440.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_E2C0.h"

INCLUDE_RODATA("src/main/tu_38440", D_80003130);

#ifdef NON_MATCHING
// Recomputes every node's world matrix (parentless nodes hang off `root`) and writes it out as
// an RSP matrix, one per node.
void Unk_80003140::func_80037840(Mat4f* root, Mtx* out) {  // differs: the ROM keeps &node->local/&node->world as induction pointers and tests the parent the other way
    GolTransform* node;
    GolTransform* end = this->nodes + this->unk10;

    for (node = this->nodes; node < end; node++, out++) {
        s32 i, j;
        s32 e1, e2;
        s32* ai;
        s32* af;

        func_8000DAC4(node->local.m,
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
INCLUDE_ASM("src/main/tu_38440", func_80037840);
#endif

#ifdef NON_MATCHING
// Like func_80037840, but the hierarchy is built without the root, each node's translation is
// scaled by `scale`, and only then is the root applied.
void Unk_80003140::func_800379A0(Mat4f* root, Mtx* out, f32 scale) {  // differs: unverified draft
    GolTransform* node;
    GolTransform* end = this->nodes + this->unk10;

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
            func_8000DAC4(node->local.m, ((GolTransform*)node->parent)->world.m,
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
        func_8000DAC4(m.m, root->m, node->world.m);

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
INCLUDE_ASM("src/main/tu_38440", func_800379A0);
#endif

void func_80037C08(s32 heapId) {
    D_80072C70 = heapId;
}

s32 Unk_80003140::vfunc8(GolTransform* node) {
    return node - this->nodes;
}

void Unk_80003140::vfunc12() {
}

void Unk_80003140::vfunc11(s32 index, f32* out) {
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
void Unk_80003140::vfunc10(Mat4f* root) {  // differs: the parentless arm is laid out last
    u32 i;

    for (i = 0; i < (u32)this->unk10; i++) {
        GolTransform* node = &this->nodes[i];

        func_8000DAC4(node->local.m,
                      node->parent == NULL ? root->m : ((GolTransform*)node->parent)->world.m,
                      node->world.m);
    }
}
#else
INCLUDE_ASM("src/main/tu_38440", func_80037CCC);
#endif

#ifndef NON_MATCHING  // the drafts of the constructor/destructor below emit the vtable
INCLUDE_RODATA("src/main/tu_38440", _vt.12Unk_80003140);
#endif

// Sets the root from a 4x3 matrix (identity when NULL) and updates every node.
void Unk_80003140::vfunc9(f32* root) {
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
    this->vfunc10(&m);
}

GolTransform* Unk_80003140::vfunc7(s32 index) {
    return &this->nodes[index];
}

#ifdef NON_MATCHING
void Unk_80003140::vfunc4() {  // differs: reads D_80003130 ("") as a literal emitted at its place
    func_8004B3BC(D_80072C70);
    this->nodes = new GolTransform[this->unk10];
    func_8004B390();
    if (this->nodes == NULL) {
        __assert("", 0, 0, 0);
    }
}
#else
INCLUDE_ASM("src/main/tu_38440", func_80037E54);
#endif

void Unk_80003140::vfunc3() {
    if (this->nodes != NULL) {
        delete[] this->nodes;
        this->nodes = NULL;
    }
    this->Unk_800BD420::vfunc3();
}

#ifdef NON_MATCHING
// differs: compiled, the destructor is the key function and the vtable is emitted after it
Unk_80003140::~Unk_80003140() {
    this->vfunc3();
}

Unk_80003140::Unk_80003140() {
    this->nodes = NULL;
}
#else
INCLUDE_ASM("src/main/tu_38440", _._12Unk_80003140);

INCLUDE_ASM("src/main/tu_38440", __12Unk_80003140);
#endif

GolTransform* Unk_80003140::func_80037FC4() {
    return this->nodes;
}
