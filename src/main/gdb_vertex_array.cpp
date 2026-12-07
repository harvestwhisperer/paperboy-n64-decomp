#include "common.h"
#include "types/gdb_vertex_array.h"
#include "types/gol_file_parser.h"
#include "src/main/gdb_vertex_array.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

s32 gVertexArrayHeapId = -1;

// Classifies a box (min xyz, max xyz) against the six frustum planes: 0 outside, 1 crossing,
// 2 inside.
s32 Frustum_TestBox(FrustumData* frustum, f32* box) {
    f32(*plane)[4] = frustum->planes;
    f32(*end)[4] = frustum->planes + 6;
    s32 bits = 0;

    if (plane < end) {
        f32 x0 = box[0];
        f32 y0 = box[1];
        f32 z0 = box[2];
        f32 x1 = box[3];
        f32 y1 = box[4];
        f32 z1 = box[5];

        do {
            f32 A = (*plane)[0];
            f32 B = (*plane)[1];
            f32 C = (*plane)[2];
            f32 D = (*plane)[3];

            f32 Ax0 = A * x0;
            f32 By0 = B * y0;
            f32 Cz0 = C * z0 + D;
            f32 Ax1 = A * x1;
            f32 By1 = B * y1;
            f32 Cz1 = C * z1 + D;

            s32 count = 0;

            f32 sum = By0 + Cz0;
            if (sum + Ax0 < 0.0f) {
                bits |= 0x01;
                count++;
            }
            if (sum + Ax1 < 0.0f) {
                bits |= 0x02;
                count++;
            }

            sum = Ax0 + By1;
            if (sum + Cz0 < 0.0f) {
                bits |= 0x04;
                count++;
            }
            if (sum + Cz1 < 0.0f) {
                bits |= 0x20;
                count++;
            }

            sum = By0 + Cz1;
            if (Ax0 + sum < 0.0f) {
                bits |= 0x08;
                count++;
            }
            if (Ax1 + sum < 0.0f) {
                bits |= 0x40;
                count++;
            }

            sum = Ax1 + By1;
            if (Cz1 + sum < 0.0f) {
                bits |= 0x10;
                count++;
            }
            if (Cz0 + sum < 0.0f) {
                bits |= 0x80;
                count++;
            }

            if (count == 8) {
                return 0;
            }
            plane++;
        } while (plane < end);
    }

    if (bits == 0) {
        return 2;
    }
    return 1;
}

// Classifies a sphere against the six frustum planes: 0 outside, 1 crossing, 2 inside.
s32 Frustum_TestSphere(FrustumData* frustum, Vec3f* point, f32 radius) {
    s32 inside = 0;
    f32(*plane)[4] = frustum->planes;
    f32(*end)[4] = frustum->planes + 6;

    while (plane < end) {
        f32 dot = (*plane)[0] * point->x + (*plane)[1] * point->y + (*plane)[2] * point->z + (*plane)[3];

        if (radius < dot) {
            inside++;
        } else if (dot < -radius) {
            return 0;
        }

        plane++;
    }

    if (inside == 6) {
        return 2;
    }
    return 1;
}

void GdbVertexArray::read(GolFileParser* parser) {
    if (unk0 != 0) {
        free();
    }
    unk0 = parser->beginArray();
    Heap_PushId(gVertexArrayHeapId);
    unk4 = new Vec3f[unk0];
    Heap_PopId();
    if (unk4 == NULL) {
        __assert("", NULL, 0, NULL);
    }
    memset(unk4, 0, unk0 * sizeof(Vec3f));
    for (u32 i = 0; i < unk0; i++) {
        unk4[i].x = parser->readFloat();
        unk4[i].y = parser->readFloat();
        unk4[i].z = parser->readFloat();
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

void GdbVertexArray::setHeapId(s32 arg0) {
    gVertexArrayHeapId = arg0;
}

void GdbVertexArray::freeNormals(void) {
}

void GdbVertexArray::restoreColors(void) {
}

void GdbVertexArray::adjustColors(VertexColorAdjust* op) {
}

void GdbVertexArray::setColor(s32, u8*) {
}

void GdbVertexArray::setNormal(s32, Vec3f*) {
}

void GdbVertexArray::setTexCoord(s32, Vec3f*) {
}

void GdbVertexArray::setPosition(s32 index, Vec3f* src) {
    unk4[index].x = src->x;
    unk4[index].y = src->y;
    unk4[index].z = src->z;
}

void GdbVertexArray::getColor(s32, u8* out) {
    out[0] = 0;
    out[1] = 0;
    out[2] = 0;
    out[3] = 0;
}

void GdbVertexArray::getNormal(s32, Vec3f* out) {
    out->x = 0;
    out->y = 0;
    out->z = 0;
}

void GdbVertexArray::getTexCoord(s32, Vec3f* out) {
    out->x = 0;
    out->y = 0;
}

void GdbVertexArray::getPosition(s32 index, Vec3f* out) {
    out->x = unk4[index].x;
    out->y = unk4[index].y;
    out->z = unk4[index].z;
}

void GdbVertexArray::free(void) {
    if (unk4 != NULL) {
        delete[] unk4;
        unk4 = NULL;
    }
}

void GdbVertexArray::allocate(s32 newCount) {
    if (unk0 != 0) {
        free();
    }
    unk0 = newCount;
    unk4 = new Vec3f[unk0];
    if (unk4 == NULL) {
        __assert("", NULL, 0, NULL);
    }
}

GdbVertexArray::~GdbVertexArray() {
    free();
}

GdbVertexArray::GdbVertexArray() {
    unk0 = 0;
    unk2 = 5;
    unk4 = NULL;
}

u16 GdbVertexArray::getType() {
    return unk2;
}

u16 GdbVertexArray::getCount() {
    return unk0;
}

s32 GdbVertexArray::hasVertices() {
    return unk0 != 0;
}

Vec3f* GdbVertexArray::getPositions() {
    return unk4;
}
