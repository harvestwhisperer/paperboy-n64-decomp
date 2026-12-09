#include "common.h"
#include "types/bsp_tree.h"

// Emitted after the vtables and the parser's local destructor, in reverse order of definition.
inline s32 BspTree::isLoaded() {
    return nodes != NULL;
}

inline u32 BspTree::getNodeCount() {
    return nodeCount;
}

inline BspTree_Node* BspTree::getNode(u32 index) {
    return &nodes[index];
}

inline BspTree_Leaf* BspTree::getFirst() {
    return first;
}

inline BspTree_Leaf* BspTree::getLast() {
    return last;
}

#include "types/gol_camera_base.h"
#include "types/gol_bin_parser.h"
#include "types/gol_file_parser.h"
#include "types/gol_text_parser.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"
#include "src/main/gdb_vertex_array.h"
#include "src/seg2/bsp_tree.h"
#include "ids/tokens/bdb.h"

#define NONE 0xFFFF

static inline f32 plane_dot(BspTree_Node* n, f32* p) {
    return n->split.nx * p[0] + n->split.ny * p[1] + n->split.nz * p[2];
}

void BspTree::load(const char* path, s32 binary) {
    GolFileParser* file;
    u32 token;

    if (nodes != NULL) {
        release();
    }
    if (binary) {
        file = new GolBinParser();
        if (file == NULL) {
            __assert("", 0, 0, 0);
        }
        file->setExtension(".bdb");
    } else {
        file = new GolTrackTextParser();
        if (file == NULL) {
            __assert("", 0, 0, 0);
        }
    }
    file->selectDriver(path);
    while ((token = file->nextToken()) != 0) {
        switch (token) {
            case BDB_Nodes:
                readNodes(file);
                break;
            case BDB_LeafBounds:
                readBounds(file);
                break;
            case BDB_VisibleLeaves:
                readVisList(file);
                break;
            default:
                file->parseError(0);
                break;
        }
    }
    file->close();
    delete file;
}

