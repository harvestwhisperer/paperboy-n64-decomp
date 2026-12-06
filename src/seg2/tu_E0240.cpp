#include "common.h"
#include "types/unk_80119048.h"
#include "types/unk_80002C58.h"
#include "types/app.h"
#include "types/render/gol_render_device.h"
#include "src/main/tu_E2C0.h"
#include "src/seg2/tu_E0240.h"

// Clears the trail (func_80118F60's body, inlined into func_80118E6C).
static inline void reset(Unk_80119048* o) {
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

// The strip indices joining the last two rows (func_80118C74's body).
static inline void stripIndices(Unk_80119048* o) {
    u32 i = 0;
    GdbModelIndexArray::Indices* t = &o->indices[o->unkB4];
    u8* p;
    s32 a;
    s32 b;

    o->unkB4 += o->width * 2;
    if (o->width - 1 != 0) {
        p = &t->unk1;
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
    t[0].unk3 = a;
    b = o->unk9C + i;
    t[0].unk1 = b;
    t[0].unk2 = o->unk9C;
    t++;
    t->unk3 = a;
    t->unk2 = o->unkA0;
    t->unk1 = o->unk9C;
}

// A straight segment to `p` (func_80118DD8's body).
static inline void straightSegment(Unk_80119048* o, Vec3f* p) {
    Vec3f q;
    Vec3f d;

    d.x = p->x - o->origin.x;
    d.y = p->y - o->origin.y;
    d.z = p->z - o->origin.z;
    o->entity.vfunc15(&d, &q);
    o->func_801181C4(&q, &o->colors[0], 0);
    o->func_80118C74();
    o->last = q;
}


#ifdef NON_MATCHING
// Builds the trail's model from `params`: `sections` segments of `steps` points `width` wide.
void Unk_80119048::func_80117E60(Unk_80119048_Params* params) {  // differs: the batch size and the counts are in other registers
    u32 i;
    u32 n;
    u32 batch;

    if (model != NULL) {
        func_80118E6C();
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
    unk12C = params->unk4C * s;
    unk130 = params->unk50 * s;
    for (i = 0; i < width; i++) {
        offsets[i][0] = params->offsets[i][0];
        offsets[i][1] = params->offsets[i][1];
    }
    n = (sections * steps + 1) * width;
    batch = n / (0x20 - width * 2);
    vertexCount = n;
    indexCount = sections * steps * width * 2;
    model = platform->vfunc5();
    model->vfunc9(params->device, 1, vertexCount, indexCount, batch * 2 + 4, 1);
    entity.vfunc21(model, 1e37f);
    model->materialTable.func_80021528(0, params->material);
    model->unk40 = 0.03125f;
    entity.halfExtent = -1.0f;
    entity.scale = 1.0f;
}
#else
INCLUDE_ASM("src/seg2/tu_E0240", func_80117E60);
#endif

INCLUDE_RODATA("src/seg2/tu_E0240", D_800BC6B0);

#ifdef NON_MATCHING
// Starts the trail at `pos`, facing `dir`.
void Unk_80119048::func_80118058(Vec3f* pos, Vec3f* dir) {  // differs: the command list's stores are ordered differently
    Vec3f up = {0.0f, 0.0f, 1.0f};
    GdbModelIndexArray* idx;
    Unk_80002C58* m;
    s32 c;

    model->vfunc11(&vertices);
    model->vfunc13(&idx);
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
    m->unk20[c] = 0x40000000;
    m->unk44 = 1;
    origin.x = pos->x;
    origin.y = pos->y;
    last.x = 0;
    last.y = 0;
    last.z = 0;
    origin.z = pos->z;
    func_801181C4(&last, &colors[0], 0);
    entity.vfunc3(pos);
    entity.vfunc16(dir, &up);
}
#else
INCLUDE_ASM("src/seg2/tu_E0240", func_80118058);
#endif

#ifdef NON_MATCHING
// Writes a row of `width` points around `p` (in the entity's space, plus `jitter[row]` while
// flag 2 is set) with `color`, starting a new batch of vertices when this one is full.
void Unk_80119048::func_801181C4(Vec3f* p, ColorRGBA* color, u32 row) {  // differs: the row loops differ (jitter read through a temporary, the rows' offsets)
    Vec3f v;
    u32 i;

    if (unkA8 < unk9C + width + width) {
        func_80118458();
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
            vertices->vfunc10(written, &v);
            vertices->vfunc13(written++, (u8*)color);
        }
    } else {
        for (i = 0; i < width; i++) {
            v.x = p->x;
            v.y = p->y + offsets[i][0];
            v.z = p->z + offsets[i][1];
            v.x *= 32.0f;
            v.y *= 32.0f;
            v.z *= 32.0f;
            vertices->vfunc10(written, &v);
            vertices->vfunc13(written++, (u8*)color);
        }
    }
}
#else
INCLUDE_ASM("src/seg2/tu_E0240", func_801181C4);
#endif

#ifdef NON_MATCHING
// Closes the batch: a vertex-load command for the vertices written since the last one, then a
// strip command for the indices.
void Unk_80119048::func_80118458() {  // differs: the command words are built with fewer loads
    s32 n = unkB4 - unkB0;
    u32 first;
    s32 count;
    s32 c;
    Unk_80002C58* m;

    if (n != 0) {
        first = unkAC;
        count = written - first;
        if (unkA8 >= 0x20 && first >= width) {
            c = command++;
            m = model;
            m->unk20[c] = 0;
            m->unk20[c] |= ((count + width - 1) & 0x3F) << 16;
            m->unk20[c] |= (first - width) & 0xFFFF;
        } else {
            c = command++;
            m = model;
            m->unk20[c] = 0;
            m->unk20[c] |= ((count - 1) & 0x3F) << 16;
            m->unk20[c] |= first & 0xFFFF;
        }
        m->unk44 = 1;
        c = command++;
        m = model;
        m->unk20[c] = 0x10000000;
        m->unk20[c] |= (n & 0xFFF) << 16;
        m->unk20[c] |= unkB0 & 0xFFFF;
        m->unk44 = 1;
        unkAC = written;
        unkB0 = unkB4;
    }
}
#else
INCLUDE_ASM("src/seg2/tu_E0240", func_80118458);
#endif

INCLUDE_RODATA("src/seg2/tu_E0240", D_800BC6C4);

#ifdef NON_MATCHING
// Adds a curved segment to `p`: from the last point through a control point to its side
// (`side`: which colour and offset), in `steps` rows.
void Unk_80119048::func_801185F4(Vec3f* p, s32 side) {  // differs: draft from the control flow (curve control point, stack layout)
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
    entity.vfunc15(&d, &q);
    mid.x = (q.x + last.x) * 0.5f;
    mid.y = (q.y + last.y) * 0.5f;
    mid.z = (q.z + last.z) * 0.5f;
    if (side) {
        n[0] = last.z - q.z;
        n[1] = q.x - last.x;
        h = unk12C;
        cside = colors[1];
    } else {
        n[0] = q.z - last.z;
        n[1] = last.x - q.x;
        cside = colors[2];
        h = -unk12C;
    }
    vec2_normalize(n, n);
    ctrl.y = mid.y + h;
    ctrl.x = mid.x + n[0] * unk130;
    t = 0.0f;
    ctrl.z = mid.z + n[1] * unk130;
    for (i = 0; i < steps - 1; i++) {
        t += stepSize;
        func_80118AC0(&last, &ctrl, &colors[0], &cside, t, &a, &ca);
        func_80118AC0(&ctrl, &q, &cside, &colors[0], t, &b, &cb);
        func_80118AC0(&a, &b, &ca, &cb, t, &d, &cq);
        func_801181C4(&d, &cq, i);
        stripIndices(this);
    }
    func_801181C4(&q, &colors[0], i);
    stripIndices(this);
    last.x = q.x;
    last.y = q.y;
    last.z = q.z;
}
#else
INCLUDE_ASM("src/seg2/tu_E0240", func_801185F4);
#endif

void Unk_80119048::func_80118A94() {
    jitter = NULL;
    flags &= ~2;
}

void Unk_80119048::func_80118AAC(Vec3f* j) {
    jitter = j;
    flags |= 2;
}

// Interpolates the point and the colour between `a` and `b` by `t`.
void Unk_80119048::func_80118AC0(Vec3f* a, Vec3f* b, ColorRGBA* ca, ColorRGBA* cb, f32 t, Vec3f* out, ColorRGBA* cout) {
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
void Unk_80119048::func_80118BFC(GolRenderDevice* dev) {
    if (flags & 1) {
        dev->vfunc35(&entity);
    }
}

void Unk_80119048::func_80118C3C(const ColorRGBA* a, const ColorRGBA* b, const ColorRGBA* c) {
    colors[0] = *a;
    colors[1] = *b;
    colors[2] = *c;
}

#ifdef NON_MATCHING
void Unk_80119048::func_80118C74() {  // differs: the index loop keeps fewer pointers
    stripIndices(this);
}
#else
INCLUDE_ASM("src/seg2/tu_E0240", func_80118C74);
#endif

// Ends the trail: closes the batch with an end command and resets the model's arrays.
void Unk_80119048::func_80118D38() {
    if (unkB4 != 0) {
        Unk_80002C58* m;
        func_80118458();
        m = model;
        m->unk20[command] = 0x60000000;
        m->unk44 = 1;
        flags |= 1;
    }
    model->vfunc14(0);
    model->vfunc12(0, 0);
}

void Unk_80119048::func_80118DD8(Vec3f* p) {
    straightSegment(this, p);
}

// Gives the model back to the platform and clears the trail.
void Unk_80119048::func_80118E6C() {
    if (platform != NULL) {
        if (model == NULL) {
            platform = NULL;
        } else {
            platform->vfunc18(model);
            model = NULL;
            platform = NULL;
        }
    }
    reset(this);
}

void Unk_80119048::func_80118F60() {
    reset(this);
}

Unk_80119048::~Unk_80119048() {
    func_80118E6C();
}

asm(".globl func_80119004\n.set func_80119004, _._12Unk_80119048\n");

Unk_80119048::Unk_80119048() {
    func_80118F60();
}
