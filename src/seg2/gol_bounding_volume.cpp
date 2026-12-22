#include "common.h"
#include "types/gol_bounding_volume.h"
#include "types/gol_bin_parser.h"
#include "types/gol_file_parser.h"
#include "types/gol_text_parser.h"
#include "src/main/pak_note_name.h"
#include "src/main/heap_pool_global.h"
#include "src/main/math.h"
#include "src/seg2/gol_bounding_volume.h"
#include "ids/tokens/bvb.h"

s32 gBoundingVolumeHeapId = -1;
static Vec3f sRayDelta;
static Vec3f sEdge0;
static Vec3f sEdge1;
static Vec3f sHitNormal;

static inline void vec3_sub(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void vec3_cross(Vec3f* a, Vec3f* b, Vec3f* out) {
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline f32 vec3_dot(Vec3f* a, Vec3f* b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void vec3_scale(Vec3f* v, f32 t, Vec3f* out) {
    out->x = v->x * t;
    out->y = v->y * t;
    out->z = v->z * t;
}

static inline void vec3_add(Vec3f* a, Vec3f* b, Vec3f* out) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

GolBoundingVolume::GolBoundingVolume() {
    reset();
}

GolBoundingVolume::~GolBoundingVolume() {
    release();
}

void GolBoundingVolume::reset() {
    this->numNodes = 0;
    this->nodes = NULL;
    this->mesh = NULL;
    this->numFaces = 0;
    this->faces = NULL;
    this->materialTablePtr = &this->materialTable;
    this->depth = 0;
    this->stack = NULL;
}

void GolBoundingVolume::load(GolRenderDevice* ctx, const char* path, s32 useBinaryParser) {
    if (this->nodes != NULL) {
        this->release();
    }
    GolFileParser* file;
    if (useBinaryParser) {
        file = new GolBinParser();
        if (file == NULL) {
            __assert("", 0, 0, 0);
        }
        file->setExtension(".bvb");
    } else {
        file = new GolTrackTextParser();
        if (file == NULL) {
            __assert("", 0, 0, 0);
        }
    }
    file->selectDriver(path);
    for (;;) {
        u32 token = file->nextToken();
        if (token == 0) {
            break;
        }
        switch (token) {
            case BVB_Materials: {
                GolModelMaterialTable* sk = &this->materialTable;
                if (sk->context != NULL) {
                    file->parseError(PARSEERR_UNEXPECTED_KEYWORD);
                }
                sk->read(ctx, file);
                break;
            }
            case BVB_Vertices:
                this->readVertices(file);
                break;
            case BVB_Faces:
                this->readFaces(file);
                break;
            case BVB_Nodes:
                this->readNodes(file);
                break;
            case BVB_FixedNodes:
                this->readNodesFixed(file);
                break;
            default:
                file->parseError(PARSEERR_SYNTAX);
                break;
        }
    }
    if (this->numNodes != 0) {
        this->depth = this->computeDepth();
        Heap_PushId(gBoundingVolumeHeapId);
        this->stack = new BspStackEntry[this->depth];
        Heap_PopId();
        if (this->stack == NULL) {
            __assert("", 0, 0, 0);
        }
    }
    file->close();
    delete file;
}

void GolBoundingVolume::release() {
    if (this->nodes != NULL) {
        GdbVertexArray* m = this->mesh;
        if (m != NULL) {
            m->free();
            delete this->mesh;
        }
        delete[] this->faces;
        delete[] this->nodes;
        delete[] this->stack;
        this->numNodes = 0;
        this->nodes = NULL;
        this->mesh = NULL;
        this->numFaces = 0;
        this->faces = NULL;
        this->materialTablePtr = &this->materialTable;
        this->depth = 0;
        this->stack = NULL;
    }
}

void GolBoundingVolume::readVertices(GolFileParser* file) {
    if (this->mesh != NULL) {
        file->parseError(PARSEERR_UNEXPECTED_KEYWORD);
    }
    Heap_PushId(gBoundingVolumeHeapId);
    this->mesh = new GdbVertexArray();
    Heap_PopId();
    if (this->mesh == NULL) {
        __assert("", 0, 0, 0);
    }
    GdbVertexArray* m = this->mesh;
    m->read(file);
}

void GolBoundingVolume::readFaces(GolFileParser* file) {
    this->numFaces = file->beginArray();
    Heap_PushId(gBoundingVolumeHeapId);
    this->faces = new BspFace[this->numFaces];
    Heap_PopId();
    if (this->faces == NULL) {
        __assert("", 0, 0, 0);
    }
    u32 i = 0;
    if (this->numFaces != 0) {
        do {
            this->faces[i].v0 = file->readInt();
            this->faces[i].v1 = file->readInt();
            this->faces[i].v2 = file->readInt();
            this->faces[i].material = file->readInt();
            i++;
        } while (i < this->numFaces);
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

void GolBoundingVolume::readNodes(GolFileParser* file) {
    u32 i;

    this->numNodes = file->beginArray();
    Heap_PushId(gBoundingVolumeHeapId);
    this->nodes = new BspNode[this->numNodes];
    Heap_PopId();
    if (this->nodes == NULL) {
        __assert("", 0, 0, 0);
        i = 0;
    }
    for (i = 0; i < this->numNodes; i++) {
        u32 j;
        f32 vals[4];

        for (j = 0; j < 2; j++) {
            u32 token = file->nextToken();
            switch (token) {
                case TOKEN_INT: {
                    s32 val = file->intValue;
                    this->nodes[i].children[j] = val;
                    break;
                }
                case BVB_Solid:
                    this->nodes[i].children[j] = 0xFFFF;
                    break;
                case BVB_Empty:
                    this->nodes[i].children[j] = 0xFFFE;
                    break;
                default:
                    file->parseError(PARSEERR_SYNTAX);
                    break;
            }
        }
        vals[0] = file->readFloat();
        vals[1] = file->readFloat();
        vals[2] = file->readFloat();
        vals[3] = file->readFloat();
        this->nodes[i].setNormal((Vec3f*)vals);
        this->nodes[i].faceStart = file->readInt();
        this->nodes[i].faceCount = file->readInt();
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

void GolBoundingVolume::readNodesFixed(GolFileParser* file) {
    u32 i;
    u32 j;
    s32 val;
    s32 nx;
    s32 ny;

    this->numNodes = file->beginArray();
    Heap_PushId(gBoundingVolumeHeapId);
    this->nodes = new BspNode[this->numNodes];
    Heap_PopId();
    if (this->nodes == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < this->numNodes; i++) {
        for (j = 0; j < 2; j++) {
            val = file->readInt();
            if (val < 0) {
                if (val == -1) {
                    this->nodes[i].children[j] = 0xFFFF;
                } else if (val == -2) {
                    this->nodes[i].children[j] = 0xFFFE;
                } else {
                    file->parseError(PARSEERR_SYNTAX);
                }
            } else {
                this->nodes[i].children[j] = val;
            }
        }
        nx = file->readInt();
        ny = file->readInt();
        this->nodes[i].setNormalFromInt(nx, ny, file->readInt());
        this->nodes[i].faceStart = file->readInt();
        this->nodes[i].faceCount = file->readInt();
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

inline s32 GolBoundingVolume::resolveHit() {
    Vec3f* endp = &this->end;
    Vec3f* startp = &this->start;
    sRayDelta.x = endp->x - startp->x;
    sRayDelta.y = endp->y - startp->y;
    sRayDelta.z = endp->z - startp->z;
    f32 t = this->distA / (this->distA + this->distB);
    Vec3f* hp = this->hitPoint;
    Vec3f delta;
    delta.x = sRayDelta.x * t;
    delta.y = sRayDelta.y * t;
    delta.z = sRayDelta.z * t;
    hp->x = startp->x + delta.x;
    hp->y = startp->y + delta.y;
    hp->z = startp->z + delta.z;
    BspFace* face = &this->faces[this->hitNode->faceStart];
    BspFace* faceEnd = &face[this->hitNode->faceCount];
    Vec3f* verts = this->mesh->positions;
    this->hitNode->getNormal(&sHitNormal);
    BspFace* bestFace = NULL;
    this->triData->normal.x = sHitNormal.x;
    this->triData->normal.y = sHitNormal.y;
    this->triData->normal.z = sHitNormal.z;
    for (; face < faceEnd; face++) {
        this->triData->v0 = verts[face->v0];
        this->triData->v1 = verts[face->v1];
        this->triData->v2 = verts[face->v2];
        if (tri_contains_point(this->hitPoint, &this->triData->v0)) {
            vec3_sub(&sEdge0, &this->triData->v0, &this->triData->v1);
            vec3_sub(&sEdge1, &this->triData->v2, &this->triData->v1);
            vec3_cross(&sEdge1, &sEdge0, &sHitNormal);
            if (vec3_dot(&sHitNormal, &sRayDelta) > 0.0f) {
                bestFace = face;
            } else {
                vec3_normalize(&sHitNormal, &sHitNormal);
                this->triData->normal.x = sHitNormal.x;
                this->triData->normal.y = sHitNormal.y;
                this->triData->normal.z = sHitNormal.z;
                this->triData->d = -vec3_dot(&sHitNormal, &this->triData->v0);
                if (this->hitIndex != NULL) {
                    *this->hitIndex = (s32)this->materialTablePtr->entries[face->material];
                }
                if (this->hitT != NULL) {
                    *this->hitT = t;
                }
                return 1;
            }
        }
    }
    if (bestFace != NULL) {
        this->triData->v0 = verts[bestFace->v0];
        this->triData->v1 = verts[bestFace->v1];
        this->triData->v2 = verts[bestFace->v2];
        vec3_normalize(&sHitNormal, &sHitNormal);
        this->triData->normal.x = sHitNormal.x;
        this->triData->normal.y = sHitNormal.y;
        this->triData->normal.z = sHitNormal.z;
        this->triData->d = -vec3_dot(&sHitNormal, &this->triData->v0);
        if (this->hitIndex != NULL) {
            *this->hitIndex = (s32)this->materialTablePtr->entries[bestFace->material];
        }
        if (this->hitT != NULL) {
            *this->hitT = t;
        }
        return 1;
    }
    return 0;
}

s32 GolBoundingVolume::rayTest(Vec3f* start, Vec3f* end, GolTriangle* triData, Vec3f* hitPoint, s32* hitIndex, f32* hitT) {
    this->start = *start;
    this->end = *end;
    this->triData = triData;
    this->hitPoint = hitPoint;
    this->hitIndex = hitIndex;
    this->hitT = hitT;
    BspStackEntry* entry = this->stack;
    entry->nodeIndex = entry->visit = 0;
    BspNode* node = this->nodes;
    Vec3f* vertices = this->mesh->positions;
    for (;;) {
        Vec3f offset;
        Vec3f* offsetPtr = &offset;
        u32 childIndex;
        if (entry->visit == 0) {
            BspFace* face = &this->faces[node->faceStart];
            Vec3f* vertex = entry->vert = &vertices[face->v0];
            offset.x = start->x - vertex->x;
            offsetPtr->y = start->y - vertex->y;
            offsetPtr->z = start->z - vertex->z;
            entry->dist = node->dot(offsetPtr);
            childIndex = entry->dist <= 0.0f ? node->children[1] : node->children[0];
            ++entry->visit;
            if (childIndex < 0xFFFE) {
                node = &this->nodes[childIndex];
                ++entry;
                entry->nodeIndex = childIndex;
                entry->visit = 0;
            }
            continue;
        } else if (entry->visit == 1) {
            entry->visit = 2;
            Vec3f* vertex = entry->vert;
            offset.x = end->x - vertex->x;
            offsetPtr->y = end->y - vertex->y;
            offsetPtr->z = end->z - vertex->z;
            f32 endDist = node->dot(offsetPtr);
            if (endDist <= 0.0f) {
                if (!(0.0f < entry->dist)) {
                    continue;
                }
                this->distA = entry->dist;
                this->distB = -endDist;
                childIndex = node->children[1];
            } else {
                if (!(entry->dist <= 0.0f)) {
                    continue;
                }
                this->distA = -entry->dist;
                this->distB = endDist;
                childIndex = node->children[0];
            }
            this->hitNode = node;
            if (this->resolveHit()) {
                return 1;
            }
            if (childIndex < 0xFFFE) {
                node = &this->nodes[childIndex];
                ++entry;
                entry->nodeIndex = childIndex;
                entry->visit = 0;
            }
            continue;
        }
        if (--entry < this->stack) {
            return 0;
        }
        node = &this->nodes[entry->nodeIndex];
    }
}

s32 GolBoundingVolume::containsPoint(Vec3f* point) {
    Vec3f offset;
    BspNode* node;
    Vec3f* verts;
    Vec3f* v;
    u32 child;
    f32 d;

    verts = this->mesh->positions;
    node = this->nodes;
    for (;;) {
        BspFace* face = &this->faces[node->faceStart];
        v = &verts[face->v0];
        vec3_sub(&offset, point, v);
        d = node->dot(&offset);
        if (d <= 0.0f) {
            child = node->children[1];
            if (child == 0xFFFF) {
                return 1;
            }
            if (child == 0xFFFE) {
                return 0;
            }
            node = &this->nodes[child];
        } else {
            child = node->children[0];
            if (child == 0xFFFF) {
                return 1;
            }
            if (child == 0xFFFE) {
                return 0;
            }
            node = &this->nodes[child];
        }
    }
}

s32 GolBoundingVolume::computeDepth() {
    u16* stack;
    u32 maxDepth;
    u32 depth;
    u32 cur;
    u32 prev;
    u32 next;
    BspNode* node;

    Heap_PushId(gBoundingVolumeHeapId);
    stack = new u16[this->numNodes];
    Heap_PopId();
    if (stack == NULL) {
        __assert("", 0, 0, 0);
        maxDepth = 0;
    }
    maxDepth = 0;
    depth = 0;
    cur = 0;
    prev = 0;
    stack[0] = 0;
    for (;;) {
        node = &this->nodes[cur];
        if (maxDepth < depth) {
            maxDepth = depth;
        }
        if (prev != node->children[1]) {
            next = node->children[0];
            if (prev != next) {
                prev = cur;
                if (next + 0xFFFF0002 >= 2) {
                    cur = next;
                    depth++;
                    stack[depth] = cur;
                    continue;
                }
            }
            next = node->children[1];
            prev = cur;
            if (next + 0xFFFF0002 >= 2) {
                cur = next;
                depth++;
                stack[depth] = cur;
                continue;
            }
        }
        prev = cur;
        if (depth == 0) {
            break;
        }
        depth--;
        cur = stack[depth];
    }
    delete[] stack;
    return maxDepth + 1;
}

void GolBoundingVolume::mirrorY() {
    u32 i;
    Vec3f* verts;
    u16 a;
    u16 b;

    for (i = 0; i < this->numNodes; i++) {
        this->nodes[i].ny = -this->nodes[i].ny;
    }
    verts = this->mesh->positions;
    i = 0;
    while (1) {
        if (i >= this->mesh->numVertices) {
            break;
        }
        verts[i].y = -verts[i].y;
        i++;
    }
    for (i = 0; i < this->numFaces; i++) {
        a = this->faces[i].v2;
        b = this->faces[i].v1;
        this->faces[i].v1 = a;
        this->faces[i].v2 = b;
    }
}

void BspNode::setNormal(Vec3f* in) {
    this->nx = in->x;
    this->ny = in->y;
    this->nz = in->z;
}

void BspNode::setNormalFromInt(s32 x, s32 y, s32 z) {
    this->nx = (f32)x * (1.0f / (1 << 30));
    this->ny = (f32)y * (1.0f / (1 << 30));
    this->nz = (f32)z * (1.0f / (1 << 30));
}

void BspNode::getNormal(Vec3f* out) {
    out->x = this->nx;
    out->y = this->ny;
    out->z = this->nz;
}

f32 BspNode::dot(Vec3f* v) {
    return v->x * this->nx + v->y * this->ny + v->z * this->nz;
}

void BoundingVolume_SetHeapId(s32 heapId) {
    gBoundingVolumeHeapId = heapId;
}
