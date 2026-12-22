#include "common.h"
extern "C" {
#include "PR/gu.h"
}
#include "types/gol_model_base.h"
#include "types/gol_bin_parser.h"
#include "types/gol_file_parser.h"
#include "types/gol_text_parser.h"
#include "src/main/gol_model_base.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"
#include "src/main/math.h"
#include "ids/tokens/gdb.h"

s32 gModelHeap = -1;

void GolModelBase::load(GolRenderDevice* ctx, const char* path, s32 useBinaryParser) {
    GolFileParser* file;

    if (this->commands != NULL) {
        this->free();
    }

    if (useBinaryParser) {
        file = new GolBinParser();
        if (file == NULL) {
            __assert("", NULL, 0, NULL);
        }
        file->setExtension(".gdb");
    } else {
        file = new GolModelTextParser();
        if (file == NULL) {
            __assert("", NULL, 0, NULL);
        }
    }

    file->selectDriver(path);

    while (1) {
        s32 token = file->nextToken();
        if (token == 0) {
            break;
        }
        switch (token) {
            case GDB_Material:
                if (this->materialTable.context != NULL) {
                    file->parseError(PARSEERR_UNEXPECTED_KEYWORD);
                }
                this->materialTable.read(ctx, file);
                break;
            case GDB_TexVertices:
                this->readTexVertices(file);
                break;
            case GDB_ColorVertices:
                this->readColorVertices(file);
                break;
            case GDB_LitVertices:
                this->readLitVertices(file);
                break;
            case GDB_Faces:
                this->readIndices(file);
                break;
            case GDB_Commands:
                if (this->commands != NULL) {
                    file->parseError(PARSEERR_UNEXPECTED_KEYWORD);
                }
                this->readCommands(file);
                break;
            case GDB_Scale:
                this->scale = file->readFloat();
                break;
            case GDB_Vertices:
                this->readVertices(file);
                break;
            default:
                file->parseError(PARSEERR_SYNTAX);
                break;
        }
    }

    if (this->positions != NULL) {
        this->computeBounds(&this->boundCenter, &this->boundRadius, this->scale);
    }

    file->close();
    if (file != NULL) {
        delete file;
    }
}

void GolModelBase::free() {
    if (this->vertexArray != NULL) {
        this->vertexArray->free();
        if (this->vertexArray != NULL) {
            delete this->vertexArray;
        }
        this->vertexArray = NULL;
        this->positions = NULL;
    }
    if (this->facePlanes != NULL) {
        delete[] this->facePlanes;
        this->facePlanes = NULL;
    }
    if (this->faces != NULL) {
        this->faces->free();
        if (this->faces != NULL) {
            delete this->faces;
        }
        this->faces = NULL;
    }
    if (this->commands != NULL) {
        delete[] this->commands;
        this->commands = NULL;
    }
    this->materialTable.free();
    this->commandCount = 0;
}

