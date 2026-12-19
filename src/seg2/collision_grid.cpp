#pragma implementation "collision_grid.h"
#include "common.h"
#include "types/game.h"
#include "types/collision_grid.h"
#include "types/game_object.h"
#include "types/collision_manager.h"
#include "types/level_table.h"
#include "types/particle_effect.h"
#include "types/message_dispatcher.h"
#include "types/track_obj.h"
#include "ultra_gu.h"
#include "src/main/math.h"
#include "src/seg2/message_dispatcher.h"
#include "src/seg2/level_table.h"
#include "src/seg2/chase_camera.h"
#include "src/seg2/scripted_object.h"
#include "src/seg2/player.h"
#include "src/seg2/driving_motion.h"
#include "src/seg2/collision_manager.h"
#include "src/seg2/collision_grid.h"
#include "ids/sounds.h"
#include "ids/tokens/obb.h"

INCLUDE_RODATA("src/seg2/collision_grid", D_800B85E0);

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
s32 CollisionBand::collideNeighbors(GameObject* obj) {  // differs: saved registers and loop layout differ
    Vec3f normal;
    Vec3f point;
    f32 d;
    s32 r;
    GameObject* cur;
    CollisionGridLink* link;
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
    x = obj->getRight();
    for (cur = link->nodes[parity].next; cur != NULL && !(x < cur->getLeft());
         cur = cur->link.nodes[parity].next) {
        u32 f = link->flags & cur->link.flags;
        if ((f & 0x20) && !(f & mask)) {
            continue;
        }
        d = 0.0f;
        if (testContact(obj, cur, &d, &normal, &point)) {
            reportContact(obj, cur, &d, &normal, &point);
            r = 1;
            goto end;
        }
    }
    x = obj->getLeft() - 64.0f;
    for (cur = link->nodes[parity].prev; cur != NULL && !(cur->getLeft() < x);
         cur = cur->link.nodes[parity].prev) {
        u32 f = link->flags & cur->link.flags;
        if ((f & 0x20) && !(f & mask)) {
            continue;
        }
        d = 0.0f;
        if (testContact(obj, cur, &d, &normal, &point)) {
            reportContact(obj, cur, &d, &normal, &point);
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
INCLUDE_ASM("src/seg2/collision_grid", collideNeighbors__13CollisionBandP10GameObject);
#endif

// The first object of this band (other than skip) whose sphere touches the sphere (pos, radius).
#ifdef NON_MATCHING
GameObject* CollisionBand::findTouching(Vec3f* pos, f32 radius, GameObject* skip) {  // differs: loop layout and register allocation differ
    GameObject* cur;
    GameObject* n;
    f32 lim;
    Vec3f p;

    if (head == NULL) {
        return NULL;
    }
    lim = (pos->x - 64.0f) - radius;
    if (skip == NULL) {
        cur = head;
        if (lim < 0.0f) {
            while ((n = cur->link.nodes[parity].next) != NULL && !(lim < n->getLeft())) {
                cur = n;
            }
        } else {
            cur = tail;
            while ((n = cur->link.nodes[parity].prev) != NULL && !(n->getLeft() < lim)) {
                cur = n;
            }
        }
    } else {
        cur = skip;
        while ((n = cur->link.nodes[parity].next) != NULL && !(lim < n->getLeft())) {
            cur = n;
        }
        while ((n = cur->link.nodes[parity].prev) != NULL && !(n->getLeft() < lim)) {
            cur = n;
        }
    }
    if (cur == NULL) {
        return NULL;
    }
    for (; cur != NULL; cur = cur->link.nodes[parity].next) {
        f32 r;
        cur->getObjectCenter(&p);
        r = cur->getBoundRadius();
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
INCLUDE_ASM("src/seg2/collision_grid", findTouching__13CollisionBandP5Vec3ffP10GameObject);
#endif

// Moves obj to its place in this band's order after its x changed.
#ifdef NON_MATCHING
void CollisionBand::resortObject(GameObject* obj, s32 moved) {  // differs: the link pointers are kept in other registers; loop layout differs
    CollisionGridLink* link = &obj->link;
    GameObject* cur = link->nodes[parity].prev;
    GameObject* p;
    GameObject* n;
    f32 x = obj->getLeft();

    if (cur != NULL && x < cur->getLeft()) {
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
            CollisionGridLink* l;
            cur = cur->link.nodes[parity].prev;
            l = &obj->link;
            if (cur == NULL) {
                l->nodes[parity].next = head;
                l->nodes[parity].prev = NULL;
                head->link.nodes[parity].prev = obj;
                head = obj;
                return;
            }
            if (!(x < cur->getLeft())) {
                l->nodes[parity].prev = cur;
                l->nodes[parity].next = cur->link.nodes[parity].next;
                break;
            }
        }
    } else {
        CollisionGridLink* link2 = &obj->link;
        cur = link2->nodes[parity].next;
        if (cur == NULL || !(cur->getLeft() < x)) {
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
            CollisionGridLink* l;
            cur = cur->link.nodes[parity].next;
            l = &obj->link;
            if (cur == NULL) {
                l->nodes[parity].next = NULL;
                l->nodes[parity].prev = tail;
                tail->link.nodes[parity].next = obj;
                tail = obj;
                return;
            }
            if (!(cur->getLeft() < x)) {
                l->nodes[parity].prev = cur->link.nodes[parity].prev;
                l->nodes[parity].next = cur;
                break;
            }
        }
    }
    {
        CollisionGridLink* l = &obj->link;
        l->nodes[parity].prev->link.nodes[parity].next = obj;
        l->nodes[parity].next->link.nodes[parity].prev = obj;
    }
}
#else
INCLUDE_ASM("src/seg2/collision_grid", resortObject__13CollisionBandP10GameObjectl);
#endif

// Inserts obj in this band, ordered by its low x.
void CollisionBand::insertSorted(GameObject* obj) {
    CollisionGridLink* link = &obj->link;
    GameObject* cur;
    f32 x;

    if (head == NULL) {
        tail = obj;
        head = obj;
        link->nodes[parity].prev = NULL;
        link->nodes[parity].next = NULL;
        return;
    }
    cur = tail;
    x = obj->getLeft();
    while (1) {
        if (cur == NULL) {
            break;
        }
        if (cur->getLeft() < x) {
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
        CollisionGridLink* curLink = &cur->link;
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

// obj's link node of band b's parity.
static inline CollisionGridNode* bandNode(CollisionBand* b, GameObject* obj) {
    CollisionGridLink* link = &obj->link;
    return &link->nodes[b->parity];
}

// Removes obj from this band.
#ifdef NON_MATCHING
void CollisionBand::unlink(GameObject* obj) {  // differs: register allocation in the first unlink
    CollisionGridNode* n = bandNode(this, obj);
    if (n->prev != NULL) {
        n->prev->link.nodes[parity].next = n->next;
    } else {
        head = n->next;
    }
    n = bandNode(this, obj);
    if (n->next != NULL) {
        n->next->link.nodes[parity].prev = n->prev;
    } else {
        tail = n->prev;
    }
    bandNode(this, obj)->next = NULL;
    bandNode(this, obj)->prev = NULL;
}
#else
INCLUDE_ASM("src/seg2/collision_grid", unlink__13CollisionBandP10GameObject);
#endif

// The nearest object of this band around obj that accept() takes, if nearer than range
// (distance between the spheres).
#ifdef NON_MATCHING
GameObject* CollisionBand::findNearest(GameObject* obj, s32 (*accept)(GameObject*), f32 range) {  // differs: loop layout differs (the accept/advance loops)
    GameObject* best = NULL;
    GameObject* cur;
    Vec3f pos;
    Vec3f p;

    obj->getObjectCenter(&pos);
    for (cur = obj->link.nodes[parity].next; cur != NULL; cur = cur->link.nodes[parity].next) {
        if (!accept(cur)) {
            continue;
        }
        if (!(pos.x - (cur->getLeft() + 64.0f) < range)) {
            break;
        }
        while (1) {
            f32 dist;
            cur->getObjectCenter(&p);
            dist = distance(&pos, &p);
            dist -= cur->getBoundRadius();
            if (dist < range) {
                best = cur;
                range = dist;
            }
            do {
                cur = cur->link.nodes[parity].next;
                if (cur == NULL || range <= pos.x - (cur->getLeft() + 64.0f)) {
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
        if (!(cur->getLeft() - pos.x < range)) {
            break;
        }
        while (1) {
            f32 dist;
            cur->getObjectCenter(&p);
            dist = distance(&pos, &p);
            dist -= cur->getBoundRadius();
            if (dist < range) {
                best = cur;
                range = dist;
            }
            do {
                cur = cur->link.nodes[parity].prev;
                if (cur == NULL || range <= cur->getLeft() - pos.x) {
                    return best;
                }
            } while (!accept(cur));
        }
    }
    return best;
}
#else
INCLUDE_ASM("src/seg2/collision_grid", findNearest__13CollisionBandP10GameObjectPFP10GameObject_lf);
#endif

// Pushes a and b apart along normal: a by -t of the push, b by 1 - t, each only if it is
// pushable (flags 0x40); the push is depth * 1.25 along the normal.
#ifdef NON_MATCHING
void Collision_PushApart(GameObject* a, GameObject* b, f32 depth, Vec3f normal, Vec3f* point, f32 t) {  // differs: scheduling of the push vectors; frame size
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

    a->getMotion(&va, &fa);
    b->getMotion(&vb, &fb);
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
        a->moveTo(&posA, 0);
    }
    if ((b->flags >> 6) & 1) {
        f32 k = 1.0f - t;
        delta.x = normal.x * k;
        delta.y = normal.y * k;
        delta.z = normal.z * k;
        posB.x += delta.x;
        posB.y += delta.y;
        posB.z += delta.z;
        b->moveTo(&posB, 1);
    }
    if ((a->flags >> 6) & 1) {
        a->moveTo(&posA, 1);
    }
}
#else
INCLUDE_ASM("src/seg2/collision_grid", Collision_PushApart);
#endif

// Separates a and b after a contact (unless one ignores the other or the depth is below
// 1/16), then, outside nested calls, puts each pushed object back on the ground.
#ifdef NON_MATCHING
void Collision_Separate(GameObject* a, GameObject* b, f32 depth, Vec3f normal, Vec3f* point, f32 t, s32 flag) {  // differs: register allocation; the copies of the positions
    Vec3f pos;
    GolTriangle triA;
    GolTriangle triB;

    if (a == b->parent || b == a->parent || depth < 0.0625f) {
        return;
    }
    sSeparateDepth++;
    Collision_PushApart(a, b, depth, normal, point, t);
    sSeparateDepth--;
    if (sSeparateDepth > 0) {
        return;
    }
    if ((a->flags >> 6) & 1) {
        pos = a->pos;
        if (a->followsGround()) {
            Ground_DropPoint(&pos, &triA);
        } else {
            gCollisionManager->unk0.liftToGround(&pos);
        }
        a->moveTo(&pos, 0);
    }
    if ((b->flags >> 6) & 1) {
        pos = b->pos;
        if (b->followsGround()) {
            Ground_DropPoint(&pos, &triB);
        } else {
            gCollisionManager->unk0.liftToGround(&pos);
        }
        b->moveTo(&pos, 0);
    }
    sSeparateDepth = 0;
}
#else
INCLUDE_ASM("src/seg2/collision_grid", Collision_Separate);
#endif

// The player's field at 0x270 (a target point) and the kinds 6/20/24 of collision_grid's contacts;
// not in the player's header yet.
static inline Vec3f* targetOf(GameObject* obj) {
    return (Vec3f*)((u8*)obj + 0x270);
}

// Separates two touching spheres a and b (no depth from a contact): each moves by half the
// overlap; an object of kind 6 or 20 against one of kind 24 instead moves its target point
// out of the other's sphere.
#ifdef NON_MATCHING
void Collision_SeparateSpheres(GameObject* a, GameObject* b, f32 t) {  // differs: draft: control flow of the kind swap and the push; the player field 0x270 read raw
    Vec3f posA;
    Vec3f posB;
    Vec3f dir;
    Vec3f delta;
    Vec3f target;
    Vec3f away;
    GolTriangle tri;
    s32 ka;
    s32 kb;

    if (a == b->parent || b == a->parent) {
        return;
    }
    kb = b->desc->objectClass;
    ka = a->desc->objectClass;
    if (kb == 0x18) {
        GameObject* o = a;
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
        a->getObjectCenter(&posA);
        b->getObjectCenter(&posB);
        ra = a->getBoundRadius();
        dir.x = posB.x - posA.x;
        dir.y = posB.y - posA.y;
        dir.z = posB.z - posA.z;
        rb = b->getBoundRadius();
        dist = sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
        vec3_normalize(&dir, &dir);
        a->getPosition(&posA);
        b->getPosition(&posB);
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
        Driving_SnapToGround(&posA, &tri);
        Driving_SnapToGround(&posB, &tri);
        if ((a->flags >> 6) & 1) {
            gCollisionManager->unk0.liftToGround(&posA);
            a->moveTo(&posA, 0);
        }
        if ((b->flags >> 6) & 1) {
            gCollisionManager->unk0.liftToGround(&posB);
            b->moveTo(&posB, 0);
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
            a->getObjectCenter(&posA);
            b->getObjectCenter(&posB);
            ra = a->getBoundRadius();
            rb = b->getBoundRadius();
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
INCLUDE_ASM("src/seg2/collision_grid", Collision_SeparateSpheres);
#endif

// The player's fields at 0x1CC and 0x234 and a description's at 0x74/0x78 (damage limits),
// not in their headers yet.
static inline s32* playerField(s32 offset) {
    return (s32*)((u8*)gPlayer + offset);
}

static inline s32 descField(GameObject* obj, s32 offset) {
    return *(s32*)((u8*)obj->desc + offset);
}

#ifdef NON_MATCHING
static const Vec3f sCoinIconOffset = { 0.0f, 20.0f, 0.0f };

// Handles a contact between a and b: records both as the grid's stand-ins, works out the
// share of the push from their masses (vfunc29) and pushability, lets a bouncing object
// rebound, sends the hit messages (EV_Bump..EV_Smash) through the dispatcher once per pair every
// 333 ticks, scores a delivery icon ("GIcoin"), and separates them.
void CollisionGrid::handleContact(GameObject* a, GameObject* b, f32* depth, Vec3f* normal, Vec3f* point) {  // differs: draft: branch layout of the hit messages; flag bits 16 tested with lhu; player and description fields read raw
    ClearedVec3 diff;
    f32 ma;
    f32 mb;
    f32 t;
    s32 bounced;
    f32 dist;
    GameObject* last;
    u32 lastTime;
    GameObject* lastB;
    u32 lastTimeB;

    ma = a->getMass();
    mb = b->getMass();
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
    a->getOrientation(&entries[0].unk10, &entries[0].unk1C);
    a->getMotion(&entries[0].unk2C, &entries[0].unk28);
    entries[1].obj = b;
    entries[1].pos = b->pos;
    b->getOrientation(&entries[1].unk10, &entries[1].unk1C);
    b->getMotion(&entries[1].unk2C, &entries[1].unk28);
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
        ClearedVec3 vel;
        f32 speed = 0.0f;
        GameObject* mover = NULL;
        if ((a->flags >> 9) & 1) {
            a->getMotion(&vel, &speed);
        } else if ((b->flags >> 9) & 1) {
            b->getMotion(&vel, &speed);
        }
        if ((a->flags >> 9) & 1) {
            if (gPlayer->rightIfFlipped() == 0 && vel.z < -10.0f && point->z < entries[0].pos.z) {
                mover = a;
            }
        } else if ((b->flags >> 9) & 1) {
            if (gPlayer->rightIfFlipped() == 0 && vel.z < -10.0f && point->z < entries[1].pos.z) {
                mover = b;
            }
        }
        if (mover != NULL) {
            bounced = 1;
            *playerField(0x1CC) = 1;
            vel.z = -(vel.z * 0.8f);
            mover->setMotion(&vel, speed);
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
        GameObject* scorer = NULL;
        if ((a->flags >> 11) & 1) {
            if (((b->flags >> 16) & 1) && !((a->flags >> 12) & 1)) {
                scorer = a;
            }
        } else if (((b->flags >> 11) & 1) && ((a->flags >> 16) & 1) && !((b->flags >> 12) & 1)) {
            scorer = b;
        }
        if (scorer != NULL) {
            s8 id = gLevelTable->findId((s32)scorer);
            if (gGameSubContext->testLevelFlag(id) == 0) {
                gGameSubContext->setLevelFlag(id);
                scorer->flags |= 0x1000;
                if ((scorer->flags >> 5) & 1) {
                    ClearedVec3 v;
                    Vec3f offset = sCoinIconOffset;
                    scorer->shoot(&offset, &v, "GIcoin");
                    ((ParticleEffect*)gPlayer->findScriptEffect(0xE))->emit((s32)scorer, NULL, -1);
                    ((ParticleEffect*)gPlayer->findScriptEffect(0xD))->emit((s32)scorer, NULL, -1);
                    gPlayer->playSound(S_COIN);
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
            DispatchMessage msg((DispatchEntity*)NULL, NULL, OBB_EV_None);
            s32 kind = 0;
            if (((a->flags >> 9) & 1) && descField(b, 0x78) * 3 <= dist) {
                kind = bounced ? OBB_EV_Bump : OBB_EV_Smash;
            } else if (descField(b, 0x78) <= dist) {
                kind = (((a->flags >> 9) & 1) && bounced) ? OBB_EV_Bump : OBB_EV_Slam;
            } else if (((a->flags >> 9) & 1) &&
                       (descField(b, 0x78) + descField(b, 0x74)) / 2 <= dist) {
                kind = OBB_EV_Hit;
            } else if (descField(b, 0x74) <= dist) {
                kind = OBB_EV_Bump;
            }
            if (kind != 0) {
                if (kind == OBB_EV_Bump || kind == OBB_EV_Hit) {
                    a->bump(b);
                } else {
                    a->crash(b);
                }
                msg.a = (DispatchEntity*)a;
                msg.b = (DispatchEntity*)b;
                msg.c = kind;
                gMessageDispatcher->send(msg, 1);
                if (kind != OBB_EV_Hit && kind != OBB_EV_Smash && ((b->flags >> 16) & 1 || bounced)) {
                    a->addScore(kind);
                }
            }
            kind = 0;
            if (((b->flags >> 9) & 1) && descField(a, 0x78) * 3 <= dist) {
                kind = bounced ? OBB_EV_Bump : OBB_EV_Smash;
            } else if (descField(a, 0x78) < dist) {
                kind = (((b->flags >> 9) & 1) && bounced) ? OBB_EV_Bump : OBB_EV_Slam;
            } else if (((b->flags >> 9) & 1) &&
                       (descField(a, 0x78) + descField(a, 0x74)) / 2 <= dist) {
                kind = OBB_EV_Hit;
            } else if (descField(a, 0x74) < dist) {
                kind = OBB_EV_Bump;
            }
            if (kind != 0) {
                if (kind == OBB_EV_Bump || kind == OBB_EV_Hit) {
                    b->bump(a);
                } else {
                    b->crash(a);
                }
                msg.a = (DispatchEntity*)b;
                msg.b = (DispatchEntity*)a;
                msg.c = kind;
                gMessageDispatcher->send(msg, 1);
                if (kind != OBB_EV_Hit && kind != OBB_EV_Smash && ((a->flags >> 16) & 1 || bounced)) {
                    b->addScore(kind);
                }
            }
        }
    }
    if (*depth == 0.0f) {
        Collision_SeparateSpheres(a, b, t);
        entries[0].obj = NULL;
    } else {
        Collision_Separate(a, b, *depth, *normal, point, t, 1);
        entries[0].obj = NULL;
    }
    entries[1].obj = NULL;
}
#else
INCLUDE_RODATA("src/seg2/collision_grid", sCoinIconOffset);

INCLUDE_RODATA("src/seg2/collision_grid", D_800B860C);

INCLUDE_ASM("src/seg2/collision_grid", handleContact__13CollisionGridP10GameObjectT1PfP5Vec3fT4);
#endif

// Updates obj's place in the grid after it moved (moved: mark it); objects spanning more than
// two bands leave the grid, objects outside it are removed (vfunc38). Then collides it with
// its bands if it moved and the grid is live (unk0).
#ifdef NON_MATCHING
void CollisionGrid::updateObject(GameObject* obj, s32 moved) {  // differs: band addresses computed as this + (i * 24 + 8) instead of (i * 24 + this) + 8
    s32 skip = 0;
    CollisionGridLink* link;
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
    oldLo = link->getLowBand();
    oldHi = link->getHighBand();
    lo = BAND(obj->getBottom());
    hi = BAND(obj->getTop());
    if (hi - lo >= 2) {
        obj->setPassThrough();
        return;
    }
    if (lo < 0 || hi >= 32) {
        obj->remove();
        return;
    }
    if (lo != oldLo || hi != oldHi) {
        if (lo != oldLo && hi != oldLo) {
            bands[oldLo].unlink(obj);
        }
        if (lo != oldHi && hi != oldHi && oldLo != oldHi) {
            bands[oldHi].unlink(obj);
        }
        if (lo != oldLo && lo != oldHi) {
            bands[lo].insertSorted(obj);
        }
        if (hi != oldHi && hi != oldLo && hi != lo) {
            bands[hi].insertSorted(obj);
        }
        link->setLowBand(lo);
        link->setHighBand(hi);
    }
    bands[lo].resortObject(obj, moved);
    if (lo != hi) {
        bands[hi].resortObject(obj, moved);
    }
    if (moved && unk0) {
        bands[lo].collideNeighbors(obj);
        if (lo != hi) {
            bands[hi].collideNeighbors(obj);
        }
    }
}
#else
INCLUDE_ASM("src/seg2/collision_grid", updateObject__13CollisionGridP10GameObjectl);
#endif

// The nearest object around obj (in its band below and above) that accept() takes, within
// range; band lo is searched twice (the second search was meant for hi).
#ifdef NON_MATCHING
GameObject* CollisionGrid::findNearestAround(GameObject* obj, s32 (*accept)(GameObject*), f32 range) {  // differs: register allocation; the distance helper
    Vec3f pos;
    Vec3f p;
    GameObject* r1 = NULL;
    GameObject* r2 = r1;
    s32 lo;
    s32 hi;

    obj->getObjectCenter(&pos);
    lo = BAND(pos.y - range);
    hi = BAND(pos.y + range);
    if ((u32)lo < 32) {
        r1 = bands[lo].findNearest(obj, accept, range);
    }
    if ((u32)hi < 32 && lo < hi) {
        r2 = bands[lo].findNearest(obj, accept, range);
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
        r1->getObjectCenter(&p);
        d1 = distance(&pos, &p);
        d1 -= r1->getBoundRadius();
        r2->getObjectCenter(&p);
        d2 = distance(&pos, &p);
        if (d1 < d2 - r2->getBoundRadius()) {
            return r1;
        }
        return r2;
    }
}
#else
INCLUDE_ASM("src/seg2/collision_grid", findNearestAround__13CollisionGridP10GameObjectPFP10GameObject_lf);
#endif

// The first object (other than skip) whose sphere touches the sphere (pos, radius): searches
// the bands skip lies in first, then the bands of the sphere.
GameObject* CollisionGrid::findTouching(Vec3f* pos, f32 radius, GameObject* skip) {
    GameObject* r;
    s32 lo = BAND(pos->y - radius);
    s32 hi = BAND(pos->y + radius);
    s32 skipLo = -1;
    s32 skipHi = -1;

    if (skip != NULL) {
        skipLo = BAND(skip->getBottom());
        skipHi = BAND(skip->getTop());
    }
    if (lo <= 0 || hi >= 32) {
        return NULL;
    }
    if (lo == skipLo || lo == skipHi) {
        r = bands[lo].findTouching(pos, radius, skip);
        if (r != NULL && r != skip) {
            return r;
        }
    }
    if (hi == skipLo || hi == skipHi) {
        r = bands[hi].findTouching(pos, radius, skip);
        if (r != NULL && r != skip) {
            return r;
        }
    }
    r = bands[lo].findTouching(pos, radius, NULL);
    if (r != NULL && r != skip) {
        return r;
    }
    if (lo != hi) {
        r = bands[hi].findTouching(pos, radius, NULL);
        if (r != NULL && r != skip) {
            return r;
        }
    }
    return NULL;
}

// obj's vfunc33 values, or its stand-in's while it is in a contact.
void CollisionGrid::getSphere(GameObject* obj, Vec3f* v, f32* f) {
    CollisionGrid_Entry* e = &entries[0];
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
    obj->getMotion(v, f);
}

// obj's vfunc30 values, or its stand-in's.
void CollisionGrid::getOrientation(GameObject* obj, Vec3f* a, Vec3f* b) {
    CollisionGrid_Entry* e = &entries[0];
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
    obj->getOrientation(a, b);
}

// obj's position, or its stand-in's.
void CollisionGrid::getPosition(GameObject* obj, Vec3f* out) {
    CollisionGrid_Entry* e = &entries[0];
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
CollisionGrid_Entry* CollisionGrid::findEntry(GameObject* obj) {
    if (obj == entries[0].obj) {
        return &entries[0];
    }
    if (obj == entries[1].obj) {
        return &entries[1];
    }
    return NULL;
}

// Takes obj out of the grid.
void CollisionGrid::remove(GameObject* obj) {
    if (!((obj->flags >> 7) & 1)) {
        CollisionGridLink* link = &obj->link;
        s32 lo = link->getLowBand();
        s32 hi = link->getHighBand();
        link->setLowBand(-2);
        link->setHighBand(-2);
        bands[lo].unlink(obj);
        if (lo < hi) {
            bands[hi].unlink(obj);
        }
        link->flags |= 2;
    }
}

// Puts obj into the grid if it fits (at most two bands, inside the grid).
void CollisionGrid::insert(GameObject* obj) {
    if ((obj->flags >> 7) & 1) {
        s32 lo = BAND(obj->getBottom());
        s32 hi = BAND(obj->getTop());
        if (hi - lo < 2 && lo >= 0 && hi < 32) {
            CollisionGridLink* link = &obj->link;
            link->reset();
            link->setLowBand(lo);
            link->setHighBand(hi);
            bands[lo].insertSorted(obj);
            if (lo < hi) {
                bands[hi].insertSorted(obj);
            }
        }
    }
}

void CollisionGrid::updateBands() {
    s32 i;
    for (i = 0; i < 32; i++) {
        bands[i].func_800EF490();
    }
}

void CollisionGrid::tick(s32 dt) {
    s32 i;
    unk4 += dt;
    for (i = 0; i < 32; i++) {
        bands[i].func_800EF498();
    }
}

void CollisionGrid::reset() {
    s32 i;
    unk0 = 0;
    unk4 = 0;
    for (i = 0; i < 32; i++) {
        bands[i].set(i);
    }
}

CollisionGrid::~CollisionGrid() {
}

CollisionGrid::CollisionGrid() : unk0(0), unk4(0) {
}

// The distance from pos to obj's sphere.
f32 Collision_DistanceToSphere(Vec3f* pos, GameObject* obj) {
    Vec3f p;
    f32 d;
    obj->getObjectCenter(&p);
    d = distance(pos, &p);
    return d - obj->getBoundRadius();
}

void CollisionBand::resort(GameObject* obj, s32 moved) {
    resortObject(obj, moved);
}

// Whether a and b touch (collidesWith); while nested, a pair that ignores each other
// (unk8C both ways) does not.
s32 CollisionBand::testContact(GameObject* a, GameObject* b, f32* d, Vec3f* normal, Vec3f* point) {
    if (depth >= 2) {
        s32 x = 0;
        if (a->link.last == b) {
            x = b->link.last == a;
        }
        if (x) {
            return 0;
        }
    }
    return a->collidesWith(b, d, normal, point);
}

void CollisionBand::reportContact(GameObject* a, GameObject* b, f32* d, Vec3f* normal, Vec3f* point) {
    gCollisionManager->table.handleContact(a, b, d, normal, point);
}

// Handles a contact between a and b if they touch.
s32 WorldCollision::testAndSeparate(GameObject* a, GameObject* b) {
    Vec3f normal;
    Vec3f point;
    f32 d;

    s32 r;
    if (!a->testCollision(b, &d, &normal, &point)) {
        r = 0;
    } else {
        Collision_Separate(a, b, d, normal, &point, 1.0f, 0);
        r = 1;
    }
    return r;
}

// CollisionBand's inline members come out here, after the ordinary functions (#pragma
// implementation): func_800EF490, func_800EF498, set, the destructor and the constructor.
