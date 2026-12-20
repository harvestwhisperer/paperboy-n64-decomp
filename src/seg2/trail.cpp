#include "common.h"
#include "types/trail.h"
#include "types/n64_model.h"
#include "types/app.h"
#include "types/render/gol_render_device.h"
#include "src/main/math.h"
#include "src/seg2/trail.h"

// Writes the command that loads `count` vertices from `first`.
#define LOAD_VERTICES(first, count) \
    do { \
        model->writeLoadVerticesCmd(command++, 0, first, count); \
    } while (0)

static inline void Entity_setScale(GolModelEntity* e, f32 scale) {
    e->halfExtent = -1.0f;
    e->scale = scale;
}

Trail::Trail() {
    clear();
}

Trail::~Trail() {
    release();
}

void Trail::clear() {
    batchLimit = VERTEX_CACHE_SIZE;
    platform = NULL;
    model = NULL;
    vertices = NULL;
    indices = NULL;
    indexCount = 0;
    vertexCount = 0;
    curRow = 0;
    prevRow = 0;
    written = 0;
    batchVert = 0;
    batchTri = 0;
    trisWritten = 0;
    command = 0;
    sections = 0;
    width = 0;
    steps = 0;
    scale = 0;
    flags = 0;
    origin.x = 0;
    origin.y = 0;
    origin.z = 0;
    last.x = 0;
    last.y = 0;
    last.z = 0;
    jitter = NULL;
    colors[0].r = 0xFF;
    colors[1].r = 0xFF;
    colors[2].r = 0xFF;
    colors[0].g = 0xFF;
    colors[1].g = 0xFF;
    colors[2].g = 0xFF;
    colors[0].b = 0xFF;
    colors[1].b = 0xFF;
    colors[2].b = 0xFF;
    colors[0].a = 0xFF;
    colors[1].a = 0xFF;
    colors[2].a = 0xFF;
}

// Builds the trail's model from `params`: `sections` segments of `steps` points `width` wide.
void Trail::build(TrailParams* params) {
    u32 i;
    u32 n;
    u32 batch;

    if (model != NULL) {
        release();
    }
    platform = params->platform;
    sections = params->sections;
    width = params->width;
    steps = params->steps;
    if (steps == 0) {
        steps = 1;
    }
    stepSize = 1.0f / (s32)steps;
    f32 s = params->scale;
    scale = s;
    curveLift = params->curveLift * s;
    curveBulge = params->curveBulge * s;
    for (i = 0; i < width; i++) {
        offsets[i][0] = params->offsets[i][0];
        offsets[i][1] = params->offsets[i][1];
    }
    indexCount = sections * steps * width * 2;
    n = (sections * steps + 1) * width;
    batch = n / (VERTEX_CACHE_SIZE - width * 2) * 2 + 4;
    vertexCount = n;
    model = platform->createModel();
    model->create(params->device, 1, vertexCount, indexCount, batch, 1);
    entity.setModel(model, 1e37f);
    model->materialTable.setMaterial(0, params->material);
    model->scale = 0.03125f;
    Entity_setScale(&entity, 1.0f);
}

// Gives the model back to the platform and clears the trail.
void Trail::release() {
    if (platform != NULL) {
        if (model == NULL) {
            platform = NULL;
        } else {
            platform->destroyModel(model);
            model = NULL;
            platform = NULL;
        }
    }
    clear();
}

// Starts the trail at `pos`, facing `dir`.
void Trail::start(Vec3f* pos, Vec3f* dir) {
    Vec3f up = {0.0f, 0.0f, 1.0f};
    GdbModelIndexArray* idx;

    model->getVertexArray(&vertices);
    model->getIndexArray(&idx);
    indices = idx->triangles;
    curRow = -width;
    command = 0;
    prevRow = 0;
    trisWritten = 0;
    written = 0;
    batchVert = 0;
    batchTri = 0;
    batchLimit = VERTEX_CACHE_SIZE;
    flags &= ~TRAIL_STARTED;
    model->writeMaterialCmd(command++, 0);
    origin.x = pos->x;
    origin.y = pos->y;
    origin.z = pos->z;
    last.x = 0;
    last.y = 0;
    last.z = 0;
    writeRow(&last, &colors[0], 0);
    entity.GolOrientedEntity::setPosition(pos);
    entity.GolOrientedEntity::setOrientation(dir, &up);
}

// Adds a straight segment to `p`.
void Trail::addLine(Vec3f* p) {
    Vec3f q;
    Vec3f d;

    d.x = p->x - origin.x;
    d.y = p->y - origin.y;
    d.z = p->z - origin.z;
    entity.worldToLocalDir(&d, &q);
    writeRow(&q, &colors[0], 0);
    writeIndices();
    last = q;
}

// Ends the trail: closes the batch with an end command and resets the model's arrays.
void Trail::end() {
    if (trisWritten != 0) {
        writeBatch();
        model->writeEndCmd(command);
        flags |= TRAIL_STARTED;
    }
    model->markDirty(0);
    model->markDirtyAndBound(0, 0);
}

