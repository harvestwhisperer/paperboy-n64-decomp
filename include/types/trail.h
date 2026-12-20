#ifndef TRAIL_H
#define TRAIL_H

#include "common.h"
#include "types/gol_model_entity.h"
#include "types/gdb_vertex_array.h"
#include "types/gdb_model_index_array.h"
#include "types/surface/color.h"

class N64Platform;
struct N64Model;
class GolRenderDevice;
class GolMaterial;

// What Trail::build builds a trail from.
struct TrailParams {
    /* 0x00 */ N64Platform* platform;
    /* 0x04 */ GolRenderDevice* device;
    /* 0x08 */ GolMaterial* material;
    /* 0x0C */ s32 sections;
    /* 0x10 */ u32 width;         // points across the trail
    /* 0x14 */ u32 steps;         // points along a curved segment (0: 1)
    /* 0x18 */ f32 scale;
    /* 0x1C */ f32 offsets[6][2]; // y/z offsets of the points across
    /* 0x4C */ f32 curveLift;
    /* 0x50 */ f32 curveBulge;
};

// Trail::flags bits.
#define TRAIL_STARTED 0x1
#define TRAIL_JITTER 0x2        // `jitter` applies

// trail: a trail (a ribbon of strips) drawn with a model built at run time: its points are
// written into the model's vertex array and its strips into the command list as the owner
// moves (TrackObj::trail of the type-0x70000 effects; built by track_obj_manager).
struct Trail {
    /* 0x000 */ N64Platform* platform;
    /* 0x004 */ N64Model* model;
    /* 0x008 */ GdbVertexArray* vertices;
    /* 0x00C */ GdbModelIndexArray::Indices* indices;
    /* 0x010 */ GolModelEntity entity;
    /* 0x094 */ u32 indexCount;
    /* 0x098 */ u32 vertexCount;
    /* 0x09C */ u32 curRow;         // first vertex of the current section
    /* 0x0A0 */ u32 prevRow;         // first vertex of the previous section
    /* 0x0A4 */ u32 written;       // vertices written
    /* 0x0A8 */ u32 batchLimit;         // where the batch must end
    /* 0x0AC */ u32 batchVert;
    /* 0x0B0 */ s32 batchTri;
    /* 0x0B4 */ s32 trisWritten;         // triangles written
    /* 0x0B8 */ s32 command;       // next command-list word
    /* 0x0BC */ s32 sections;
    /* 0x0C0 */ u32 width;
    /* 0x0C4 */ u32 steps;
    /* 0x0C8 */ f32 stepSize;      // 1 / steps
    /* 0x0CC */ f32 scale;
    /* 0x0D0 */ f32 offsets[6][2];
    /* 0x100 */ Vec3f origin;
    /* 0x10C */ Vec3f last;        // the last point, in the entity's space
    /* 0x118 */ ColorRGBA colors[3];
    /* 0x124 */ s32 flags;         // TRAIL_*
    /* 0x128 */ Vec3f* jitter;
    /* 0x12C */ f32 curveLift;
    /* 0x130 */ f32 curveBulge;
    /* 0x134 */ s32 unk134;

    void build(TrailParams* params);
    void start(Vec3f* pos, Vec3f* dir);
    void writeRow(Vec3f* p, ColorRGBA* color, u32 row);
    void writeBatch();
    void addCurve(Vec3f* p, s32 side);
    void clearJitter();
    void setJitter(Vec3f* jitter);
    void lerpPoint(Vec3f* a, Vec3f* b, ColorRGBA* ca, ColorRGBA* cb, f32 t, Vec3f* out, ColorRGBA* cout);
    void draw(GolRenderDevice* dev);
    void setColors(const ColorRGBA* a, const ColorRGBA* b, const ColorRGBA* c);
    void writeIndices();
    void end();
    void addLine(Vec3f* p);
    void release();
    void clear();
    ~Trail();
    Trail();
};
SIZE_ASSERT(Trail, 0x138);

#endif
