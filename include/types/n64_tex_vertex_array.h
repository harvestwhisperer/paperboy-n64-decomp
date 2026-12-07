#ifndef N64_TEX_VERTEX_ARRAY_H
#define N64_TEX_VERTEX_ARRAY_H

#include "types/n64_vertex_array.h"

class GolFileParser;

struct N64TexVertexArray : N64VertexArray {
    N64TexVertexArray();

    void read(GolFileParser* parser);
    void allocate(s32 newCount);
    void free(void);
    void getPosition(s32 index, Vec3f* out);
    void getTexCoord(s32 index, Vec3f* out);
    void getNormal(s32 index, Vec3f* out);
    void getColor(s32 index, u8* out);
    void setPosition(s32 index, Vec3f* src);
    void setTexCoord(s32 index, Vec3f* src);
    void setNormal(s32 index, Vec3f* src);
    void setColor(s32 index, u8* src);
};

#endif
