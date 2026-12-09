#include "common.h"
#include "types/trail.h"
#include "types/n64_model.h"
#include "types/app.h"
#include "types/render/gol_render_device.h"
#include "src/main/math.h"
#include "src/seg2/trail.h"

// Clears the trail (clear's body, inlined into release).
static inline void reset(Trail* o) {
    o->unkA8 = 0x20;
    o->platform = NULL;
    o->model = NULL;
    o->vertices = NULL;
    o->indices = NULL;
    o->indexCount = 0;
    o->vertexCount = 0;
    o->unk9C = 0;
    o->unkA0 = 0;
    o->written = 0;
    o->unkAC = 0;
    o->unkB0 = 0;
    o->unkB4 = 0;
    o->command = 0;
    o->sections = 0;
    o->width = 0;
    o->steps = 0;
    o->scale = 0;
    o->flags = 0;
    o->origin.x = 0;
    o->origin.y = 0;
    o->origin.z = 0;
    o->last.x = 0;
    o->last.y = 0;
    o->last.z = 0;
    o->jitter = NULL;
    o->colors[0].r = 0xFF;
    o->colors[1].r = 0xFF;
    o->colors[2].r = 0xFF;
    o->colors[0].g = 0xFF;
    o->colors[1].g = 0xFF;
    o->colors[2].g = 0xFF;
    o->colors[0].b = 0xFF;
    o->colors[1].b = 0xFF;
    o->colors[2].b = 0xFF;
    o->colors[0].a = 0xFF;
    o->colors[1].a = 0xFF;
    o->colors[2].a = 0xFF;
}

// The strip indices joining the last two rows (writeIndices's body).
static inline void stripIndices(Trail* o) {
    u32 i = 0;
    GdbModelIndexArray::Indices* t = &o->indices[o->unkB4];
    u8* p;
    s32 a;
    s32 b;

    o->unkB4 += o->width * 2;
    if (o->width - 1 != 0) {
        p = &t->a;
        do {
            t += 2;
            a = o->unkA0 + i;
            b = o->unk9C + i;
            p[2] = a;
            p[1] = b + 1;
            p[0] = b;
            p += 4;
            p[2] = a;
            p[1] = a + 1;
            p[0] = b + 1;
            i++;
            p += 4;
        } while (i < o->width - 1);
    }
    a = o->unkA0 + i;
    t[0].c = a;
    b = o->unk9C + i;
    t[0].a = b;
    t[0].b = o->unk9C;
    t++;
    t->c = a;
    t->b = o->unkA0;
    t->a = o->unk9C;
}

// A straight segment to `p` (addLine's body).
static inline void straightSegment(Trail* o, Vec3f* p) {
    Vec3f q;
    Vec3f d;

    d.x = p->x - o->origin.x;
    d.y = p->y - o->origin.y;
    d.z = p->z - o->origin.z;
    o->entity.worldToLocalDir(&d, &q);
    o->writeRow(&q, &o->colors[0], 0);
    o->writeIndices();
    o->last = q;
}

#ifdef NON_MATCHING
// Builds the trail's model from `params`: `sections` segments of `steps` points `width` wide.
void Trail::build(TrailParams* params) {  // differs: the batch size and the counts are in other registers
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
    curveLift = params->unk4C * s;
    curveBulge = params->unk50 * s;
    for (i = 0; i < width; i++) {
        offsets[i][0] = params->offsets[i][0];
        offsets[i][1] = params->offsets[i][1];
    }
    n = (sections * steps + 1) * width;
    batch = n / (0x20 - width * 2);
    vertexCount = n;
    indexCount = sections * steps * width * 2;
    model = platform->createModel();
    model->create(params->device, 1, vertexCount, indexCount, batch * 2 + 4, 1);
    entity.setModel(model, 1e37f);
    model->materialTable.setMaterial(0, params->material);
    model->scale = 0.03125f;
    entity.halfExtent = -1.0f;
    entity.scale = 1.0f;
}
#else
INCLUDE_ASM("src/seg2/trail", build__5TrailP11TrailParams);
#endif

INCLUDE_RODATA("src/seg2/trail", D_800BC6B0);

#ifdef NON_MATCHING
// Starts the trail at `pos`, facing `dir`.
void Trail::start(Vec3f* pos, Vec3f* dir) {  // differs: the command list's stores are ordered differently
    Vec3f up = {0.0f, 0.0f, 1.0f};
    GdbModelIndexArray* idx;
    N64Model* m;
    s32 c;

    model->getVertexArray(&vertices);
    model->getIndexArray(&idx);
    m = model;
    command = 0;
    c = command;
    unkA0 = 0;
    unkB4 = 0;
    written = 0;
    unkAC = 0;
    unkB0 = 0;
    unk9C = -width;
    unkA8 = 0x20;
    indices = idx->unk8;
    command = c + 1;
    flags &= ~1;
    m->commands[c] = 0x40000000;
    m->dirtyFlags = 1;
    origin.x = pos->x;
    origin.y = pos->y;
    last.x = 0;
    last.y = 0;
    last.z = 0;
    origin.z = pos->z;
    writeRow(&last, &colors[0], 0);
    entity.setPosition(pos);
    entity.setOrientation(dir, &up);
}
#else
INCLUDE_ASM("src/seg2/trail", start__5TrailP5Vec3fT1);
#endif