// Writes a row of `width` points around `p` (in the entity's space, plus `jitter[row]` while
// TRAIL_JITTER is set) with `color`, starting a new batch of vertices when this one is full.
void Trail::writeRow(Vec3f* p, ColorRGBA* color, u32 row) {
    Vec3f v;
    u32 i;

    if (batchLimit < curRow + width + width) {
        writeBatch();
        if (batchLimit < VERTEX_CACHE_SIZE) {
            prevRow = 0;
            batchLimit = VERTEX_CACHE_SIZE;
            curRow = width;
        } else {
            prevRow = curRow;
            batchLimit = curRow;
            curRow = 0;
        }
    } else {
        prevRow = curRow;
        curRow += width;
    }
    if (flags & TRAIL_JITTER) {
        for (i = 0; i < width; i++) {
            v.x = p->x + jitter[row].x;
            v.y = p->y + offsets[i][0] + jitter[row].y;
            v.z = p->z + offsets[i][1] + jitter[row].z;
            v.x *= 32.0f;
            v.y *= 32.0f;
            v.z *= 32.0f;
            vertices->setPosition(written, &v);
            vertices->setColor(written++, (u8*)color);
        }
    } else {
        for (i = 0; i < width; i++) {
            v.x = p->x;
            v.y = p->y + offsets[i][0];
            v.z = p->z + offsets[i][1];
            v.x *= 32.0f;
            v.y *= 32.0f;
            v.z *= 32.0f;
            vertices->setPosition(written, &v);
            vertices->setColor(written++, (u8*)color);
        }
    }
}

// Closes the batch: a vertex-load command for the vertices written since the last one, then a
// strip command for the indices.
void Trail::writeBatch() {
    s32 n = trisWritten - batchTri;

    if (n != 0) {
        u32 end = written;
        u32 first = batchVert;
        u32 count = end - first;
        if (batchLimit >= VERTEX_CACHE_SIZE && first >= width) {
            LOAD_VERTICES(first - width, count + width);
        } else {
            LOAD_VERTICES(first, count);
        }
        model->writeFacesCmd(command++, batchTri, n);
        batchVert = written;
        batchTri = trisWritten;
    }
}

// The strip indices joining the last two rows.
void Trail::writeIndices() {
    u32 i;
    u32 a;
    u32 b;
    GdbModelIndexArray::Indices* t = &indices[trisWritten];
    trisWritten += width * 2;

    for (i = 0; i < width - 1; i++) {
        a = prevRow + i;
        b = curRow + i;
        t->c = a;
        t->b = b + 1;
        t->a = b;
        t++;
        t->c = a;
        t->b = a + 1;
        t->a = b + 1;
        t++;
    }
    a = prevRow + i;
    b = curRow + i;
    t->c = a;
    t->b = curRow;
    t->a = b;
    t++;
    t->c = a;
    t->b = prevRow;
    t->a = curRow;
}

// Adds a curved segment to `p`: from the last point through a control point to its side
// (`side`: which colour and offset), in `steps` rows.
void Trail::addCurve(Vec3f* p, s32 side) {
    Vec3f mid;
    Vec3f ctrl;
    Vec3f pt;
    Vec3f d;
    Vec3f b;
    f32 n[2];
    Vec3f q;
    ColorRGBA ca;
    ColorRGBA cb;
    ColorRGBA cside;
    ColorRGBA cq;
    f32 h;
    f32 t;
    u32 i;

    if (steps < 2) {
        addLine(p);
        return;
    }
    d.x = p->x - origin.x;
    d.y = p->y - origin.y;
    d.z = p->z - origin.z;
    entity.worldToLocalDir(&d, &q);
    mid.x = (q.x + last.x) * 0.5f;
    mid.y = (q.y + last.y) * 0.5f;
    mid.z = (q.z + last.z) * 0.5f;
    if (side) {
        n[0] = last.z - q.z;
        n[1] = q.x - last.x;
        h = curveLift;
        cside = colors[1];
    } else {
        n[0] = q.z - last.z;
        n[1] = last.x - q.x;
        h = -curveLift;
        cside = colors[2];
    }
    vec2_normalize(n, n);
    ctrl.x = mid.x + n[0] * curveBulge;
    ctrl.y = mid.y + h;
    ctrl.z = mid.z + n[1] * curveBulge;
    t = 0.0f;
    for (i = 0; i < steps - 1; i++) {
        t += stepSize;
        lerpPoint(&last, &ctrl, &colors[0], &cside, t, &d, &ca);
        lerpPoint(&ctrl, &q, &cside, &colors[0], t, &b, &cb);
        lerpPoint(&d, &b, &ca, &cb, t, &pt, &cq);
        writeRow(&pt, &cq, i);
        writeIndices();
    }
    writeRow(&q, &colors[0], i);
    writeIndices();
    last = q;
}

void Trail::setColors(const ColorRGBA* a, const ColorRGBA* b, const ColorRGBA* c) {
    colors[0] = *a;
    colors[1] = *b;
    colors[2] = *c;
}

// Draws the trail once it has started.
void Trail::draw(GolRenderDevice* dev) {
    if (flags & TRAIL_STARTED) {
        dev->drawModel(&entity);
    }
}

// Interpolates the point and the colour between `a` and `b` by `t`.
void Trail::lerpPoint(Vec3f* a, Vec3f* b, ColorRGBA* ca, ColorRGBA* cb, f32 t, Vec3f* out, ColorRGBA* cout) {
    Vec3f d;

    out->x = b->x - a->x;
    out->y = b->y - a->y;
    out->z = b->z - a->z;
    d.x = out->x * t;
    d.y = out->y * t;
    d.z = out->z * t;
    out->x = a->x + d.x;
    out->y = a->y + d.y;
    out->z = a->z + d.z;
    cout->r = ca->r + (s32)(t * (cb->r - ca->r));
    cout->g = ca->g + (s32)(t * (cb->g - ca->g));
    cout->b = ca->b + (s32)(t * (cb->b - ca->b));
    cout->a = ca->a + (s32)(t * (cb->a - ca->a));
}

void Trail::setJitter(Vec3f* j) {
    jitter = j;
    flags |= TRAIL_JITTER;
}

void Trail::clearJitter() {
    jitter = NULL;
    flags &= ~TRAIL_JITTER;
}
