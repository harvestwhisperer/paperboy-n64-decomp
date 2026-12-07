#include "common.h"
#include "types/game.h"
#include "types/unk_800EF238.h"
#include "types/unk_800B8BC8.h"
#include "types/unk_80111504.h"
#include "types/unk_800B4860.h"
#include "types/unk_800BC8F8.h"
#include "types/unk_800CBF94.h"
#include "types/unk_800C87D8.h"
#include "ultra_gu.h"
#include "src/main/tu_E2C0.h"
#include "src/seg2/tu_93D30.h"
#include "src/seg2/tu_94AA0.h"
#include "src/seg2/tu_98F50.h"
#include "src/seg2/tu_C2F00.h"
#include "src/seg2/tu_CA860.h"
#include "src/seg2/tu_D1840.h"
#include "src/seg2/tu_D9810.h"
#include "src/seg2/tu_B4920.h"

INCLUDE_RODATA("src/seg2/tu_B4920", D_800B85E0);

// The grid band holding y: 32 bands of 64 units over -1024..1024.
#define BAND(y) ((s32)((y) * 2.0f + 2048.0f) >> 7)

static inline f32 distance(Vec3f* a, Vec3f* b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

// Collides obj with its neighbours in this band (those whose x range can overlap its own,
// skipping pairs that share their other band unless it starts here); handles the first
// contact found. Nested calls stop at depth 6.
#ifdef NON_MATCHING
s32 Unk_800EF4EC::func_800EC540(Unk_800B8BC8* obj) {  // differs: saved registers and loop layout differ
    Vec3f normal;
    Vec3f point;
    f32 d;
    s32 r;
    Unk_800B8BC8* cur;
    Unk_801113AC* link;
    f32 x;

    point.z = 0.0f;
    point.y = 0.0f;
    point.x = 0.0f;
    depth++;
    if (depth >= 6) {
        depth--;
        return 0;
    }
    link = &obj->link;
    x = obj->func_800FA258();
    for (cur = link->nodes[parity].next; cur != NULL && !(x < cur->func_800FA2A0());
         cur = cur->link.nodes[parity].next) {
        u32 f = link->flags & cur->link.flags;
        if ((f & 0x20) && !(f & mask)) {
            continue;
        }
        d = 0.0f;
        if (func_800EF360(obj, cur, &d, &normal, &point)) {
            func_800EF3C0(obj, cur, &d, &normal, &point);
            r = 1;
            goto end;
        }
    }
    x = obj->func_800FA2A0() - 64.0f;
    for (cur = link->nodes[parity].prev; cur != NULL && !(cur->func_800FA2A0() < x);
         cur = cur->link.nodes[parity].prev) {
        u32 f = link->flags & cur->link.flags;
        if ((f & 0x20) && !(f & mask)) {
            continue;
        }
        d = 0.0f;
        if (func_800EF360(obj, cur, &d, &normal, &point)) {
            func_800EF3C0(obj, cur, &d, &normal, &point);
            r = 1;
            goto end;
        }
    }
    r = 0;
end:
    depth--;
    return r;
}
#else
INCLUDE_ASM("src/seg2/tu_B4920", func_800EC540);
#endif

// The first object of this band (other than skip) whose sphere touches the sphere (pos, radius).
#ifdef NON_MATCHING
Unk_800B8BC8* Unk_800EF4EC::func_800EC77C(Vec3f* pos, f32 radius, Unk_800B8BC8* skip) {  // differs: loop layout and register allocation differ
    Unk_800B8BC8* cur;
    Unk_800B8BC8* n;
    f32 lim;
    Vec3f p;

    if (head == NULL) {
        return NULL;
    }
    lim = (pos->x - 64.0f) - radius;
    if (skip == NULL) {
        cur = head;
        if (lim < 0.0f) {
            while ((n = cur->link.nodes[parity].next) != NULL && !(lim < n->func_800FA2A0())) {
                cur = n;
            }
        } else {
            cur = tail;
            while ((n = cur->link.nodes[parity].prev) != NULL && !(n->func_800FA2A0() < lim)) {
                cur = n;
            }
        }
    } else {
        cur = skip;
        while ((n = cur->link.nodes[parity].next) != NULL && !(lim < n->func_800FA2A0())) {
            cur = n;
        }
        while ((n = cur->link.nodes[parity].prev) != NULL && !(n->func_800FA2A0() < lim)) {
            cur = n;
        }
    }
    if (cur == NULL) {
        return NULL;
    }
    for (; cur != NULL; cur = cur->link.nodes[parity].next) {
        f32 r;
        cur->func_800FA30C(&p);
        r = cur->func_800FA2E8();
        if (pos->x + radius < p.x - r) {
            return NULL;
        }
        if (distance(pos, &p) - radius <= r && cur != skip) {
            return cur;
        }
    }
    return NULL;
}
#else
INCLUDE_ASM("src/seg2/tu_B4920", func_800EC77C);
#endif

// Moves obj to its place in this band's order after its x changed.
#ifdef NON_MATCHING
void Unk_800EF4EC::func_800EC9D4(Unk_800B8BC8* obj, s32 moved) {  // differs: the link pointers are kept in other registers; loop layout differs
    Unk_801113AC* link = &obj->link;
    Unk_800B8BC8* cur = link->nodes[parity].prev;
    Unk_800B8BC8* p;
    Unk_800B8BC8* n;
    f32 x = obj->func_800FA2A0();

    if (cur != NULL && x < cur->func_800FA2A0()) {
        p = link->nodes[parity].prev;
        n = link->nodes[parity].next;
        if (p != NULL) {
            p->link.nodes[parity].next = n;
        } else {
            head = n;
        }
        if (n == NULL) {
            tail = p;
        } else {
            n->link.nodes[parity].prev = p;
        }
        while (1) {
            Unk_801113AC* l;
            cur = cur->link.nodes[parity].prev;
            l = &obj->link;
            if (cur == NULL) {
                l->nodes[parity].next = head;
                l->nodes[parity].prev = NULL;
                head->link.nodes[parity].prev = obj;
                head = obj;
                return;
            }
            if (!(x < cur->func_800FA2A0())) {
                l->nodes[parity].prev = cur;
                l->nodes[parity].next = cur->link.nodes[parity].next;
                break;
            }
        }
    } else {
        Unk_801113AC* link2 = &obj->link;
        cur = link2->nodes[parity].next;
        if (cur == NULL || !(cur->func_800FA2A0() < x)) {
            return;
        }
        p = link2->nodes[parity].prev;
        n = link2->nodes[parity].next;
        if (p != NULL) {
            p->link.nodes[parity].next = n;
        } else {
            head = n;
        }
        if (n == NULL) {
            tail = p;
        } else {
            n->link.nodes[parity].prev = p;
        }
        while (1) {
            Unk_801113AC* l;
            cur = cur->link.nodes[parity].next;
            l = &obj->link;
            if (cur == NULL) {
                l->nodes[parity].next = NULL;
                l->nodes[parity].prev = tail;
                tail->link.nodes[parity].next = obj;
                tail = obj;
                return;
            }
            if (!(cur->func_800FA2A0() < x)) {
                l->nodes[parity].prev = cur->link.nodes[parity].prev;
                l->nodes[parity].next = cur;
                break;
            }
        }
    }
    {
        Unk_801113AC* l = &obj->link;
        l->nodes[parity].prev->link.nodes[parity].next = obj;
        l->nodes[parity].next->link.nodes[parity].prev = obj;
    }
}
#else
INCLUDE_ASM("src/seg2/tu_B4920", func_800EC9D4);
#endif

// Inserts obj in this band, ordered by its low x.
void Unk_800EF4EC::func_800ECC60(Unk_800B8BC8* obj) {
    Unk_801113AC* link = &obj->link;
    Unk_800B8BC8* cur;
    f32 x;

    if (head == NULL) {
        tail = obj;
        head = obj;
        link->nodes[parity].prev = NULL;
        link->nodes[parity].next = NULL;
        return;
    }
    cur = tail;
    x = obj->func_800FA2A0();
    while (1) {
        if (cur == NULL) {
            break;
        }
        if (cur->func_800FA2A0() < x) {
            break;
        }
        cur = cur->link.nodes[parity].prev;
    }
    if (cur == NULL) {
        link->nodes[parity].prev = NULL;
        link->nodes[parity].next = head;
        head->link.nodes[parity].prev = obj;
        head = obj;
        return;
    }
    {
        Unk_801113AC* curLink = &cur->link;
        if (curLink->nodes[parity].next == NULL) {
            link->nodes[parity].next = NULL;
            link->nodes[parity].prev = tail;
            tail->link.nodes[parity].next = obj;
            tail = obj;
            return;
        }
        link->nodes[parity].prev = cur;
        link->nodes[parity].next = curLink->nodes[parity].next;
        link->nodes[parity].prev->link.nodes[parity].next = obj;
        link->nodes[parity].next->link.nodes[parity].prev = obj;
    }
}

// Removes obj from this band.
#ifdef NON_MATCHING
void Unk_800EF4EC::func_800ECE04(Unk_800B8BC8* obj) {  // differs: register allocation in the first unlink
    Unk_8011141C* n = node(obj);
    if (n->prev != NULL) {
        n->prev->link.nodes[parity].next = n->next;
    } else {
        head = n->next;
    }
    n = node(obj);
    if (n->next != NULL) {
        n->next->link.nodes[parity].prev = n->prev;
    } else {
        tail = n->prev;
    }
    node(obj)->next = NULL;
    node(obj)->prev = NULL;
}
#else
INCLUDE_ASM("src/seg2/tu_B4920", func_800ECE04);
#endif

// The nearest object of this band around obj that accept() takes, if nearer than range
// (distance between the spheres).
#ifdef NON_MATCHING
Unk_800B8BC8* Unk_800EF4EC::func_800ECE90(Unk_800B8BC8* obj, s32 (*accept)(Unk_800B8BC8*), f32 range) {  // differs: loop layout differs (the accept/advance loops)
    Unk_800B8BC8* best = NULL;
    Unk_800B8BC8* cur;
    Vec3f pos;
    Vec3f p;

    obj->func_800FA30C(&pos);
    for (cur = obj->link.nodes[parity].next; cur != NULL; cur = cur->link.nodes[parity].next) {
        if (!accept(cur)) {
            continue;
        }
        if (!(pos.x - (cur->func_800FA2A0() + 64.0f) < range)) {
            break;
        }
        while (1) {
            f32 dist;
            cur->func_800FA30C(&p);
            dist = distance(&pos, &p);
            dist -= cur->func_800FA2E8();
            if (dist < range) {
                best = cur;
                range = dist;
            }
            do {
                cur = cur->link.nodes[parity].next;
                if (cur == NULL || range <= pos.x - (cur->func_800FA2A0() + 64.0f)) {
                    goto back;
                }
            } while (!accept(cur));
        }
    }
back:
    for (cur = obj->link.nodes[parity].prev; cur != NULL; cur = cur->link.nodes[parity].prev) {
        if (!accept(cur)) {
            continue;
        }
        if (!(cur->func_800FA2A0() - pos.x < range)) {
            break;
        }
        while (1) {
            f32 dist;
            cur->func_800FA30C(&p);
            dist = distance(&pos, &p);
            dist -= cur->func_800FA2E8();
            if (dist < range) {
                best = cur;
                range = dist;
            }
            do {
                cur = cur->link.nodes[parity].prev;
                if (cur == NULL || range <= cur->func_800FA2A0() - pos.x) {
                    return best;
                }
            } while (!accept(cur));
        }
    }
    return best;
}
#else
INCLUDE_ASM("src/seg2/tu_B4920", func_800ECE90);
#endif

// Pushes a and b apart along normal: a by -t of the push, b by 1 - t, each only if it is
// pushable (flags 0x40); the push is depth * 1.25 along the normal.
#ifdef NON_MATCHING
void func_800ED16C(Unk_800B8BC8* a, Unk_800B8BC8* b, f32 depth, Vec3f normal, Vec3f* point, f32 t) {  // differs: scheduling of the push vectors; frame size
    Vec3f posA;
    Vec3f posB;
    Vec3f va;
    Vec3f vb;
    Vec3f diff;
    Vec3f dir;
    Vec3f push;
    Vec3f delta;
    f32 fa;
    f32 fb;
    f32 dist;
    f32 s;
    f32 scale = depth * 1.25f;

    a->vfunc33(&va, &fa);
    b->vfunc33(&vb, &fb);
    diff.x = va.x - vb.x;
    diff.y = va.y - vb.y;
    diff.z = va.z - vb.z;
    dist = sqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
    vec3_normalize(&diff, &dir);
    s = -(normal.x * dir.x + normal.y * dir.y + normal.z * dir.z) * dist;
    push.x = normal.x * s;
    push.y = normal.y * s;
    push.z = normal.z * s;
    normal.x *= scale;
    normal.y *= scale;
    normal.z *= scale;
    posA = a->pos;
    posB = b->pos;
    if ((a->flags >> 6) & 1) {
        f32 k = -t;
        delta.x = normal.x * k;
        delta.y = normal.y * k;
        delta.z = normal.z * k;
        posA.x += delta.x;
        posA.y += delta.y;
        posA.z += delta.z;
        a->vfunc32(&posA, 0);
    }
    if ((b->flags >> 6) & 1) {
        f32 k = 1.0f - t;
        delta.x = normal.x * k;
        delta.y = normal.y * k;
        delta.z = normal.z * k;
        posB.x += delta.x;
        posB.y += delta.y;
        posB.z += delta.z;
        b->vfunc32(&posB, 1);
    }
    if ((a->flags >> 6) & 1) {
        a->vfunc32(&posA, 1);
    }
}
#else
INCLUDE_ASM("src/seg2/tu_B4920", func_800ED16C);
#endif

// Separates a and b after a contact (unless one ignores the other or the depth is below
// 1/16), then, outside nested calls, puts each pushed object back on the ground.
#ifdef NON_MATCHING
void func_800ED448(Unk_800B8BC8* a, Unk_800B8BC8* b, f32 depth, Vec3f normal, Vec3f* point, f32 t, s32 flag) {  // differs: register allocation; the copies of the positions
    Vec3f pos;
    TriData triA;
    TriData triB;

    if (a == b->parent || b == a->parent || depth < 0.0625f) {
        return;
    }
    D_801286A0++;
    func_800ED16C(a, b, depth, normal, point, t);
    D_801286A0--;
    if (D_801286A0 > 0) {
        return;
    }
    if ((a->flags >> 6) & 1) {
        pos = a->pos;
        if (a->func_800F9850()) {
            func_800D33CC(&pos, &triA);
        } else {
            D_80129040->unk0.func_800EFCE4(&pos);
        }
        a->vfunc32(&pos, 0);
    }
    if ((b->flags >> 6) & 1) {
        pos = b->pos;
        if (b->func_800F9850()) {
            func_800D33CC(&pos, &triB);
        } else {
            D_80129040->unk0.func_800EFCE4(&pos);
        }
        b->vfunc32(&pos, 0);
    }
    D_801286A0 = 0;
}
#else
INCLUDE_ASM("src/seg2/tu_B4920", func_800ED448);
#endif

// The player's field at 0x270 (a target point) and the kinds 6/20/24 of tu_B4920's contacts;
// not in the player's header yet.
static inline Vec3f* targetOf(Unk_800B8BC8* obj) {
    return (Vec3f*)((u8*)obj + 0x270);
}

// Separates two touching spheres a and b (no depth from a contact): each moves by half the
// overlap; an object of kind 6 or 20 against one of kind 24 instead moves its target point
// out of the other's sphere.
#ifdef NON_MATCHING
void func_800ED604(Unk_800B8BC8* a, Unk_800B8BC8* b, f32 t) {  // differs: draft: control flow of the kind swap and the push; the player field 0x270 read raw
    Vec3f posA;
    Vec3f posB;
    Vec3f dir;
    Vec3f delta;
    Vec3f target;
    Vec3f away;
    TriData tri;
    s32 ka;
    s32 kb;

    if (a == b->parent || b == a->parent) {
        return;
    }
    kb = b->desc->unk64;
    ka = a->desc->unk64;
    if (kb == 0x18) {
        Unk_800B8BC8* o = a;
        kb = ka;
        ka = 0x18;
        a = b;
        b = o;
    }
    if (ka != 0x18) {
        f32 ra;
        f32 rb;
        f32 dist;
        f32 overlap;
        a->func_800FA30C(&posA);
        b->func_800FA30C(&posB);
        ra = a->func_800FA2E8();
        dir.x = posB.x - posA.x;
        dir.y = posB.y - posA.y;
        dir.z = posB.z - posA.z;
        rb = b->func_800FA2E8();
        dist = sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
        vec3_normalize(&dir, &dir);
        a->vfunc2(&posA);
        b->vfunc2(&posB);
        overlap = (ra + rb) - dist;
        delta.x = dir.x * -overlap;
        delta.y = dir.y * -overlap;
        delta.z = dir.z * -overlap;
        delta.x = dir.x * overlap;
        delta.y = dir.y * overlap;
        delta.z = dir.z * overlap;
        posA.x += dir.x * -overlap;
        posA.y += dir.y * -overlap;
        posA.z += dir.z * -overlap;
        posB.x += delta.x;
        posB.z += delta.z;
        posB.y += delta.y;
        func_8010CE7C(&posA, &tri);
        func_8010CE7C(&posB, &tri);
        if ((a->flags >> 6) & 1) {
            D_80129040->unk0.func_800EFCE4(&posA);
            a->vfunc32(&posA, 0);
        }
        if ((b->flags >> 6) & 1) {
            D_80129040->unk0.func_800EFCE4(&posB);
            b->vfunc32(&posB, 0);
        }
        return;
    }
    switch (kb) {
        case 6:
        case 20: {
            f32 ra;
            f32 rb;
            f32 s;
            target = *targetOf(a);
            a->func_800FA30C(&posA);
            b->func_800FA30C(&posB);
            ra = a->func_800FA2E8();
            rb = b->func_800FA2E8();
            away.z = 0.0f;
            away.x = posA.x - posB.x;
            away.y = posA.y - posB.y;
            vec3_normalize(&away, &away);
            s = ra + rb + 1.0f;
            away.x *= s;
            away.y *= s;
            away.z *= s;
            delta.x = away.x + posB.x;
            delta.y = away.y + posB.y;
            delta.z = away.z + posB.z;
            delta.z = target.z;
            *targetOf(a) = delta;
            break;
        }
    }
}
#else
INCLUDE_ASM("src/seg2/tu_B4920", func_800ED604);
#endif

// The player's fields at 0x1CC and 0x234 and a description's at 0x74/0x78 (damage limits),
// not in their headers yet.
static inline s32* playerField(s32 offset) {
    return (s32*)((u8*)D_80128FD8 + offset);
}

static inline s32 descField(Unk_800B8BC8* obj, s32 offset) {
    return *(s32*)((u8*)obj->desc + offset);
}

#ifdef NON_MATCHING
static const Vec3f D_800B8600 = { 0.0f, 20.0f, 0.0f };

// Handles a contact between a and b: records both as the grid's stand-ins, works out the
// share of the push from their masses (vfunc29) and pushability, lets a bouncing object
// rebound, sends the hit messages (0x2C..0x2F) through the dispatcher once per pair every
// 333 ticks, scores a delivery icon ("GIcon"), and separates them.
void Unk_800EF238::func_800ED9B8(Unk_800B8BC8* a, Unk_800B8BC8* b, f32* depth, Vec3f* normal, Vec3f* point) {  // differs: draft: branch layout of the hit messages; flag bits 16 tested with lhu; player and description fields read raw
    Unk_800EFF10_Vec3 diff;
    f32 ma;
    f32 mb;
    f32 t;
    s32 bounced;
    f32 dist;
    Unk_800B8BC8* last;
    u32 lastTime;
    Unk_800B8BC8* lastB;
    u32 lastTimeB;

    ma = a->vfunc29();
    mb = b->vfunc29();
    if (((b->flags >> 8) & 1) && ((a->flags >> 9) & 1)) {
        *playerField(0x234) = (s32)b;
        return;
    }
    if (((a->flags >> 8) & 1) && ((b->flags >> 9) & 1)) {
        *playerField(0x234) = (s32)a;
        return;
    }
    entries[0].obj = a;
    entries[0].pos = a->pos;
    a->vfunc30(&entries[0].unk10, &entries[0].unk1C);
    a->vfunc33(&entries[0].unk2C, &entries[0].unk28);
    entries[1].obj = b;
    entries[1].pos = b->pos;
    b->vfunc30(&entries[1].unk10, &entries[1].unk1C);
    b->vfunc33(&entries[1].unk2C, &entries[1].unk28);
    bounced = 0;
    if (!((a->flags >> 6) & 1) || mb < 1.0f) {
        t = 0.0f;
    } else if (!((b->flags >> 6) & 1)) {
        t = 1.0f;
    } else if (!(ma < 1.0f)) {
        t = mb / (ma + mb);
    } else {
        t = 1.0f;
    }
    {
        Unk_800EFF10_Vec3 vel;
        f32 speed = 0.0f;
        Unk_800B8BC8* mover = NULL;
        if ((a->flags >> 9) & 1) {
            a->vfunc33(&vel, &speed);
        } else if ((b->flags >> 9) & 1) {
            b->vfunc33(&vel, &speed);
        }
        if ((a->flags >> 9) & 1) {
            if (D_80128FD8->func_80105AF0() == 0 && vel.z < -10.0f && point->z < entries[0].pos.z) {
                mover = a;
            }
        } else if ((b->flags >> 9) & 1) {
            if (D_80128FD8->func_80105AF0() == 0 && vel.z < -10.0f && point->z < entries[1].pos.z) {
                mover = b;
            }
        }
        if (mover != NULL) {
            bounced = 1;
            *playerField(0x1CC) = 1;
            vel.z = -(vel.z * 0.8f);
            mover->vfunc34(&vel, speed);
        }
    }
    last = a->link.last;
    lastTime = a->link.lastTime;
    lastB = b->link.last;
    lastTimeB = b->link.lastTime;
    a->link.last = b;
    a->link.lastTime = unk4;
    b->link.last = a;
    b->link.lastTime = unk4;
    if ((last != b || (u32)unk4 >= lastTime + 333) && (lastB != a || (u32)unk4 >= lastTimeB + 333)) {
        Unk_800B8BC8* scorer = NULL;
        if ((a->flags >> 11) & 1) {
            if (((b->flags >> 16) & 1) && !((a->flags >> 12) & 1)) {
                scorer = a;
            }
        } else if (((b->flags >> 11) & 1) && ((a->flags >> 16) & 1) && !((b->flags >> 12) & 1)) {
            scorer = b;
        }
        if (scorer != NULL) {
            s8 id = D_80127330->func_800CD658((s32)scorer);
            if (D_8006AB10->func_80008D3C(id) == 0) {
                D_8006AB10->func_80008CE4(id);
                scorer->flags |= 0x1000;
                if ((scorer->flags >> 5) & 1) {
                    Unk_800EFF10_Vec3 v;
                    Vec3f offset = D_800B8600;
                    scorer->vfunc35(&offset, &v, "GIcon");
                    ((Unk_800BC8F8*)D_80128FD8->func_80100F78(0xE))->func_8011A760((s32)scorer, NULL, -1);
                    ((Unk_800BC8F8*)D_80128FD8->func_80100F78(0xD))->func_8011A760((s32)scorer, NULL, -1);
                    D_80128FD8->vfunc44(0xD7);
                }
            }
        }
        diff.x = entries[0].unk2C.x - entries[1].unk2C.x;
        diff.y = entries[0].unk2C.y - entries[1].unk2C.y;
        diff.z = entries[0].unk2C.z - entries[1].unk2C.z;
        dist = sqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
        if (*depth != 0.0f && !((a->flags >> 16) & 1) && !((b->flags >> 16) & 1)) {
            f32 dn = diff.x * normal->x + diff.y * normal->y + diff.z * normal->z;
            if (dn < 0.0f) {
                dn = -dn;
            }
            dist = (dist + dn) * 0.5f;
        }
        {
            Unk_800CB950 msg((Unk_800B4700*)NULL, NULL, 0x27);
            s32 kind = 0;
            if (((a->flags >> 9) & 1) && descField(b, 0x78) * 3 <= dist) {
                kind = bounced ? 0x2C : 0x2F;
            } else if (descField(b, 0x78) <= dist) {
                kind = (((a->flags >> 9) & 1) && bounced) ? 0x2C : 0x2E;
            } else if (((a->flags >> 9) & 1) &&
                       (descField(b, 0x78) + descField(b, 0x74)) / 2 <= dist) {
                kind = 0x2D;
            } else if (descField(b, 0x74) <= dist) {
                kind = 0x2C;
            }
            if (kind != 0) {
                if (kind == 0x2C || kind == 0x2D) {
                    a->vfunc53(b);
                } else {
                    a->vfunc54(b);
                }
                msg.a = (Unk_800B4700*)a;
                msg.b = (Unk_800B4700*)b;
                msg.c = kind;
                D_80127304->func_800CB950(msg, 1);
                if (kind != 0x2D && kind != 0x2F && ((b->flags >> 16) & 1 || bounced)) {
                    a->vfunc55(kind);
                }
            }
            kind = 0;
            if (((b->flags >> 9) & 1) && descField(a, 0x78) * 3 <= dist) {
                kind = bounced ? 0x2C : 0x2F;
            } else if (descField(a, 0x78) < dist) {
                kind = (((b->flags >> 9) & 1) && bounced) ? 0x2C : 0x2E;
            } else if (((b->flags >> 9) & 1) &&
                       (descField(a, 0x78) + descField(a, 0x74)) / 2 <= dist) {
                kind = 0x2D;
            } else if (descField(a, 0x74) < dist) {
                kind = 0x2C;
            }
            if (kind != 0) {
                if (kind == 0x2C || kind == 0x2D) {
                    b->vfunc53(a);
                } else {
                    b->vfunc54(a);
                }
                msg.a = (Unk_800B4700*)b;
                msg.b = (Unk_800B4700*)a;
                msg.c = kind;
                D_80127304->func_800CB950(msg, 1);
                if (kind != 0x2D && kind != 0x2F && ((a->flags >> 16) & 1 || bounced)) {
                    b->vfunc55(kind);
                }
            }
        }
    }
    if (*depth == 0.0f) {
        func_800ED604(a, b, t);
        entries[0].obj = NULL;
    } else {
        func_800ED448(a, b, *depth, *normal, point, t, 1);
        entries[0].obj = NULL;
    }
    entries[1].obj = NULL;
}
#else
INCLUDE_RODATA("src/seg2/tu_B4920", D_800B8600);

INCLUDE_RODATA("src/seg2/tu_B4920", D_800B860C);

INCLUDE_ASM("src/seg2/tu_B4920", func_800ED9B8);
#endif

// Updates obj's place in the grid after it moved (moved: mark it); objects spanning more than
// two bands leave the grid, objects outside it are removed (vfunc38). Then collides it with
// its bands if it moved and the grid is live (unk0).
#ifdef NON_MATCHING
void Unk_800EF238::func_800EE6E8(Unk_800B8BC8* obj, s32 moved) {  // differs: band addresses computed as this + (i * 24 + 8) instead of (i * 24 + this) + 8
    s32 skip = 0;
    Unk_801113AC* link;
    s32 oldLo;
    s32 oldHi;
    s32 lo;
    s32 hi;

    if (((obj->flags >> 1) & 1) || ((obj->flags >> 7) & 1)) {
        skip = 1;
    }
    if (skip) {
        return;
    }
    link = &obj->link;
    if (moved) {
        link->flags |= 1;
    }
    oldLo = link->func_801112CC();
    oldHi = link->func_80111290();
    lo = BAND(obj->func_800FA210());
    hi = BAND(obj->func_800FA1C8());
    if (hi - lo >= 2) {
        obj->func_800FA3DC();
        return;
    }
    if (lo < 0 || hi >= 32) {
        obj->vfunc38();
        return;
    }
    if (lo != oldLo || hi != oldHi) {
        if (lo != oldLo && hi != oldLo) {
            bands[oldLo].func_800ECE04(obj);
        }
        if (lo != oldHi && hi != oldHi && oldLo != oldHi) {
            bands[oldHi].func_800ECE04(obj);
        }
        if (lo != oldLo && lo != oldHi) {
            bands[lo].func_800ECC60(obj);
        }
        if (hi != oldHi && hi != oldLo && hi != lo) {
            bands[hi].func_800ECC60(obj);
        }
        link->func_801112D8(lo);
        link->func_8011129C(hi);
    }
    bands[lo].func_800EC9D4(obj, moved);
    if (lo != hi) {
        bands[hi].func_800EC9D4(obj, moved);
    }
    if (moved && unk0) {
        bands[lo].func_800EC540(obj);
        if (lo != hi) {
            bands[hi].func_800EC540(obj);
        }
    }
}
#else
INCLUDE_ASM("src/seg2/tu_B4920", func_800EE6E8);
#endif

// The nearest object around obj (in its band below and above) that accept() takes, within
// range; band lo is searched twice (the second search was meant for hi).
#ifdef NON_MATCHING
Unk_800B8BC8* Unk_800EF238::func_800EE994(Unk_800B8BC8* obj, s32 (*accept)(Unk_800B8BC8*), f32 range) {  // differs: register allocation; the distance helper
    Vec3f pos;
    Vec3f p;
    Unk_800B8BC8* r1 = NULL;
    Unk_800B8BC8* r2 = r1;
    s32 lo;
    s32 hi;

    obj->func_800FA30C(&pos);
    lo = BAND(pos.y - range);
    hi = BAND(pos.y + range);
    if ((u32)lo < 32) {
        r1 = bands[lo].func_800ECE90(obj, accept, range);
    }
    if ((u32)hi < 32 && lo < hi) {
        r2 = bands[lo].func_800ECE90(obj, accept, range);
    }
    if (r2 == NULL) {
        return r1;
    }
    if (r1 == NULL) {
        return r2;
    }
    {
        f32 d1;
        f32 d2;
        r1->func_800FA30C(&p);
        d1 = distance(&pos, &p);
        d1 -= r1->func_800FA2E8();
        r2->func_800FA30C(&p);
        d2 = distance(&pos, &p);
        if (d1 < d2 - r2->func_800FA2E8()) {
            return r1;
        }
        return r2;
    }
}
#else
INCLUDE_ASM("src/seg2/tu_B4920", func_800EE994);
#endif

// The first object (other than skip) whose sphere touches the sphere (pos, radius): searches
// the bands skip lies in first, then the bands of the sphere.
Unk_800B8BC8* Unk_800EF238::func_800EEBC4(Vec3f* pos, f32 radius, Unk_800B8BC8* skip) {
    Unk_800B8BC8* r;
    s32 lo = BAND(pos->y - radius);
    s32 hi = BAND(pos->y + radius);
    s32 skipLo = -1;
    s32 skipHi = -1;

    if (skip != NULL) {
        skipLo = BAND(skip->func_800FA210());
        skipHi = BAND(skip->func_800FA1C8());
    }
    if (lo <= 0 || hi >= 32) {
        return NULL;
    }
    if (lo == skipLo || lo == skipHi) {
        r = bands[lo].func_800EC77C(pos, radius, skip);
        if (r != NULL && r != skip) {
            return r;
        }
    }
    if (hi == skipLo || hi == skipHi) {
        r = bands[hi].func_800EC77C(pos, radius, skip);
        if (r != NULL && r != skip) {
            return r;
        }
    }
    r = bands[lo].func_800EC77C(pos, radius, NULL);
    if (r != NULL && r != skip) {
        return r;
    }
    if (lo != hi) {
        r = bands[hi].func_800EC77C(pos, radius, NULL);
        if (r != NULL && r != skip) {
            return r;
        }
    }
    return NULL;
}

// obj's vfunc33 values, or its stand-in's while it is in a contact.
void Unk_800EF238::func_800EEDC0(Unk_800B8BC8* obj, Vec3f* v, f32* f) {
    Unk_800EF238_Entry* e = &entries[0];
    if (obj != entries[0].obj) {
        e = NULL;
        if (obj == entries[1].obj) {
            e = &entries[1];
        }
    }
    if (e != NULL) {
        *v = e->unk2C;
        *f = e->unk28;
        return;
    }
    obj->vfunc33(v, f);
}

// obj's vfunc30 values, or its stand-in's.
void Unk_800EF238::func_800EEE38(Unk_800B8BC8* obj, Vec3f* a, Vec3f* b) {
    Unk_800EF238_Entry* e = &entries[0];
    if (obj != entries[0].obj) {
        e = NULL;
        if (obj == entries[1].obj) {
            e = &entries[1];
        }
    }
    if (e != NULL) {
        *a = e->unk10;
        *b = e->unk1C;
        return;
    }
    obj->vfunc30(a, b);
}

// obj's position, or its stand-in's.
void Unk_800EF238::func_800EEEC4(Unk_800B8BC8* obj, Vec3f* out) {
    Unk_800EF238_Entry* e = &entries[0];
    if (obj != entries[0].obj) {
        e = NULL;
        if (obj == entries[1].obj) {
            e = &entries[1];
        }
    }
    if (e != NULL) {
        *out = e->pos;
        return;
    }
    *out = obj->pos;
}

// obj's stand-in, if it has one.
Unk_800EF238_Entry* Unk_800EF238::func_800EEF24(Unk_800B8BC8* obj) {
    if (obj == entries[0].obj) {
        return &entries[0];
    }
    if (obj == entries[1].obj) {
        return &entries[1];
    }
    return NULL;
}

// Takes obj out of the grid.
void Unk_800EF238::func_800EEF4C(Unk_800B8BC8* obj) {
    if (!((obj->flags >> 7) & 1)) {
        Unk_801113AC* link = &obj->link;
        s32 lo = link->func_801112CC();
        s32 hi = link->func_80111290();
        link->func_801112D8(-2);
        link->func_8011129C(-2);
        bands[lo].func_800ECE04(obj);
        if (lo < hi) {
            bands[hi].func_800ECE04(obj);
        }
        link->flags |= 2;
    }
}

// Puts obj into the grid if it fits (at most two bands, inside the grid).
void Unk_800EF238::func_800EF01C(Unk_800B8BC8* obj) {
    if ((obj->flags >> 7) & 1) {
        s32 lo = BAND(obj->func_800FA210());
        s32 hi = BAND(obj->func_800FA1C8());
        if (hi - lo < 2 && lo >= 0 && hi < 32) {
            Unk_801113AC* link = &obj->link;
            link->func_8011133C();
            link->func_801112D8(lo);
            link->func_8011129C(hi);
            bands[lo].func_800ECC60(obj);
            if (lo < hi) {
                bands[hi].func_800ECC60(obj);
            }
        }
    }
}

void Unk_800EF238::func_800EF134() {
    s32 i;
    for (i = 0; i < 32; i++) {
        bands[i].func_800EF490();
    }
}

void Unk_800EF238::func_800EF14C(s32 dt) {
    s32 i;
    unk4 += dt;
    for (i = 0; i < 32; i++) {
        bands[i].func_800EF498();
    }
}

void Unk_800EF238::func_800EF170() {
    s32 i;
    unk0 = 0;
    unk4 = 0;
    for (i = 0; i < 32; i++) {
        bands[i].set(i);
    }
}

#ifdef NON_MATCHING
Unk_800EF238::~Unk_800EF238() {  // differs: matches; needs its atlas name (_._12Unk_800EF238)
}
#else
INCLUDE_ASM("src/seg2/tu_B4920", func_800EF1CC);
#endif

Unk_800EF238::Unk_800EF238() : unk0(0), unk4(0) {
}

// The distance from pos to obj's sphere.
f32 func_800EF29C(Vec3f* pos, Unk_800B8BC8* obj) {
    Vec3f p;
    f32 d;
    obj->func_800FA30C(&p);
    d = distance(pos, &p);
    return d - obj->func_800FA2E8();
}

void Unk_800EF4EC::func_800EF344(Unk_800B8BC8* obj, s32 moved) {
    func_800EC9D4(obj, moved);
}

// Whether a and b touch (func_800FA330); while nested, a pair that ignores each other
// (unk8C both ways) does not.
s32 Unk_800EF4EC::func_800EF360(Unk_800B8BC8* a, Unk_800B8BC8* b, f32* d, Vec3f* normal, Vec3f* point) {
    if (depth >= 2) {
        s32 x = 0;
        if (a->link.last == b) {
            x = b->link.last == a;
        }
        if (x) {
            return 0;
        }
    }
    return a->func_800FA330(b, d, normal, point);
}

void Unk_800EF4EC::func_800EF3C0(Unk_800B8BC8* a, Unk_800B8BC8* b, f32* d, Vec3f* normal, Vec3f* point) {
    D_80129040->table.func_800ED9B8(a, b, d, normal, point);
}

// Handles a contact between a and b if they touch.
s32 Unk_800EFF10::func_800EF3F4(Unk_800B8BC8* a, Unk_800B8BC8* b) {
    Vec3f normal;
    Vec3f point;
    f32 d;

    s32 r;
    if (!a->func_800F7DC0(b, &d, &normal, &point)) {
        r = 0;
    } else {
        func_800ED448(a, b, d, normal, &point, 1.0f, 0);
        r = 1;
    }
    return r;
}

// The out-of-line copies of Unk_800EF4EC's inline members (header), which keep their atlas
// names until they are renamed (func_800EF490__12Unk_800EF4EC, func_800EF498__12Unk_800EF4EC,
// set__12Unk_800EF4ECl, _._12Unk_800EF4EC, __12Unk_800EF4EC; then #pragma implementation).
INCLUDE_ASM("src/seg2/tu_B4920", func_800EF490);

INCLUDE_ASM("src/seg2/tu_B4920", func_800EF498);

INCLUDE_ASM("src/seg2/tu_B4920", func_800EF4A0);

INCLUDE_ASM("src/seg2/tu_B4920", func_800EF4C8);

INCLUDE_ASM("src/seg2/tu_B4920", func_800EF4EC);
