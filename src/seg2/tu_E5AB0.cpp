#include "common.h"
#include "types/unk_800BCC90.h"
#include "types/gol_bounded_entity.h"
#include "types/gol_camera_base.h"
#include "types/gol_bin_parser.h"
#include "types/gol_file_parser.h"
#include "types/unk_800400C0.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_7FE0.h"
#include "src/main/tu_29ED0.h"
#include "src/seg2/tu_E5AB0.h"

#define NONE 0xFFFF

static inline f32 plane_dot(Unk_800BCC90_Node* n, f32* p) {
    return n->split.nx * p[0] + n->split.ny * p[1] + n->split.nz * p[2];
}

#ifdef NON_MATCHING
void Unk_800BCC90::vfunc2(const char* path, s32 binary) {  // differs: matches alone, but its parser's local vtable and destructor would precede GolBoundedEntity (needs the TU cut)
    GolFileParser* file;
    u32 token;

    if (nodes != NULL) {
        vfunc3();
    }
    if (binary) {
        file = new GolBinParser();
        if (file == NULL) {
            __assert("", 0, 0, 0);
        }
        file->setExtension(".bdb");
    } else {
        file = new Unk_80001910();
        if (file == NULL) {
            __assert("", 0, 0, 0);
        }
    }
    file->selectDriver(path);
    while ((token = file->nextToken()) != 0) {
        switch (token) {
            case 0x27:
                func_8011D8B0(file);
                break;
            case 0x2A:
                func_8011DAF0(file);
                break;
            case 0x2B:
                func_8011EEC4(file);
                break;
            default:
                file->parseError(0);
                break;
        }
    }
    file->close();
    delete file;
}
#else
INCLUDE_RODATA("src/seg2/tu_E5AB0", D_800BCBD0);

INCLUDE_ASM("src/seg2/tu_E5AB0", func_8011D6D0);

INCLUDE_RODATA("src/seg2/tu_E5AB0", D_800BCBE0);
#endif

void Unk_800BCC90::func_8011D8B0(GolFileParser* file) {
    u32 i;

    nodeCount = file->beginArray();
    func_8004B3BC(D_801295A0);
    nodes = new Unk_800BCC90_Node[nodeCount];
    root = nodes;
    func_8004B390();
    if (nodes == NULL) {
        __assert(D_800BCBD0, 0, 0, 0);
    }
    for (i = 0; i < nodeCount; i++) {
        s32 token = file->nextToken();
        Unk_800BCC90_Node* n = &nodes[i];
        if (token == 0x28) {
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
        } else if (token == 0x29) {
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
            n->leaf.unk0 = file->readInt();
            n->leaf.unk4 = file->readInt();
            n->leaf.bound = file->readInt();
            n->leaf.visStart = file->readInt();
            n->leaf.visCount = file->readInt();
        } else {
            file->parseError(0);
        }
    }
    file->expectToken(6);
}

void Unk_800BCC90::func_8011DAF0(GolFileParser* file) {
    s32 i;

    boundCount = file->beginArray();
    func_8004B3BC(D_801295A0);
    bounds = new Unk_800BCC90_Bound[boundCount];
    func_8004B390();
    if (bounds == NULL) {
        __assert(D_800BCBD0, 0, 0, 0);
    }
    for (i = 0; i < boundCount; i++) {
        bounds[i].v[0] = file->readFloat();
        bounds[i].v[1] = file->readFloat();
        bounds[i].v[2] = file->readFloat();
        bounds[i].v[3] = file->readFloat();
        bounds[i].v[4] = file->readFloat();
        bounds[i].v[5] = file->readFloat();
    }
    file->expectToken(6);
}

