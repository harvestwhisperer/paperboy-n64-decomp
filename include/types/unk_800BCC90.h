#ifndef TYPES_UNK_800BCC90_H
#define TYPES_UNK_800BCC90_H

#include "common.h"
#include "types/vector.h"

class GolFileParser;
struct FrustumData;

// The leaf part of an Unk_800BCC90 node (from its offset 4): what the culling functions link
// into a front-to-back list (render code reads it as Unk_8011DC28_Node, types/render/
// gol_render_device.h).
struct Unk_800BCC90_Leaf {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ Unk_800BCC90_Leaf* next;
    /* 0x10 */ Unk_800BCC90_Leaf* prev;
    /* 0x14 */ s16 visStart; // first entry of the leaf's visible-leaf list (Unk_800BCC90::visList)
    /* 0x16 */ s16 visCount;
    /* 0x18 */ s16 bound;    // index into Unk_800BCC90::bounds, -1: none
    /* 0x1A */ u16 clip;     // 0: wholly inside the frustum
};

// A tree node: a split plane with two children, or a leaf.
struct Unk_800BCC90_Node {
    /* 0x00 */ u16 type;   // 0 split, 1 leaf
    /* 0x02 */ u16 parent; // 0xFFFF: none (the root)
    union {
        struct {
            /* 0x04 */ f32 nx;
            /* 0x08 */ f32 ny;
            /* 0x0C */ f32 nz;
            /* 0x10 */ f32 d;
            /* 0x14 */ s32 frontMark; // the pass that visited the front side
            /* 0x18 */ s32 backMark;
            /* 0x1C */ u16 front;     // child node indices, 0xFFFF: none
            /* 0x1E */ u16 back;
        } split;
        Unk_800BCC90_Leaf leaf;
    };
};

// A leaf's bounding box for func_800292D0 (the frustum test): six floats.
struct Unk_800BCC90_Bound {
    /* 0x00 */ f32 v[6];
};

// A BSP tree of the scene (".bdb", text or binary), read by vfunc2: nodes (token 0x27), leaf
// bounds (0x2A) and visible-leaf lists (0x2B). The culling functions find the leaf a point is
// in, then walk the tree from it and link the leaves on the wanted side of each plane into a
// list, front to back (first/last).
class Unk_800BCC90 {
  public:
    /* 0x00 */ u32 nodeCount;
    /* 0x04 */ Unk_800BCC90_Node* nodes;
    /* 0x08 */ Unk_800BCC90_Node* root;
    /* 0x0C */ s32 pass;
    /* 0x10 */ s32 boundCount;
    /* 0x14 */ Unk_800BCC90_Bound* bounds;
    /* 0x18 */ s32 visCount;
    /* 0x1C */ u16* visList;
    /* 0x20 */ Unk_800BCC90_Leaf* first;
    /* 0x24 */ Unk_800BCC90_Leaf* last;
    /* 0x28 */ // vptr

    Unk_800BCC90() asm("__12Unk_800BCC90");
    virtual ~Unk_800BCC90();
    virtual void vfunc2(const char* path, s32 binary) asm("func_8011D6D0");
    virtual void vfunc3() asm("func_8011EE50");

    void func_8011D8B0(GolFileParser* file) asm("func_8011D8B0");
    void func_8011DAF0(GolFileParser* file) asm("func_8011DAF0");
    void func_8011DC28(FrustumData* frustum, Unk_800BCC90_Leaf** first, Unk_800BCC90_Leaf** last) asm("func_8011DC28");
    void func_8011E138(Vec3f* eye, Vec3f* point, Unk_800BCC90_Leaf** first, Unk_800BCC90_Leaf** last) asm("func_8011E138");
    void func_8011E3E0(Vec3f* eye, f32 radius, Unk_800BCC90_Leaf** first, Unk_800BCC90_Leaf** last) asm("func_8011E3E0");
    void func_8011E684(Vec3f* points, u32 count) asm("func_8011E684");
    void func_8011E974(Vec3f* points, u32 count, Unk_800BCC90_Leaf** first, Unk_800BCC90_Leaf** last) asm("func_8011E974");
    void func_8011EC74() asm("func_8011EC74");
    void func_8011ED0C(FrustumData* frustum, Unk_800BCC90_Node* leaf, Unk_800BCC90_Leaf** first, Unk_800BCC90_Leaf** last) asm("func_8011ED0C");
    void func_8011EEC4(GolFileParser* file) asm("func_8011EEC4");
    Unk_800BCC90_Leaf* func_8011F030() asm("func_8011F030");
    Unk_800BCC90_Leaf* func_8011F03C() asm("func_8011F03C");
    Unk_800BCC90_Node* func_8011F048(u32 index) asm("func_8011F048");
    u32 func_8011F058() asm("func_8011F058");
    s32 func_8011F064() asm("func_8011F064");
};
SIZE_ASSERT(Unk_800BCC90, 0x2C);

#endif