void BspTree::readNodes(GolFileParser* file) {
    u32 i;

    nodeCount = file->beginArray();
    Heap_PushId(gBspTreeHeapId);
    nodes = new BspTree_Node[nodeCount];
    root = nodes;
    Heap_PopId();
    if (nodes == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < nodeCount; i++) {
        s32 token = file->nextToken();
        BspTree_Node* n = &nodes[i];
        if (token == BDB_Split) {
            n->type = 0;
            n->split.frontMark = 0;
            n->split.backMark = 0;
            if (file->readInt() < 0) {
                n->parent = NONE;
                root = n;
            } else {
                {
                s32 v = file->intValue;
                n->parent = v;
            }
            }
            if (file->readInt() < 0) {
                n->split.front = NONE;
            } else {
                {
                s32 v = file->intValue;
                n->split.front = v;
            }
            }
            if (file->readInt() < 0) {
                n->split.back = NONE;
                if (n->split.front == NONE) {
                    file->parseError(0x11);
                }
            } else {
                {
                s32 v = file->intValue;
                n->split.back = v;
            }
            }
            n->split.nx = file->readFloat();
            n->split.ny = file->readFloat();
            n->split.nz = file->readFloat();
            n->split.d = file->readFloat();
        } else if (token == BDB_Leaf) {
            n->type = 1;
            if (file->readInt() < 0) {
                n->parent = NONE;
                root = n;
            } else {
                {
                s32 v = file->intValue;
                n->parent = v;
            }
            }
            n->leaf.first = file->readInt();
            n->leaf.count = file->readInt();
            n->leaf.bound = file->readInt();
            n->leaf.visStart = file->readInt();
            n->leaf.visCount = file->readInt();
        } else {
            file->parseError(0);
        }
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

void BspTree::readBounds(GolFileParser* file) {
    s32 i;

    boundCount = file->beginArray();
    Heap_PushId(gBspTreeHeapId);
    bounds = new BspTree_Bound[boundCount];
    Heap_PopId();
    if (bounds == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < boundCount; i++) {
        bounds[i].v[0] = file->readFloat();
        bounds[i].v[1] = file->readFloat();
        bounds[i].v[2] = file->readFloat();
        bounds[i].v[3] = file->readFloat();
        bounds[i].v[4] = file->readFloat();
        bounds[i].v[5] = file->readFloat();
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

#ifdef NON_MATCHING
// Whether any of the four near-plane corners lies in front of (back of) a split plane.
static inline s32 corners_in_front(BspTree_Node* n, FrustumData* frustum) {
    f32 neg = -n->split.d;
    if (!(plane_dot(n, frustum->near.nearCorners[0]) < neg)) {
        return TRUE;
    }
    if (!(plane_dot(n, frustum->near.nearCorners[3]) < neg)) {
        return TRUE;
    }
    if (!(plane_dot(n, frustum->near.nearCorners[1]) < neg)) {
        return TRUE;
    }
    return !(plane_dot(n, frustum->near.nearCorners[2]) < neg);
}

static inline s32 corners_behind(BspTree_Node* n, FrustumData* frustum) {
    f32 neg = -n->split.d;
    if (!(neg < plane_dot(n, frustum->near.nearCorners[0]))) {
        return TRUE;
    }
    if (!(neg < plane_dot(n, frustum->near.nearCorners[3]))) {
        return TRUE;
    }
    if (!(neg < plane_dot(n, frustum->near.nearCorners[1]))) {
        return TRUE;
    }
    return !(neg < plane_dot(n, frustum->near.nearCorners[2]));
}

void BspTree::cullFrustum(FrustumData* frustum, BspTree_Leaf** firstOut, BspTree_Leaf** lastOut) {  // differs: draft from the control flow, unverified
    s32 cur;
    BspTree_Node* n;
    BspTree_Node* head;
    BspTree_Node* tail;
    u16 child;

    cur = ++pass;
    n = root;
    while (n->type == 0) {
        if (plane_dot(n, frustum->near.header) + n->split.d < 0.0f && n->split.back != NONE) {
            n->split.backMark = cur;
            child = n->split.back;
        } else if (n->split.front == NONE) {
            n->split.backMark = cur;
            child = n->split.back;
        } else {
            n->split.frontMark = cur;
            child = n->split.front;
        }
        n = &nodes[child];
    }
    n->leaf.clip = 1;
    n->leaf.prev = NULL;
    n->leaf.next = NULL;
    if (n->parent == NONE) {
        last = first = &n->leaf;
        *lastOut = *firstOut = &n->leaf;
        return;
    }
    if (visList != NULL) {
        cullFrustumVis(frustum, n, firstOut, lastOut);
        first = *firstOut;
        last = *lastOut;
        return;
    }
    head = tail = n;
    n = &nodes[tail->parent];
    for (;;) {
        if (n->split.frontMark != cur) {
            if (n->split.backMark != cur) {
                if (plane_dot(n, frustum->near.header) < -n->split.d) {
                    n->split.backMark = cur;
                    child = n->split.back;
                } else {
                    n->split.frontMark = cur;
                    child = n->split.front;
                }
                if (child == NONE) {
                    continue;
                }
            } else {
                n->split.frontMark = n->split.backMark;
                if (n->split.front == NONE || !corners_in_front(n, frustum)) {
                    continue;
                }
                child = n->split.front;
            }
        } else if (n->split.backMark != n->split.frontMark) {
            n->split.backMark = n->split.frontMark;
            if (n->split.back == NONE || !corners_behind(n, frustum)) {
                continue;
            }
            child = n->split.back;
        } else {
            if (n->parent == NONE) {
                break;
            }
            n = &nodes[n->parent];
            continue;
        }
        n = &nodes[child];
        if (n->type != 0) {
            BspTree_Leaf* leaf = &n->leaf;
            leaf->clip = 1;
            if (leaf->bound >= 0) {
                s32 result = Frustum_TestBox(frustum, bounds[leaf->bound].v);
                if (result == 0) {
                    n = &nodes[n->parent];
                    continue;
                }
                if (result == 2) {
                    leaf->clip = 0;
                }
            }
            tail->leaf.next = leaf;
            leaf->prev = &tail->leaf;
            leaf->next = NULL;
            tail = n;
            n = &nodes[tail->parent];
        }
    }
    first = &head->leaf;
    *firstOut = first;
    last = &tail->leaf;
    *lastOut = last;
}

void BspTree::cullToPoint(Vec3f* eye, Vec3f* point, BspTree_Leaf** firstOut, BspTree_Leaf** lastOut) {  // differs: draft from the control flow, unverified
    s32 cur;
    BspTree_Node* n;
    BspTree_Node* head;
    BspTree_Node* tail;
    u16 child;

    cur = ++pass;
    n = root;
    while (n->type == 0) {
        if (plane_dot(n, &eye->x) + n->split.d < 0.0f && n->split.back != NONE) {
            n->split.backMark = cur;
            child = n->split.back;
        } else if (n->split.front == NONE) {
            n->split.backMark = cur;
            child = n->split.back;
        } else {
            n->split.frontMark = cur;
            child = n->split.front;
        }
        n = &nodes[child];
    }
    n->leaf.prev = NULL;
    n->leaf.next = NULL;
    if (n->parent == NONE) {
        *lastOut = *firstOut = &n->leaf;
        return;
    }
    head = tail = n;
    n = &nodes[tail->parent];
    for (;;) {
        if (n->split.frontMark != cur) {
            if (n->split.backMark != cur) {
                if (plane_dot(n, &eye->x) < -n->split.d) {
                    n->split.backMark = cur;
                    child = n->split.back;
                } else {
                    n->split.frontMark = cur;
                    child = n->split.front;
                }
                if (child == NONE) {
                    continue;
                }
            } else {
                n->split.frontMark = n->split.backMark;
                if (n->split.front == NONE || plane_dot(n, &point->x) < -n->split.d) {
                    continue;
                }
                child = n->split.front;
            }
        } else if (n->split.backMark != n->split.frontMark) {
            n->split.backMark = n->split.frontMark;
            if (n->split.back == NONE || -n->split.d < plane_dot(n, &point->x)) {
                continue;
            }
            child = n->split.back;
        } else {
            if (n->parent == NONE) {
                break;
            }
            n = &nodes[n->parent];
            continue;
        }
        n = &nodes[child];
        if (n->type != 0) {
            tail->leaf.next = &n->leaf;
            n->leaf.prev = &tail->leaf;
            n->leaf.next = NULL;
            tail = n;
            n = &nodes[tail->parent];
        }
    }
    *firstOut = &head->leaf;
    *lastOut = &tail->leaf;
}

void BspTree::cullSphere(Vec3f* eye, f32 radius, BspTree_Leaf** firstOut, BspTree_Leaf** lastOut) {  // differs: draft from the control flow, unverified
    s32 cur;
    BspTree_Node* n;
    BspTree_Node* head;
    BspTree_Node* tail;
    u16 child;
    f32 dist;

    cur = ++pass;
    n = root;
    while (n->type == 0) {
        dist = plane_dot(n, &eye->x) + n->split.d;
        if (dist < 0.0f && n->split.back != NONE) {
            if (dist <= -radius) {
                n->split.frontMark = cur;
            }
            n->split.backMark = cur;
            child = n->split.back;
        } else if (n->split.front == NONE) {
            n->split.backMark = cur;
            child = n->split.back;
        } else {
            if (radius <= dist) {
                n->split.backMark = cur;
            }
            n->split.frontMark = cur;
            child = n->split.front;
        }
        n = &nodes[child];
    }
    n->leaf.prev = NULL;
    n->leaf.next = NULL;
    if (n->parent == NONE) {
        last = first = &n->leaf;
        *lastOut = *firstOut = &n->leaf;
        return;
    }
    head = tail = n;
    n = &nodes[tail->parent];
    for (;;) {
        if (n->split.frontMark != cur) {
            if (n->split.backMark != cur) {
                dist = plane_dot(n, &eye->x) + n->split.d;
                if (dist <= -radius) {
                    n->split.frontMark = cur;
                    n->split.backMark = cur;
                    child = n->split.back;
                } else if (radius <= dist) {
                    n->split.frontMark = cur;
                    n->split.backMark = cur;
                    child = n->split.front;
                } else if (dist < 0.0f) {
                    n->split.backMark = cur;
                    child = n->split.back;
                } else {
                    n->split.frontMark = cur;
                    child = n->split.front;
                }
            } else {
                n->split.frontMark = n->split.backMark;
                child = n->split.front;
            }
        } else if (n->split.backMark != n->split.frontMark) {
            n->split.backMark = n->split.frontMark;
            child = n->split.back;
        } else {
            if (n->parent == NONE) {
                break;
            }
            n = &nodes[n->parent];
            continue;
        }
        if (child == NONE) {
            continue;
        }
        n = &nodes[child];
        if (n->type != 0) {
            tail->leaf.next = &n->leaf;
            n->leaf.prev = &tail->leaf;
            n->leaf.next = NULL;
            tail = n;
            n = &nodes[tail->parent];
        }
    }
    first = &head->leaf;
    *firstOut = first;
    last = &tail->leaf;
    *lastOut = last;
}

// Whether any of points[1..count-1] lies in front of (behind) a split plane.
static inline s32 points_in_front(BspTree_Node* n, Vec3f* points, u32 count) {
    u32 i;
    for (i = 1; i < count; i++) {
        if (-n->split.d < plane_dot(n, &points[i].x)) {
            return TRUE;
        }
    }
    return FALSE;
}

static inline s32 points_behind(BspTree_Node* n, Vec3f* points, u32 count) {
    u32 i;
    for (i = 1; i < count; i++) {
        if (plane_dot(n, &points[i].x) < -n->split.d) {
            return TRUE;
        }
    }
    return FALSE;
}

void BspTree::cullPoints(Vec3f* points, u32 count) {  // differs: draft from the control flow, unverified
    s32 cur;
    BspTree_Node* n;
    BspTree_Node* head;
    BspTree_Node* tail;
    u16 child;

    cur = ++pass;
    n = root;
    while (n->type == 0) {
        if (plane_dot(n, &points[0].x) + n->split.d < 0.0f && n->split.back != NONE) {
            n->split.backMark = cur;
            child = n->split.back;
        } else if (n->split.front == NONE) {
            n->split.backMark = cur;
            child = n->split.back;
        } else {
            n->split.frontMark = cur;
            child = n->split.front;
        }
        n = &nodes[child];
    }
    n->leaf.prev = NULL;
    n->leaf.next = NULL;
    if (n->parent == NONE) {
        last = first = &n->leaf;
        return;
    }
    head = tail = n;
    n = &nodes[tail->parent];
    for (;;) {
        if (n->split.frontMark != cur) {
            if (n->split.backMark != cur) {
                if (plane_dot(n, &points[0].x) < -n->split.d) {
                    n->split.backMark = cur;
                    child = n->split.back;
                } else {
                    n->split.frontMark = cur;
                    child = n->split.front;
                }
                if (child == NONE) {
                    continue;
                }
            } else {
                n->split.frontMark = n->split.backMark;
                if (n->split.front == NONE || !points_in_front(n, points, count)) {
                    continue;
                }
                child = n->split.front;
            }
        } else if (n->split.backMark != n->split.frontMark) {
            n->split.backMark = n->split.frontMark;
            if (n->split.back == NONE || !points_behind(n, points, count)) {
                continue;
            }
            child = n->split.back;
        } else {
            if (n->parent == NONE) {
                break;
            }
            n = &nodes[n->parent];
            continue;
        }
        n = &nodes[child];
        if (n->type != 0) {
            tail->leaf.next = &n->leaf;
            n->leaf.prev = &tail->leaf;
            n->leaf.next = NULL;
            tail = n;
            n = &nodes[tail->parent];
        }
    }
    first = &head->leaf;
    last = &tail->leaf;
}

void BspTree::cullPointsTo(Vec3f* points, u32 count, BspTree_Leaf** firstOut, BspTree_Leaf** lastOut) {  // differs: draft from the control flow, unverified
    s32 cur;
    BspTree_Node* n;
    BspTree_Node* head;
    BspTree_Node* tail;
    u16 child;

    cur = ++pass;
    n = root;
    while (n->type == 0) {
        if (plane_dot(n, &points[0].x) + n->split.d < 0.0f && n->split.back != NONE) {
            n->split.backMark = cur;
            child = n->split.back;
        } else if (n->split.front == NONE) {
            n->split.backMark = cur;
            child = n->split.back;
        } else {
            n->split.frontMark = cur;
            child = n->split.front;
        }
        n = &nodes[child];
    }
    n->leaf.prev = NULL;
    n->leaf.next = NULL;
    if (n->parent == NONE) {
        *lastOut = *firstOut = &n->leaf;
        return;
    }
    head = tail = n;
    n = &nodes[tail->parent];
    for (;;) {
        if (n->split.frontMark != cur) {
            if (n->split.backMark != cur) {
                if (plane_dot(n, &points[0].x) < -n->split.d) {
                    n->split.backMark = cur;
                    child = n->split.back;
                } else {
                    n->split.frontMark = cur;
                    child = n->split.front;
                }
                if (child == NONE) {
                    continue;
                }
            } else {
                n->split.frontMark = n->split.backMark;
                if (n->split.front == NONE || !points_in_front(n, points, count)) {
                    continue;
                }
                child = n->split.front;
            }
        } else if (n->split.backMark != n->split.frontMark) {
            n->split.backMark = n->split.frontMark;
            if (n->split.back == NONE || !points_behind(n, points, count)) {
                continue;
            }
            child = n->split.back;
        } else {
            if (n->parent == NONE) {
                break;
            }
            n = &nodes[n->parent];
            continue;
        }
        n = &nodes[child];
        if (n->type != 0) {
            tail->leaf.next = &n->leaf;
            n->leaf.prev = &tail->leaf;
            n->leaf.next = NULL;
            tail = n;
            n = &nodes[tail->parent];
        }
    }
    *firstOut = &head->leaf;
    *lastOut = &tail->leaf;
}
#else
INCLUDE_ASM("src/seg2/bsp_tree", cullFrustum__7BspTreeP11FrustumDataPP12BspTree_LeafT2);

INCLUDE_ASM("src/seg2/bsp_tree", cullToPoint__7BspTreeP5Vec3fT1PP12BspTree_LeafT3);

INCLUDE_ASM("src/seg2/bsp_tree", cullSphere__7BspTreeP5Vec3ffPP12BspTree_LeafT3);

INCLUDE_ASM("src/seg2/bsp_tree", cullPoints__7BspTreeP5Vec3fUl);

INCLUDE_ASM("src/seg2/bsp_tree", cullPointsTo__7BspTreeP5Vec3fUlPP12BspTree_LeafT3);
#endif

void BspTree_SetHeapId(s32 heapId) {
    gBspTreeHeapId = heapId;
}

void BspTree::mirrorY() {
    u32 i;
    s32 j;

    for (i = 0; i < nodeCount; i++) {
        if (nodes[i].type == 0) {
            nodes[i].split.ny = -nodes[i].split.ny;
        }
    }
    for (j = 0; j < boundCount; j++) {
        bounds[j].v[1] = -bounds[j].v[1];
        bounds[j].v[4] = -bounds[j].v[4];
    }
}

#ifdef NON_MATCHING
void BspTree::cullFrustumVis(FrustumData* frustum, BspTree_Node* node, BspTree_Leaf** firstOut, BspTree_Leaf** lastOut) {  // differs: the ROM copies the list pointer once more before the loop
    BspTree_Leaf* cam = &node->leaf;
    BspTree_Node* tail;
    BspTree_Node* n;
    BspTree_Leaf* leaf;
    u16* vis;
    s32 i;
    s32 result;

    cam->next = NULL;
    cam->prev = NULL;
    if (cam->visStart < 0 || cam->visCount == 0) {
        *lastOut = cam;
        *firstOut = cam;
        return;
    }
    tail = node;
    vis = &visList[cam->visStart];
    for (i = 0; i < cam->visCount; i++, vis++) {
        n = &nodes[*vis];
        leaf = &n->leaf;
        leaf->clip = 1;
        if (leaf->bound >= 0) {
            result = Frustum_TestBox(frustum, bounds[leaf->bound].v);
            if (result == 0) {
                continue;
            }
            if (result == 2) {
                leaf->clip = 0;
            }
        }
        tail->leaf.next = leaf;
        leaf->prev = &tail->leaf;
        leaf->next = NULL;
        tail = n;
    }
    *firstOut = cam;
    *lastOut = &tail->leaf;
}
#else
INCLUDE_ASM("src/seg2/bsp_tree", cullFrustumVis__7BspTreeP11FrustumDataP12BspTree_NodePP12BspTree_LeafT3);
#endif

void BspTree::release() {
    nodeCount = 0;
    pass = 0;
    if (nodes != NULL) {
        delete[] nodes;
        nodes = NULL;
    }
    boundCount = 0;
    if (bounds != NULL) {
        delete[] bounds;
        bounds = NULL;
    }
    visCount = 0;
    if (visList != NULL) {
        delete[] visList;
        visList = NULL;
    }
    first = NULL;
    last = NULL;
}

void BspTree::readVisList(GolFileParser* file) {
    s32 i;

    visCount = file->beginArray();
    Heap_PushId(gBspTreeHeapId);
    visList = new u16[visCount];
    Heap_PopId();
    if (visList == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < visCount; i++) {
        visList[i] = file->readInt();
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

BspTree::~BspTree() {
    release();
}

BspTree::BspTree() {
    nodeCount = 0;
    nodes = NULL;
    root = NULL;
    pass = 0;
    boundCount = 0;
    bounds = NULL;
    visCount = 0;
    visList = NULL;
    first = NULL;
    last = NULL;
}