void GolModelBase::readCommands(GolFileParser* file) {
    s32 refStack[10];
    u32 loopIdx;
    s32 cmdIdx;
    s32 dirty;
    u32 refDepth;
    s32 startIdx;
    u32 count;
    u32 numVerts;

    s32 arrayCount = file->beginArray();
    this->commandCount = arrayCount;

    Heap_PushId(gModelHeap);
    this->commands = new u32[this->commandCount];
    Heap_PopId();

    if (this->commands == NULL) {
        __assert("", NULL, 0, NULL);
    }
    dirty = 0;
    refDepth = dirty;
    loopIdx = 0;
    cmdIdx = dirty;

    if (this->commandCount != 0) {
        do {
            s32 token = file->nextToken();
            switch (token) {
                case GDB_LoadVertices:
                    if (dirty != 0) {
                        cmdIdx++;
                        dirty = 0;
                    }
                    numVerts = file->readInt();
                    if (numVerts >= VERTEX_CACHE_SIZE) {
                        file->parseError(PARSEERR_UNSUPPORTED);
                    }
                    startIdx = file->readInt();
                    count = file->readInt();
                    if (numVerts + count > VERTEX_CACHE_SIZE) {
                        file->parseError(PARSEERR_UNSUPPORTED);
                    }
                    this->commands[cmdIdx] = MODELCMD_VERTICES;
                    this->commands[cmdIdx] |= (numVerts & 0x3F) << 22;
                    this->commands[cmdIdx] |= ((count - 1) & 0x3F) << 16;
                    this->commands[cmdIdx] |= startIdx & 0xFFFF;
                    cmdIdx++;
                    break;
                case GDB_Faces:
                    if (dirty != 0) {
                        cmdIdx++;
                        dirty = 0;
                    }
                    startIdx = file->readInt();
                    count = file->readInt();
                    if (count >= 256) {
                        file->parseError(PARSEERR_UNSUPPORTED);
                    }
                    this->commands[cmdIdx] = MODELCMD_FACES;
                    this->commands[cmdIdx] |= (count & 0xFFF) << 16;
                    this->commands[cmdIdx] |= startIdx & 0xFFFF;
                    cmdIdx++;
                    break;
                case GDB_PushBone:
                    startIdx = file->readInt();
                    if (refDepth >= 10) {
                        file->parseError(PARSEERR_UNEXPECTED_KEYWORD);
                    }
                    refStack[refDepth] = startIdx;
                    refDepth++;
                    this->commands[cmdIdx] = MODELCMD_BONE;
                    this->commands[cmdIdx] |= startIdx & 0xFFFFFF;
                    dirty = 1;
                    break;
                case GDB_PopBone:
                    if (refDepth == 0) {
                        file->parseError(PARSEERR_UNEXPECTED_KEYWORD);
                    }
                    refDepth--;
                    this->commands[cmdIdx] = MODELCMD_BONE;
                    this->commands[cmdIdx] |= refStack[refDepth - 1] & 0xFFFFFF;
                    dirty = 1;
                    break;
                case GDB_Bone:
                    startIdx = file->readInt();
                    this->commands[cmdIdx] = MODELCMD_BONE;
                    this->commands[cmdIdx] |= startIdx & 0xFFFFFF;
                    dirty = 1;
                    break;
                case GDB_Material:
                    if (dirty != 0) {
                        cmdIdx++;
                        dirty = 0;
                    }
                    startIdx = file->readInt();
                    this->commands[cmdIdx] = MODELCMD_MATERIAL;
                    this->commands[cmdIdx] |= startIdx & 0xFFFFFF;
                    cmdIdx++;
                    break;
                default:
                    file->parseError(PARSEERR_SYNTAX);
                    break;
            }
            loopIdx++;
        } while (loopIdx < this->commandCount);
    }

    // the duplicated assignment gives the ROM's register allocation
    if (file->nextToken() != TOKEN_CLOSE_BRACE) {
        file->parseError(PARSEERR_EXPECTED_CLOSE_BRACE);
        this->commandCount = cmdIdx;
    } else {
        this->commandCount = cmdIdx;
    }
}

void GolModelBase::computePlanes() {
    Vec3f edge1;
    Vec3f edge2;
    Vec3f normal;
    Vec3f* sp40;
    Vec3f* vertBase;
    u32 cmdIdx;

    vertBase = NULL;
    if (this->facePlanes != NULL) {
        delete[] this->facePlanes;
    }

    Heap_PushId(gModelHeap);
    this->facePlanes = new GolFacePlane[this->faces->count];
    Heap_PopId();

    if (this->facePlanes == NULL) {
        __assert("", NULL, 0, NULL);
    }

    cmdIdx = 0;
    sp40 = this->vertexArray->positions;

    u32 startVertex;
    for (; cmdIdx < this->commandCount; cmdIdx++) {
        u32 cmd = this->commands[cmdIdx];
        u32 masked = cmd & MODELCMD_KIND;
        // this dead reference keeps MODELCMD_FACES in a register, as in the ROM
        u32 unused = masked + MODELCMD_FACES;
        (void)unused;

        switch (masked) {
            case 0: {
                startVertex = MODELCMD_INDEX(cmd);
                vertBase = &sp40[startVertex];
                continue;
            }
            case MODELCMD_FACES: {
                u32 vertexCount = MODELCMD_FACE_COUNT(cmd);
                startVertex = MODELCMD_INDEX(cmd);
                u32 i = 0;
                Vec3f* e1 = &edge1;

                while (i < vertexCount) {
                    s32 faceIdx = startVertex + i;
                    GdbModelIndexArray::Indices* entry = &this->faces->triangles[faceIdx];

                    u8 idxA = entry->a;
                    u8 idxB = entry->b;
                    u8 idxC = entry->c;

                    Vec3f* vertA = &vertBase[idxA];
                    Vec3f* vertB = &vertBase[idxB];
                    Vec3f* vertC = &vertBase[idxC];

                    edge1.x = vertA->x - vertB->x;
                    edge1.y = vertA->y - vertB->y;
                    edge1.z = vertA->z - vertB->z;

                    edge2.x = vertC->x - vertB->x;
                    edge2.y = vertC->y - vertB->y;
                    edge2.z = vertC->z - vertB->z;

                    f32 nx = edge2.y * e1->z - edge2.z * e1->y;
                    f32 ny = edge2.z * edge1.x - edge2.x * e1->z;
                    f32 nz = edge2.x * e1->y - edge2.y * edge1.x;
                    normal.x = nx;
                    normal.y = ny;
                    normal.z = nz;

                    vec3_normalize(&normal, &normal);

                    GolFacePlane* plane = &this->facePlanes[faceIdx];
                    plane->normal.x = normal.x;
                    plane->normal.y = normal.y;
                    plane->normal.z = normal.z;
                    plane->distance = -(normal.x * vertB->x + normal.y * vertB->y + normal.z * vertB->z);

                    i++;
                }
                break;
            }
            case MODELCMD_END: {
                cmdIdx = this->commandCount;
                continue;
            }
        }
    }
}