#ifdef NON_MATCHING
// Whether any of the four near-plane corners lies in front of (back of) a split plane.
static inline s32 corners_in_front(Unk_800BCC90_Node* n, FrustumData* frustum) {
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

static inline s32 corners_behind(Unk_800BCC90_Node* n, FrustumData* frustum) {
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

void Unk_800BCC90::func_8011DC28(FrustumData* frustum, Unk_800BCC90_Leaf** firstOut, Unk_800BCC90_Leaf** lastOut) {  // differs: draft from the control flow, unverified
    s32 cur;
    Unk_800BCC90_Node* n;
    Unk_800BCC90_Node* head;
    Unk_800BCC90_Node* tail;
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
        func_8011ED0C(frustum, n, firstOut, lastOut);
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
            Unk_800BCC90_Leaf* leaf = &n->leaf;
            leaf->clip = 1;
            if (leaf->bound >= 0) {
                s32 result = func_800292D0(frustum, bounds[leaf->bound].v);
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

void Unk_800BCC90::func_8011E138(Vec3f* eye, Vec3f* point, Unk_800BCC90_Leaf** firstOut, Unk_800BCC90_Leaf** lastOut) {  // differs: draft from the control flow, unverified
    s32 cur;
    Unk_800BCC90_Node* n;
    Unk_800BCC90_Node* head;
    Unk_800BCC90_Node* tail;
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

void Unk_800BCC90::func_8011E3E0(Vec3f* eye, f32 radius, Unk_800BCC90_Leaf** firstOut, Unk_800BCC90_Leaf** lastOut) {  // differs: draft from the control flow, unverified
    s32 cur;
    Unk_800BCC90_Node* n;
    Unk_800BCC90_Node* head;
    Unk_800BCC90_Node* tail;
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
static inline s32 points_in_front(Unk_800BCC90_Node* n, Vec3f* points, u32 count) {
    u32 i;
    for (i = 1; i < count; i++) {
        if (-n->split.d < plane_dot(n, &points[i].x)) {
            return TRUE;
        }
    }
    return FALSE;
}

static inline s32 points_behind(Unk_800BCC90_Node* n, Vec3f* points, u32 count) {
    u32 i;
    for (i = 1; i < count; i++) {
        if (plane_dot(n, &points[i].x) < -n->split.d) {
            return TRUE;
        }
    }
    return FALSE;
}

void Unk_800BCC90::func_8011E684(Vec3f* points, u32 count) {  // differs: draft from the control flow, unverified
    s32 cur;
    Unk_800BCC90_Node* n;
    Unk_800BCC90_Node* head;
    Unk_800BCC90_Node* tail;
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

void Unk_800BCC90::func_8011E974(Vec3f* points, u32 count, Unk_800BCC90_Leaf** firstOut, Unk_800BCC90_Leaf** lastOut) {  // differs: draft from the control flow, unverified
    s32 cur;
    Unk_800BCC90_Node* n;
    Unk_800BCC90_Node* head;
    Unk_800BCC90_Node* tail;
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
INCLUDE_ASM("src/seg2/tu_E5AB0", func_8011DC28);

INCLUDE_ASM("src/seg2/tu_E5AB0", func_8011E138);

INCLUDE_ASM("src/seg2/tu_E5AB0", func_8011E3E0);

INCLUDE_ASM("src/seg2/tu_E5AB0", func_8011E684);

INCLUDE_ASM("src/seg2/tu_E5AB0", func_8011E974);
#endif

void func_8011EC68(s32 heapId) {
    D_801295A0 = heapId;
}

void Unk_800BCC90::func_8011EC74() {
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
void Unk_800BCC90::func_8011ED0C(FrustumData* frustum, Unk_800BCC90_Node* node, Unk_800BCC90_Leaf** firstOut, Unk_800BCC90_Leaf** lastOut) {  // differs: the ROM copies the list pointer once more before the loop
    Unk_800BCC90_Leaf* cam = &node->leaf;
    Unk_800BCC90_Node* tail;
    Unk_800BCC90_Node* n;
    Unk_800BCC90_Leaf* leaf;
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
            result = func_800292D0(frustum, bounds[leaf->bound].v);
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
INCLUDE_ASM("src/seg2/tu_E5AB0", func_8011ED0C);
#endif

void Unk_800BCC90::vfunc3() {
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

void Unk_800BCC90::func_8011EEC4(GolFileParser* file) {
    s32 i;

    visCount = file->beginArray();
    func_8004B3BC(D_801295A0);
    visList = new u16[visCount];
    func_8004B390();
    if (visList == NULL) {
        __assert(D_800BCBD0, 0, 0, 0);
    }
    for (i = 0; i < visCount; i++) {
        visList[i] = file->readInt();
    }
    file->expectToken(6);
}

Unk_800BCC90::~Unk_800BCC90() {
    vfunc3();
}

Unk_800BCC90::Unk_800BCC90() {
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

INCLUDE_ASM("src/seg2/tu_E5AB0", func_8011F014);

Unk_800BCC90_Leaf* Unk_800BCC90::func_8011F030() {
    return last;
}

Unk_800BCC90_Leaf* Unk_800BCC90::func_8011F03C() {
    return first;
}

Unk_800BCC90_Node* Unk_800BCC90::func_8011F048(u32 index) {
    return &nodes[index];
}

u32 Unk_800BCC90::func_8011F058() {
    return nodeCount;
}

s32 Unk_800BCC90::func_8011F064() {
    return nodes != NULL;
}

s32 GolBoundedEntity::func_8011F070(Vec3f* a, Vec3f* b, TriData* triData, Vec3f* hitPoint, s32* hitIndex) {
    Vec3f localA;
    Vec3f localB;
    vfunc13(a, &localA);
    vfunc13(b, &localB);
    return boundingVolume->func_8011F7B4(&localA, &localB, triData, hitPoint, hitIndex, NULL);
}

void GolBoundedEntity::func_8011F118() {
    boundingVolume = NULL;
    unk6C = 0;
}

void GolBoundedEntity::func_8011F124(GolBoundingVolume* j) {
    boundingVolume = j;
}

GolBoundedEntity::GolBoundedEntity() {
    boundingVolume = NULL;
    unk6C = 0;
}