#ifdef NON_MATCHING
// Writes a row of `width` points around `p` (in the entity's space, plus `jitter[row]` while
// flag 2 is set) with `color`, starting a new batch of vertices when this one is full.
void Trail::writeRow(Vec3f* p, ColorRGBA* color, u32 row) {  // differs: the row loops differ (jitter read through a temporary, the rows' offsets)
    Vec3f v;
    u32 i;

    if (unkA8 < unk9C + width + width) {
        writeBatch();
        if (unkA8 < 0x20) {
            unkA0 = 0;
            unkA8 = 0x20;
            unk9C = width;
        } else {
            u32 t = unk9C;
            unk9C = 0;
            unkA0 = t;
            unkA8 = t;
        }
    } else {
        unkA0 = unk9C;
        unk9C += width;
    }
    if (flags & 2) {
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
#else
INCLUDE_ASM("src/seg2/trail", writeRow__5TrailP5Vec3fP9ColorRGBAUl);
#endif

#ifdef NON_MATCHING
// Closes the batch: a vertex-load command for the vertices written since the last one, then a
// strip command for the indices.
void Trail::writeBatch() {  // differs: the command words are built with fewer loads
    s32 n = unkB4 - unkB0;
    u32 first;
    s32 count;
    s32 c;
    N64Model* m;

    if (n != 0) {
        first = unkAC;
        count = written - first;
        if (unkA8 >= 0x20 && first >= width) {
            c = command++;
            m = model;
            m->commands[c] = 0;
            m->commands[c] |= ((count + width - 1) & 0x3F) << 16;
            m->commands[c] |= (first - width) & 0xFFFF;
        } else {
            c = command++;
            m = model;
            m->commands[c] = 0;
            m->commands[c] |= ((count - 1) & 0x3F) << 16;
            m->commands[c] |= first & 0xFFFF;
        }
        m->dirtyFlags = 1;
        c = command++;
        m = model;
        m->commands[c] = 0x10000000;
        m->commands[c] |= (n & 0xFFF) << 16;
        m->commands[c] |= unkB0 & 0xFFFF;
        m->dirtyFlags = 1;
        unkAC = written;
        unkB0 = unkB4;
    }
}
#else
INCLUDE_ASM("src/seg2/trail", writeBatch__5Trail);
#endif

INCLUDE_RODATA("src/seg2/trail", D_800BC6C4);

#ifdef NON_MATCHING
// Adds a curved segment to `p`: from the last point through a control point to its side
// (`side`: which colour and offset), in `steps` rows.
void Trail::addCurve(Vec3f* p, s32 side) {  // differs: draft from the control flow (curve control point, stack layout)
    Vec3f mid;
    Vec3f ctrl;
    Vec3f a;
    Vec3f b;
    Vec3f q;
    Vec3f d;
    f32 n[2];
    ColorRGBA ca;
    ColorRGBA cb;
    ColorRGBA cside;
    ColorRGBA cq;
    f32 h;
    f32 t;
    u32 i;

    if (steps < 2) {
        straightSegment(this, p);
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
        cside = colors[2];
        h = -curveLift;
    }
    vec2_normalize(n, n);
    ctrl.y = mid.y + h;
    ctrl.x = mid.x + n[0] * curveBulge;
    t = 0.0f;
    ctrl.z = mid.z + n[1] * curveBulge;
    for (i = 0; i < steps - 1; i++) {
        t += stepSize;
        lerpPoint(&last, &ctrl, &colors[0], &cside, t, &a, &ca);
        lerpPoint(&ctrl, &q, &cside, &colors[0], t, &b, &cb);
        lerpPoint(&a, &b, &ca, &cb, t, &d, &cq);
        writeRow(&d, &cq, i);
        stripIndices(this);
    }
    writeRow(&q, &colors[0], i);
    stripIndices(this);
    last.x = q.x;
    last.y = q.y;
    last.z = q.z;
}
#else
INCLUDE_ASM("src/seg2/trail", addCurve__5TrailP5Vec3fl);
#endif

void Trail::clearJitter() {
    jitter = NULL;
    flags &= ~2;
}

void Trail::setJitter(Vec3f* j) {
    jitter = j;
    flags |= 2;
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

// Draws the trail once it has started.
void Trail::draw(GolRenderDevice* dev) {
    if (flags & 1) {
        dev->drawModel(&entity);
    }
}

void Trail::setColors(const ColorRGBA* a, const ColorRGBA* b, const ColorRGBA* c) {
    colors[0] = *a;
    colors[1] = *b;
    colors[2] = *c;
}

#ifdef NON_MATCHING
void Trail::writeIndices() {  // differs: the index loop keeps fewer pointers
    stripIndices(this);
}
#else
INCLUDE_ASM("src/seg2/trail", writeIndices__5Trail);
#endif

// Ends the trail: closes the batch with an end command and resets the model's arrays.
void Trail::end() {
    if (unkB4 != 0) {
        N64Model* m;
        writeBatch();
        m = model;
        m->commands[command] = 0x60000000;
        m->dirtyFlags = 1;
        flags |= 1;
    }
    model->markDirty(0);
    model->markDirtyAndBound(0, 0);
}

void Trail::addLine(Vec3f* p) {
    straightSegment(this, p);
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
    reset(this);
}

void Trail::clear() {
    reset(this);
}

Trail::~Trail() {
    release();
}

Trail::Trail() {
    clear();
}