void GolModelBase::computeBounds(Vec3f* center, f32* radius, f32 scale) {
    Vec3f bmin;
    Vec3f bmax;
    Vec3f tmpVec;
    s32 vertRangeCount;
    u32* cmdPtr;
    u32* cmdEnd;
    u32 cmd;
    u32 startIdx, endIdx;
    s32 n;
    f32 maxDistSq;
    u32 kind;

    bmin.x = 1e37f;
    bmin.y = 1e37f;
    bmin.z = 1e37f;
    bmax.x = -1e37f;
    bmax.y = -1e37f;
    bmax.z = -1e37f;

    cmdPtr = this->commands;
    cmdEnd = &cmdPtr[this->commandCount];
    vertRangeCount = 0;

    for (; cmdPtr < cmdEnd; cmdPtr++) {
        cmd = *cmdPtr;
        if ((cmd & MODELCMD_KIND) == MODELCMD_VERTICES) {
            n = MODELCMD_VERTEX_COUNT(cmd);
            startIdx = MODELCMD_INDEX(cmd);
            endIdx = startIdx + n;
            for (; startIdx < endIdx; startIdx++) {
                this->positions->getPosition(startIdx, &tmpVec);
                if (tmpVec.x < bmin.x)
                    bmin.x = tmpVec.x;
                if (tmpVec.x > bmax.x)
                    bmax.x = tmpVec.x;
                if (tmpVec.y < bmin.y)
                    bmin.y = tmpVec.y;
                if (tmpVec.y > bmax.y)
                    bmax.y = tmpVec.y;
                if (tmpVec.z < bmin.z)
                    bmin.z = tmpVec.z;
                if (tmpVec.z > bmax.z)
                    bmax.z = tmpVec.z;
            }
            vertRangeCount++;
        } else if ((cmd & MODELCMD_KIND) == MODELCMD_END) {
            break;
        }
    }

    if (vertRangeCount != 0) {
        center->x = (bmax.x + bmin.x) * 0.5f;
        center->y = (bmax.y + bmin.y) * 0.5f;
        center->z = (bmax.z + bmin.z) * 0.5f;

        maxDistSq = -1e37f;

        cmdPtr = this->commands;
        cmdEnd = &cmdPtr[this->commandCount];

        for (; cmdPtr < cmdEnd; cmdPtr++) {
            cmd = *cmdPtr;
            // separate temporaries give the ROM's CSE and register allocation
            kind = cmd & MODELCMD_KIND;
            n = cmd >> 16;
            if (kind == 0) {
                n = (n & 0x3F) + 1;
                startIdx = MODELCMD_INDEX(cmd);
                endIdx = startIdx + n;
                for (; startIdx < endIdx; startIdx++) {
                    f32 dx, dy, dz, distSq;
                    this->positions->getPosition(startIdx, &tmpVec);
                    dx = tmpVec.x - center->x;
                    dy = tmpVec.y - center->y;
                    dz = tmpVec.z - center->z;
                    distSq = dx * dx + dy * dy + dz * dz;
                    if (distSq > maxDistSq)
                        maxDistSq = distSq;
                }
            } else if (kind == MODELCMD_END) {
                break;
            }
        }

        this->halfExtent.x = bmax.x - center->x;
        this->halfExtent.y = bmax.y - center->y;
        this->halfExtent.z = bmax.z - center->z;

        center->x *= scale;
        center->y *= scale;
        center->z *= scale;

        *radius = sqrtf(maxDistSq) * scale;
    }
}

