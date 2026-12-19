#ifndef GDB_VERTEX_ARRAY_H
#define GDB_VERTEX_ARRAY_H

#include "common.h"
#include "types/vector.h"

class GolFileParser;

// How adjustColors changes a colour: each channel shifted right, then a value added (at most 255).
struct VertexColorAdjust {
    /* 0x00 */ s32 shiftR;
    /* 0x04 */ s32 shiftG;
    /* 0x08 */ s32 shiftB;
    /* 0x0C */ s32 shiftA;
    /* 0x10 */ s32 addR;
    /* 0x14 */ s32 addG;
    /* 0x18 */ s32 addB;
    /* 0x1C */ s32 addA;
};

class GdbVertexArray {
  public:
    /* 0x00 */ u16 numVertices;
    /* 0x02 */ u16 type;
    /* 0x04 */ Vec3f* positions;
    /* 0x08 */ // vtable

    GdbVertexArray();
    virtual ~GdbVertexArray();
    virtual void read(GolFileParser* parser);
    virtual void allocate(s32 newCount);
    virtual void free(void);
    virtual void freeNormals(void);
    virtual void getPosition(s32 index, Vec3f* out);
    virtual void getTexCoord(s32 index, Vec3f* out);
    virtual void getNormal(s32 index, Vec3f* out);
    virtual void getColor(s32 index, u8* out);
    virtual void setPosition(s32 index, Vec3f* src);
    virtual void setTexCoord(s32 index, Vec3f* src);
    virtual void setNormal(s32 index, Vec3f* src);
    virtual void setColor(s32 index, u8* src);
    virtual void adjustColors(VertexColorAdjust* op);
    virtual void restoreColors(void);

    u16 getType();
    u16 getCount();
    s32 hasVertices();
    Vec3f* getPositions();

    static void setHeapId(s32 arg0);
};

#endif // GDB_VERTEX_ARRAY_H
