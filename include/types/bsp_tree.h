#ifndef BSP_TREE_H
#define BSP_TREE_H

#include "common.h"
#include "types/vector.h"

class GolFileParser;
struct FrustumData;

// BspTree_Leaf::links
#define LEAF_NEXT 0
#define LEAF_PREV 1

// The leaf part of a BspTree node (from its offset 4): what the culling functions link
// into a front-to-back list (drawSortedModel
// walks it either way). `first` and `count` are the leaf's run of the model's command list.
struct BspTree_Leaf {
    /* 0x00 */ s32 first;
    /* 0x04 */ s32 count;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ BspTree_Leaf* links[2]; // LEAF_NEXT, LEAF_PREV
    /* 0x14 */ s16 visStart; // first entry of the leaf's visible-leaf list (BspTree::visList)
    /* 0x16 */ s16 visCount;
    /* 0x18 */ s16 bound;    // index into BspTree::bounds, -1: none
    /* 0x1A */ u16 clip;     // 0: wholly inside the frustum
};

// A tree node: a split plane with two children, or a leaf.
struct BspTree_Node {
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
        BspTree_Leaf leaf;
    };
};

// A leaf's bounding box for Frustum_TestBox (the frustum test): six floats.
struct BspTree_Bound {
    /* 0x00 */ f32 v[6];
};

// A BSP tree of the scene (".bdb", text or binary), read by load: nodes (token 0x27), leaf
// bounds (0x2A) and visible-leaf lists (0x2B). The culling functions find the leaf a point is
// in, then walk the tree from it and link the leaves on the wanted side of each plane into a
// list, front to back (first/last).
class BspTree {
  public:
    /* 0x00 */ u32 nodeCount;
    /* 0x04 */ BspTree_Node* nodes;
    /* 0x08 */ BspTree_Node* root;
    /* 0x0C */ s32 pass;
    /* 0x10 */ s32 boundCount;
    /* 0x14 */ BspTree_Bound* bounds;
    /* 0x18 */ s32 visCount;
    /* 0x1C */ u16* visList;
    /* 0x20 */ BspTree_Leaf* first;
    /* 0x24 */ BspTree_Leaf* last;
    /* 0x28 */ // vptr

    BspTree();
    virtual ~BspTree();
    virtual void load(const char* path, s32 binary);
    virtual void release();

    void readNodes(GolFileParser* file);
    void readBounds(GolFileParser* file);
    void cullFrustum(FrustumData* frustum, BspTree_Leaf** first, BspTree_Leaf** last);
    void cullToPoint(Vec3f* eye, Vec3f* point, BspTree_Leaf** first, BspTree_Leaf** last);
    void cullSphere(Vec3f* eye, f32 radius, BspTree_Leaf** first, BspTree_Leaf** last);
    void cullPoints(Vec3f* points, u32 count);
    void cullPointsTo(Vec3f* points, u32 count, BspTree_Leaf** first, BspTree_Leaf** last);
    void mirrorY();
    void cullFrustumVis(FrustumData* frustum, BspTree_Node* leaf, BspTree_Leaf** first, BspTree_Leaf** last);
    void readVisList(GolFileParser* file);
    BspTree_Leaf* getLast();
    BspTree_Leaf* getFirst();
    BspTree_Node* getNode(u32 index);
    u32 getNodeCount();
    s32 isLoaded();
};
SIZE_ASSERT(BspTree, 0x2C);

#endif