void GolModelBase::mirrorY() {
    GdbModelIndexArray* faces = NULL;
    GdbVertexArray* verts = NULL;
    u32 count;
    u32 i;
    this->getVertexArray(&verts);
    count = verts->numVertices;
    i = 0;
    if (count != 0) {
        do {
            Vec3f tmp;
            verts->getPosition(i, &tmp);
            tmp.y = -tmp.y;
            verts->setPosition(i, &tmp);
            i++;
        } while (i < count);
    }
    this->markDirtyAndBound(1, 1);
    this->getIndexArray(&faces);
    count = faces->count;
    i = 0;
    while (1) {
        if (i >= count) {
            break;
        }
        GdbModelIndexArray::Indices* entry = &faces->triangles[i];
        u8 a = entry->b;
        u8 b = entry->c;
        entry->b = b;
        entry->c = a;
        i++;
    }
    this->markDirty(1);
}

GolModelBase::GolModelBase() {
    positions = NULL;
    vertexArray = NULL;
    this->faces = NULL;
    facePlanes = NULL;
    this->commandCount = 0;
    commands = NULL;
    boundCenter.x = 0;
    boundCenter.y = 0;
    boundCenter.z = 0;
    dirtyFlags = 0;
    halfExtent.x = 0;
    halfExtent.y = 0;
    halfExtent.z = 0;
    boundRadius = 5e36f;
    this->scale = 1.0f;
}

GolModelBase::~GolModelBase() {
    this->free();
}

void GolModelBase::allocFacesAndCommands(s32 faceCount, u32 commandCount) {
    this->commandCount = commandCount;
    Heap_PushId(gModelHeap);
    this->faces = new GdbModelIndexArray();
    this->commands = new u32[this->commandCount];
    Heap_PopId();
    if (this->faces == NULL) {
        __assert("", NULL, 0, NULL);
    }
    this->faces->allocate(faceCount);
    if (this->commands == NULL) {
        __assert("", NULL, 0, NULL);
    }
    this->commands[0] = MODELCMD_END;
}

void GolModelBase::readIndices(GolFileParser* file) {
    if (this->faces != NULL) {
        file->parseError(PARSEERR_UNEXPECTED_KEYWORD);
    }
    Heap_PushId(gModelHeap);
    this->faces = new GdbModelIndexArray();
    Heap_PopId();
    if (this->faces == NULL) {
        __assert("", NULL, 0, NULL);
    }
    this->faces->read(file);
}

void GolModelBase::readLitVertices(GolFileParser*) {
}

void GolModelBase::getVertexArray(GdbVertexArray** out) {
    *out = this->positions;
}

void GolModelBase::markDirtyAndBound(s32 flags, s32 update) {
    this->dirtyFlags |= flags;
    if (update != 0) {
        this->computeBounds(&this->boundCenter, &this->boundRadius, this->scale);
    }
}

void GolModelBase::getIndexArray(GdbModelIndexArray** out) {
    *out = this->faces;
}

void GolModelBase::markDirty(s32 flags) {
    this->dirtyFlags |= flags;
}

void GolModelBase::readVertices(GolFileParser* file) {
    if (this->vertexArray != NULL) {
        file->parseError(PARSEERR_UNEXPECTED_KEYWORD);
    }
    Heap_PushId(gModelHeap);
    GdbVertexArray* p = new GdbVertexArray();
    this->vertexArray = p;
    this->positions = p;
    Heap_PopId();
    if (this->vertexArray == NULL) {
        __assert("", NULL, 0, NULL);
    }
    this->vertexArray->read(file);
}

void GolModelBase::adjustColors(VertexColorAdjust* op) {
    this->positions->adjustColors(op);
}

void GolModelBase::restoreColors() {
    this->positions->restoreColors();
}

void GolModelBase_SetHeap(s32 arg0) {
    gModelHeap = arg0;
}
