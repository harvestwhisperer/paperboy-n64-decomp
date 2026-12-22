#include "common.h"
#include "types/bsp_tree.h"

// Built -O3: the small functions come out at the end in reverse order. The accessors stand before the parser's
// header because the compiler's copy of its destructor comes out between them and the constructor.
s32 BspTree::isLoaded() {
    return nodes != NULL;
}

u32 BspTree::getNodeCount() {
    return nodeCount;
}

BspTree_Node* BspTree::getNode(u32 index) {
    return &nodes[index];
}

BspTree_Leaf* BspTree::getFirst() {
    return first;
}

BspTree_Leaf* BspTree::getLast() {
    return last;
}

#include "types/gol_camera_base.h"
#include "types/gol_bin_parser.h"
#include "types/gol_file_parser.h"
#include "types/gol_text_parser.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"
#include "src/main/frustum.h"
#include "src/seg2/bsp_tree.h"
#include "ids/tokens/bdb.h"

// The heap id the tree's arrays come from (-1: the default).
s32 gBspTreeHeapId = -1;

#define NONE 0xFFFF

// The plane's normal times p.
static inline f32 planeDot(BspTree_Node* n, Vec3f* p) {
    Vec3f* normal = (Vec3f*)&n->split.nx;
    return normal->x * p->x + normal->y * p->y + normal->z * p->z;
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

BspTree::~BspTree() {
    release();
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
                file->parseError(PARSEERR_SYNTAX);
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
                s32 v = file->intValue;
                n->parent = v;
            }
            if (file->readInt() < 0) {
                n->split.front = NONE;
            } else {
                s32 v = file->intValue;
                n->split.front = v;
            }
            if (file->readInt() < 0) {
                n->split.back = NONE;
                if (n->split.front == NONE) {
                    file->parseError(PARSEERR_UNSUPPORTED);
                }
            } else {
                s32 v = file->intValue;
                n->split.back = v;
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
                s32 v = file->intValue;
                n->parent = v;
            }
            n->leaf.first = file->readInt();
            n->leaf.count = file->readInt();
            n->leaf.bound = file->readInt();
            n->leaf.visStart = file->readInt();
            n->leaf.visCount = file->readInt();
        } else {
            file->parseError(PARSEERR_SYNTAX);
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

// Links the leaves the frustum can see into a list, front to back from the eye: down to the eye's leaf, then back up, into the
// other side of each split that a corner of the far plane reaches, and only leaves whose box the frustum touches. With
// visible-leaf lists, cullFrustumVis takes over from the eye's leaf.
void BspTree::cullFrustum(FrustumData* frustum, BspTree_Leaf** firstOut, BspTree_Leaf** lastOut) {
    Vec3f* eye = &frustum->far.eye;
    BspTree_Node* n;
    BspTree_Node* head;
    BspTree_Node* tail;
    f32 dist;

    n = root;
    pass++;
    while (n->type == 0) {
        dist = planeDot(n, eye) + n->split.d;
        if (dist < 0.0f && n->split.back != NONE) {
            n->split.backMark = pass;
            n = &nodes[n->split.back];
        } else if (n->split.front == NONE) {
            n->split.backMark = pass;
            n = &nodes[n->split.back];
        } else {
            n->split.frontMark = pass;
            n = &nodes[n->split.front];
        }
    }
    n->leaf.clip = 1;
    n->leaf.links[LEAF_PREV] = NULL;
    n->leaf.links[LEAF_NEXT] = NULL;
    if (n->parent == NONE) {
        *firstOut = *lastOut = first = last = &n->leaf;
        return;
    }
    if (visList != NULL) {
        cullFrustumVis(frustum, n, firstOut, lastOut);
        first = *firstOut;
        last = *lastOut;
        return;
    }
    tail = n;
    head = tail;
    n = &nodes[tail->parent];
    while (1) {
        if (n->split.frontMark != pass) {
            if (n->split.backMark != pass) {
                dist = planeDot(n, eye);
                if (dist < -n->split.d) {
                    n->split.backMark = pass;
                    if (n->split.back == NONE) {
                        continue;
                    }
                    n = &nodes[n->split.back];
                } else {
                    n->split.frontMark = pass;
                    if (n->split.front == NONE) {
                        continue;
                    }
                    n = &nodes[n->split.front];
                }
            } else {
                n->split.frontMark = pass;
                if (n->split.front == NONE) {
                    continue;
                }
                dist = planeDot(n, &eye[1]);
                if (dist < -n->split.d) {
                    dist = planeDot(n, &eye[4]);
                    if (dist < -n->split.d) {
                        dist = planeDot(n, &eye[2]);
                        if (dist < -n->split.d) {
                            dist = planeDot(n, &eye[3]);
                            if (dist < -n->split.d) {
                                continue;
                            }
                        }
                    }
                }
                n = &nodes[n->split.front];
            }
        } else if (n->split.backMark != pass) {
            n->split.backMark = pass;
            if (n->split.back == NONE) {
                continue;
            }
            dist = planeDot(n, &eye[1]);
            if (dist > -n->split.d) {
                dist = planeDot(n, &eye[4]);
                if (dist > -n->split.d) {
                    dist = planeDot(n, &eye[2]);
                    if (dist > -n->split.d) {
                        dist = planeDot(n, &eye[3]);
                        if (dist > -n->split.d) {
                            continue;
                        }
                    }
                }
            }
            n = &nodes[n->split.back];
        } else {
            if (n->parent == NONE) {
                break;
            }
            n = &nodes[n->parent];
            continue;
        }
        if (n->type != 0) {
            BspTree_Leaf* leaf = &n->leaf;
            leaf->clip = 1;
            if (leaf->bound >= 0) {
                s32 result = Frustum_TestBox(frustum, bounds[leaf->bound].v);
                if (result == FRUSTUM_OUTSIDE) {
                    n = &nodes[n->parent];
                    continue;
                }
                if (result == FRUSTUM_INSIDE) {
                    leaf->clip = 0;
                }
            }
            tail->leaf.links[LEAF_NEXT] = leaf;
            leaf->links[LEAF_PREV] = &tail->leaf;
            leaf->links[LEAF_NEXT] = NULL;
            tail = n;
            n = &nodes[tail->parent];
        }
    }
    *firstOut = first = &head->leaf;
    *lastOut = last = &tail->leaf;
}

// Links the leaves on the way from eye to point: the other side of a split only if point lies there.
void BspTree::cullToPoint(Vec3f* eye, Vec3f* point, BspTree_Leaf** firstOut, BspTree_Leaf** lastOut) {
    BspTree_Node* n;
    BspTree_Node* head;
    BspTree_Node* tail;
    f32 dist;

    n = root;
    pass++;
    while (n->type == 0) {
        dist = planeDot(n, eye) + n->split.d;
        if (dist < 0.0f && n->split.back != NONE) {
            n->split.backMark = pass;
            n = &nodes[n->split.back];
        } else if (n->split.front == NONE) {
            n->split.backMark = pass;
            n = &nodes[n->split.back];
        } else {
            n->split.frontMark = pass;
            n = &nodes[n->split.front];
        }
    }
    n->leaf.links[LEAF_PREV] = NULL;
    n->leaf.links[LEAF_NEXT] = NULL;
    if (n->parent == NONE) {
        *firstOut = *lastOut = &n->leaf;
        return;
    }
    tail = n;
    head = tail;
    n = &nodes[tail->parent];
    while (1) {
        if (n->split.frontMark != pass) {
            if (n->split.backMark != pass) {
                dist = planeDot(n, eye);
                if (dist < -n->split.d) {
                    n->split.backMark = pass;
                    if (n->split.back == NONE) {
                        continue;
                    }
                    n = &nodes[n->split.back];
                } else {
                    n->split.frontMark = pass;
                    if (n->split.front == NONE) {
                        continue;
                    }
                    n = &nodes[n->split.front];
                }
            } else {
                n->split.frontMark = pass;
                if (n->split.front == NONE) {
                    continue;
                }
                dist = planeDot(n, point);
                if (dist < -n->split.d) {
                    continue;
                }
                n = &nodes[n->split.front];
            }
        } else if (n->split.backMark != pass) {
            n->split.backMark = pass;
            if (n->split.back == NONE) {
                continue;
            }
            dist = planeDot(n, point);
            if (dist > -n->split.d) {
                continue;
            }
            n = &nodes[n->split.back];
        } else {
            if (n->parent == NONE) {
                break;
            }
            n = &nodes[n->parent];
            continue;
        }
        if (n->type != 0) {
            tail->leaf.links[LEAF_NEXT] = &n->leaf;
            n->leaf.links[LEAF_PREV] = &tail->leaf;
            n->leaf.links[LEAF_NEXT] = NULL;
            tail = n;
            n = &nodes[tail->parent];
        }
    }
    *firstOut = &head->leaf;
    *lastOut = &tail->leaf;
}

// Links the leaves a sphere around eye touches. A split the sphere does not cross counts as visited on both sides.
void BspTree::cullSphere(Vec3f* eye, f32 radius, BspTree_Leaf** firstOut, BspTree_Leaf** lastOut) {
    BspTree_Node* n;
    BspTree_Node* head;
    BspTree_Node* tail;
    f32 dist;

    n = root;
    pass++;
    while (n->type == 0) {
        dist = planeDot(n, eye) + n->split.d;
        if (dist < 0.0f && n->split.back != NONE) {
            if (dist <= -radius) {
                n->split.frontMark = pass;
            }
            n->split.backMark = pass;
            n = &nodes[n->split.back];
        } else if (n->split.front == NONE) {
            n->split.backMark = pass;
            n = &nodes[n->split.back];
        } else {
            if (dist >= radius) {
                n->split.backMark = pass;
            }
            n->split.frontMark = pass;
            n = &nodes[n->split.front];
        }
    }
    n->leaf.links[LEAF_PREV] = NULL;
    n->leaf.links[LEAF_NEXT] = NULL;
    if (n->parent == NONE) {
        *firstOut = *lastOut = first = last = &n->leaf;
        return;
    }
    tail = n;
    head = tail;
    n = &nodes[tail->parent];
    while (1) {
        if (n->split.frontMark != pass) {
            if (n->split.backMark != pass) {
                dist = planeDot(n, eye) + n->split.d;
                if (dist <= -radius) {
                    n->split.frontMark = pass;
                    n->split.backMark = pass;
                    if (n->split.back == NONE) {
                        continue;
                    }
                    n = &nodes[n->split.back];
                } else if (dist >= radius) {
                    n->split.frontMark = pass;
                    n->split.backMark = pass;
                    if (n->split.front == NONE) {
                        continue;
                    }
                    n = &nodes[n->split.front];
                } else if (dist < 0.0f) {
                    n->split.backMark = pass;
                    if (n->split.back == NONE) {
                        continue;
                    }
                    n = &nodes[n->split.back];
                } else {
                    n->split.frontMark = pass;
                    if (n->split.front == NONE) {
                        continue;
                    }
                    n = &nodes[n->split.front];
                }
            } else {
                n->split.frontMark = pass;
                if (n->split.front == NONE) {
                    continue;
                }
                n = &nodes[n->split.front];
            }
        } else if (n->split.backMark != pass) {
            n->split.backMark = pass;
            if (n->split.back == NONE) {
                continue;
            }
            n = &nodes[n->split.back];
        } else {
            if (n->parent == NONE) {
                break;
            }
            n = &nodes[n->parent];
            continue;
        }
        if (n->type != 0) {
            tail->leaf.links[LEAF_NEXT] = &n->leaf;
            n->leaf.links[LEAF_PREV] = &tail->leaf;
            n->leaf.links[LEAF_NEXT] = NULL;
            tail = n;
            n = &nodes[tail->parent];
        }
    }
    *firstOut = first = &head->leaf;
    *lastOut = last = &tail->leaf;
}

// Links the leaves from points[0]'s on: the other side of a split only if one of the other points lies there.
void BspTree::cullPoints(Vec3f* points, u32 count) {
    BspTree_Node* n;
    BspTree_Node* head;
    BspTree_Node* tail;
    f32 dist;
    u32 i;

    n = root;
    pass++;
    while (n->type == 0) {
        dist = planeDot(n, &points[0]) + n->split.d;
        if (dist < 0.0f && n->split.back != NONE) {
            n->split.backMark = pass;
            n = &nodes[n->split.back];
        } else if (n->split.front == NONE) {
            n->split.backMark = pass;
            n = &nodes[n->split.back];
        } else {
            n->split.frontMark = pass;
            n = &nodes[n->split.front];
        }
    }
    n->leaf.links[LEAF_PREV] = NULL;
    n->leaf.links[LEAF_NEXT] = NULL;
    if (n->parent == NONE) {
        first = last = &n->leaf;
        return;
    }
    tail = n;
    head = tail;
    n = &nodes[tail->parent];
    while (1) {
        if (n->split.frontMark != pass) {
            if (n->split.backMark != pass) {
                dist = planeDot(n, &points[0]);
                if (dist < -n->split.d) {
                    n->split.backMark = pass;
                    if (n->split.back == NONE) {
                        continue;
                    }
                    n = &nodes[n->split.back];
                } else {
                    n->split.frontMark = pass;
                    if (n->split.front == NONE) {
                        continue;
                    }
                    n = &nodes[n->split.front];
                }
            } else {
                n->split.frontMark = pass;
                if (n->split.front == NONE) {
                    continue;
                }
                for (i = 1; i < count; i++) {
                    if (planeDot(n, &points[i]) > -n->split.d) {
                        break;
                    }
                }
                if (i >= count) {
                    continue;
                }
                n = &nodes[n->split.front];
            }
        } else if (n->split.backMark != pass) {
            n->split.backMark = pass;
            if (n->split.back == NONE) {
                continue;
            }
            for (i = 1; i < count; i++) {
                if (planeDot(n, &points[i]) < -n->split.d) {
                    break;
                }
            }
            if (i >= count) {
                continue;
            }
            n = &nodes[n->split.back];
        } else {
            if (n->parent == NONE) {
                break;
            }
            n = &nodes[n->parent];
            continue;
        }
        if (n->type != 0) {
            tail->leaf.links[LEAF_NEXT] = &n->leaf;
            n->leaf.links[LEAF_PREV] = &tail->leaf;
            n->leaf.links[LEAF_NEXT] = NULL;
            tail = n;
            n = &nodes[tail->parent];
        }
    }
    first = &head->leaf;
    last = &tail->leaf;
}

// The same, with the ends of the list in firstOut and lastOut.
void BspTree::cullPointsTo(Vec3f* points, u32 count, BspTree_Leaf** firstOut, BspTree_Leaf** lastOut) {
    BspTree_Node* n;
    BspTree_Node* head;
    BspTree_Node* tail;
    f32 dist;
    u32 i;

    n = root;
    pass++;
    while (n->type == 0) {
        dist = planeDot(n, &points[0]) + n->split.d;
        if (dist < 0.0f && n->split.back != NONE) {
            n->split.backMark = pass;
            n = &nodes[n->split.back];
        } else if (n->split.front == NONE) {
            n->split.backMark = pass;
            n = &nodes[n->split.back];
        } else {
            n->split.frontMark = pass;
            n = &nodes[n->split.front];
        }
    }
    n->leaf.links[LEAF_PREV] = NULL;
    n->leaf.links[LEAF_NEXT] = NULL;
    if (n->parent == NONE) {
        *firstOut = *lastOut = &n->leaf;
        return;
    }
    tail = n;
    head = tail;
    n = &nodes[tail->parent];
    while (1) {
        if (n->split.frontMark != pass) {
            if (n->split.backMark != pass) {
                dist = planeDot(n, &points[0]);
                if (dist < -n->split.d) {
                    n->split.backMark = pass;
                    if (n->split.back == NONE) {
                        continue;
                    }
                    n = &nodes[n->split.back];
                } else {
                    n->split.frontMark = pass;
                    if (n->split.front == NONE) {
                        continue;
                    }
                    n = &nodes[n->split.front];
                }
            } else {
                n->split.frontMark = pass;
                if (n->split.front == NONE) {
                    continue;
                }
                for (i = 1; i < count; i++) {
                    if (planeDot(n, &points[i]) > -n->split.d) {
                        break;
                    }
                }
                if (i >= count) {
                    continue;
                }
                n = &nodes[n->split.front];
            }
        } else if (n->split.backMark != pass) {
            n->split.backMark = pass;
            if (n->split.back == NONE) {
                continue;
            }
            for (i = 1; i < count; i++) {
                if (planeDot(n, &points[i]) < -n->split.d) {
                    break;
                }
            }
            if (i >= count) {
                continue;
            }
            n = &nodes[n->split.back];
        } else {
            if (n->parent == NONE) {
                break;
            }
            n = &nodes[n->parent];
            continue;
        }
        if (n->type != 0) {
            tail->leaf.links[LEAF_NEXT] = &n->leaf;
            n->leaf.links[LEAF_PREV] = &tail->leaf;
            n->leaf.links[LEAF_NEXT] = NULL;
            tail = n;
            n = &nodes[tail->parent];
        }
    }
    *firstOut = &head->leaf;
    *lastOut = &tail->leaf;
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

// Links the eye's leaf and the leaves of its visible-leaf list whose box the frustum touches.
void BspTree::cullFrustumVis(FrustumData* frustum, BspTree_Node* node, BspTree_Leaf** firstOut, BspTree_Leaf** lastOut) {
    BspTree_Node* tail;
    BspTree_Leaf* eye = &node->leaf;
    BspTree_Node* n;
    BspTree_Leaf* leaf;
    s32 result;
    u16* vis;
    s32 i;

    eye->links[LEAF_NEXT] = NULL;
    eye->links[LEAF_PREV] = NULL;
    if (eye->visStart < 0 || eye->visCount == 0) {
        *firstOut = *lastOut = eye;
        return;
    }
    tail = node;
    vis = &visList[eye->visStart];
    for (i = 0; i < eye->visCount; i++) {
        n = &nodes[vis[i]];
        leaf = &n->leaf;
        leaf->clip = 1;
        if (leaf->bound >= 0) {
            result = Frustum_TestBox(frustum, bounds[leaf->bound].v);
            if (result == FRUSTUM_OUTSIDE) {
                continue;
            }
            if (result == FRUSTUM_INSIDE) {
                leaf->clip = 0;
            }
        }
        tail->leaf.links[LEAF_NEXT] = leaf;
        leaf->links[LEAF_PREV] = &tail->leaf;
        leaf->links[LEAF_NEXT] = NULL;
        tail = n;
    }
    *firstOut = eye;
    *lastOut = &tail->leaf;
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

void BspTree_SetHeapId(s32 heapId) {
    gBspTreeHeapId = heapId;
}
