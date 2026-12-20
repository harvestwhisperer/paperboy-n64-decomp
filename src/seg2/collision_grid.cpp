#pragma implementation "collision_grid.h"
#include "common.h"
#include "types/game.h"
#include "types/collision_grid.h"
#include "types/game_object.h"
#include "types/collision_manager.h"
#include "types/chase_camera.h"
#include "types/collide_object.h"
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
#include "ids/objects.h"
#include "ids/tokens/obb.h"

s32 sSeparateDepth = 0;

// The deepest nesting of collideNeighbors.
extern const s32 kMaxContactDepth = 5;

// The grid band holding y: 32 bands of 64 units over -1024..1024.
static inline s32 bandAt(f32 y) {
    return (s32)(y * 2.0f + 2048.0f) >> 7;
}

// Small vector helpers, inlined everywhere.
static inline void vec3_sub(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void vec3_add(Vec3f* v, Vec3f* d) {
    v->x += d->x;
    v->y += d->y;
    v->z += d->z;
}

static inline f32 vec3_dot(Vec3f* a, Vec3f* b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline f32 absf(f32 x) {
    if (x < 0.0f) {
        return -x;
    }
    return x;
}

static inline void vec3_scaleTo(Vec3f* out, Vec3f* v, f32 s) {
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static inline void vec3_scale(Vec3f* v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void vec3_sum(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

// The speed of a against b along n.
static inline f32 relativeSpeed(Vec3f* a, Vec3f* b, Vec3f* n) {
    return (a->x - b->x) * n->x + (a->y - b->y) * n->y + (a->z - b->z) * n->z;
}

static inline f32 vec3_length(Vec3f* v) {
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline f32 distance(Vec3f* a, Vec3f* b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

static inline MessageDispatcher* dispatcher() {
    return gMessageDispatcher;
}

// obj's link node of band b's parity.
static inline CollisionGridNode* bandNode(CollisionBand* b, GameObject* obj) {
    CollisionGridLink* link = obj->getLink();
    return &link->nodes[b->parity];
}

// Collides obj with its neighbours in this band (those whose x range can overlap its own,
// skipping pairs that share their other band unless it starts here); handles the first
// contact found. Nested calls stop at depth 6.
s32 CollisionBand::collideNeighbors(GameObject* obj) {
    Vec3f normal;
    Vec3f point;
    f32 d;
    GameObject* cur;
    CollisionGridLink* link = obj->getLink();
    f32 x;

    point.z = 0.0f;
    point.y = 0.0f;
    point.x = 0.0f;
    depth++;
    if (depth > kMaxContactDepth) {
        depth--;
        return 0;
    }
    x = obj->getRight();
    cur = link->nodes[parity].next;
    while (1) {
        CollisionGridLink* curLink;
        u32 f;
        if (cur == NULL) {
            break;
        }
        if (x < cur->getLeft()) {
            break;
        }
        curLink = cur->getLink();
        f = link->flags & curLink->flags;
        if (!(f & GRIDLINK_TWO_BANDS) || (f & mask)) {
            d = 0.0f;
            if (testContact(obj, cur, &d, &normal, &point)) {
                reportContact(obj, cur, &d, &normal, &point);
                depth--;
                return 1;
            }
        }
        cur = curLink->nodes[parity].next;
    }
    x = obj->getLeft() - 64.0f;
    cur = link->nodes[parity].prev;
    while (1) {
        CollisionGridLink* curLink;
        u32 f;
        if (cur == NULL) {
            break;
        }
        if (cur->getLeft() < x) {
            break;
        }
        curLink = cur->getLink();
        f = link->flags & curLink->flags;
        if (!(f & GRIDLINK_TWO_BANDS) || (f & mask)) {
            d = 0.0f;
            if (testContact(obj, cur, &d, &normal, &point)) {
                reportContact(obj, cur, &d, &normal, &point);
                depth--;
                return 1;
            }
        }
        cur = curLink->nodes[parity].prev;
    }
    depth--;
    return 0;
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

void CollisionBand::reportContact(GameObject* a, GameObject* b, f32* d, Vec3f* normal, Vec3f* point) {
    gCollisionManager->table.handleContact(a, b, d, normal, point);
}

// Whether a and b touch (collidesWith); while nested, a pair that ignores each other
// (DispatchEntity::ignored, both ways) does not.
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

// The first object of this band (other than skip) whose sphere touches the sphere (pos, radius).
GameObject* CollisionBand::findTouching(Vec3f* pos, f32 radius, GameObject* skip) {
    GameObject* cur;
    GameObject* n;
    f32 lim;
    Vec3f p;
    f32 r;

    if (head == NULL) {
        return NULL;
    }
    lim = pos->x - 64.0f - radius;
    if (skip == NULL) {
        if (lim < 0.0f) {
            cur = head;
            n = bandNode(this, cur)->next;
            while (1) {
                if (n == NULL) {
                    break;
                }
                if (lim < n->getLeft()) {
                    break;
                }
                cur = n;
                n = bandNode(this, cur)->next;
            }
        } else {
            cur = tail;
            n = bandNode(this, cur)->prev;
            while (1) {
                if (n == NULL) {
                    break;
                }
                if (n->getLeft() < lim) {
                    break;
                }
                cur = n;
                n = bandNode(this, cur)->prev;
            }
        }
    } else {
        cur = skip;
        n = bandNode(this, cur)->next;
        while (1) {
            if (n == NULL) {
                break;
            }
            if (lim < n->getLeft()) {
                break;
            }
            cur = n;
            n = bandNode(this, cur)->next;
        }
        n = bandNode(this, cur)->prev;
        while (1) {
            if (n == NULL) {
                break;
            }
            if (n->getLeft() < lim) {
                break;
            }
            cur = n;
            n = bandNode(this, cur)->prev;
        }
    }
    if (cur == NULL) {
        return NULL;
    }
    while (1) {
        if (cur == NULL) {
            break;
        }
        cur->getObjectCenter(&p);
        r = cur->getBoundRadius();
        if (p.x - r > pos->x + radius) {
            return NULL;
        }
        if (distance(pos, &p) - radius <= r && cur != skip) {
            return cur;
        }
        cur = bandNode(this, cur)->next;
    }
    return NULL;
}

// Moves obj to its place in this band's order after its x changed.
void CollisionBand::resortObject(GameObject* obj, s32 moved) {
    GameObject* p;
    GameObject* n;
    GameObject* cur = bandNode(this, obj)->prev;
    f32 x = obj->getLeft();

    if (cur != NULL && x < cur->getLeft()) {
        p = bandNode(this, obj)->prev;
        n = bandNode(this, obj)->next;
        if (p != NULL) {
            bandNode(this, p)->next = n;
        } else {
            head = n;
        }
        if (n != NULL) {
            bandNode(this, n)->prev = p;
        } else {
            tail = p;
        }
        do {
            cur = bandNode(this, cur)->prev;
            if (cur == NULL) {
                bandNode(this, obj)->next = head;
                bandNode(this, obj)->prev = NULL;
                bandNode(this, head)->prev = obj;
                head = obj;
                return;
            }
        } while (x < cur->getLeft());
        bandNode(this, obj)->prev = cur;
        bandNode(this, obj)->next = bandNode(this, cur)->next;
        bandNode(this, bandNode(this, obj)->prev)->next = obj;
        bandNode(this, bandNode(this, obj)->next)->prev = obj;
    } else {
        cur = bandNode(this, obj)->next;
        if (cur == NULL || !(cur->getLeft() < x)) {
            return;
        }
        p = bandNode(this, obj)->prev;
        n = bandNode(this, obj)->next;
        if (p != NULL) {
            bandNode(this, p)->next = n;
        } else {
            head = n;
        }
        if (n != NULL) {
            bandNode(this, n)->prev = p;
        } else {
            tail = p;
        }
        do {
            cur = bandNode(this, cur)->next;
            if (cur == NULL) {
                bandNode(this, obj)->next = NULL;
                bandNode(this, obj)->prev = tail;
                bandNode(this, tail)->next = obj;
                tail = obj;
                return;
            }
        } while (cur->getLeft() < x);
        bandNode(this, obj)->prev = bandNode(this, cur)->prev;
        bandNode(this, obj)->next = cur;
        bandNode(this, bandNode(this, obj)->prev)->next = obj;
        bandNode(this, bandNode(this, obj)->next)->prev = obj;
    }
}

void CollisionBand::resort(GameObject* obj, s32 moved) {
    resortObject(obj, moved);
}

// Inserts obj in this band, ordered by its low x.
void CollisionBand::insertSorted(GameObject* obj) {
    CollisionGridLink* link = obj->getLink();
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
        CollisionGridLink* curLink = cur->getLink();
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
void CollisionBand::unlink(GameObject* obj) {
    GameObject* p = bandNode(this, obj)->prev;
    if (p != NULL) {
        bandNode(this, p)->next = bandNode(this, obj)->next;
    } else {
        head = bandNode(this, obj)->next;
    }
    GameObject* n = bandNode(this, obj)->next;
    if (n != NULL) {
        bandNode(this, n)->prev = bandNode(this, obj)->prev;
    } else {
        tail = bandNode(this, obj)->prev;
    }
    bandNode(this, obj)->next = NULL;
    bandNode(this, obj)->prev = NULL;
}

// The nearest object of this band around obj that accept() takes, if nearer than range
// (distance between the spheres).
GameObject* CollisionBand::findNearest(GameObject* obj, s32 (*accept)(GameObject*), f32 range) {
    GameObject* best = NULL;
    GameObject* cur;
    Vec3f pos;
    Vec3f p;
    f32 dist;

    obj->getObjectCenter(&pos);
    cur = obj;
    do {
        cur = bandNode(this, cur)->prev;
        if (cur == NULL) {
            goto back;
        }
    } while (!accept(cur));
    if (pos.x - (cur->getLeft() + 64.0f) < range) {
        while (1) {
            cur->getObjectCenter(&p);
            dist = distance(&pos, &p) - cur->getBoundRadius();
            if (dist < range) {
                best = cur;
                range = dist;
            }
            do {
                cur = bandNode(this, cur)->prev;
                if (cur == NULL) {
                    goto back;
                }
                if (pos.x - (cur->getLeft() + 64.0f) >= range) {
                    goto back;
                }
            } while (!accept(cur));
        }
    }
back:
    cur = obj;
    do {
        cur = bandNode(this, cur)->next;
        if (cur == NULL) {
            goto done;
        }
    } while (!accept(cur));
    if (cur->getLeft() - pos.x < range) {
        while (1) {
            cur->getObjectCenter(&p);
            dist = distance(&pos, &p) - cur->getBoundRadius();
            if (dist < range) {
                best = cur;
                range = dist;
            }
            do {
                cur = bandNode(this, cur)->next;
                if (cur == NULL) {
                    goto done;
                }
                if (cur->getLeft() - pos.x >= range) {
                    goto done;
                }
            } while (!accept(cur));
        }
    }
done:
    return best;
}

// Pushes a and b apart along normal: a by -t of the push, b by 1 - t, each only if it is
// pushable (flags 0x40); the push is depth * 1.25 along the normal. The last test has two equal
// arms, which the compiler merged: the ROM shows that it compared a long sum over va, not which.
void Collision_PushApart(GameObject* a, GameObject* b, f32 depth, Vec3f normal, Vec3f* point, f32 t, s32 flag) {
    Vec3f posA;
    Vec3f posB;
    Vec3f va;
    Vec3f vb;
    Vec3f diff;
    Vec3f dir;
    Vec3f push;
    Vec3f delta;
    f32 speeds[2];
    f32 dist;
    f32 s;
    Vec3f unused;
    f32 scale = depth * 1.25f;
    Vec3f* v = &va;

    a->getMotion(v, &speeds[0]);
    b->getMotion(&vb, &speeds[1]);
    vec3_sub(&diff, &va, &vb);
    dist = sqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
    vec3_normalize(&diff, &dir);
    s = -vec3_dot(&normal, &dir) * dist;
    vec3_scaleTo(&push, &normal, s);
    vec3_scale(&normal, scale);
    a->copyPosition(&posA);
    b->copyPosition(&posB);
    do {
    } while (0);
    if (a->isMovable()) {
        vec3_scaleTo(&delta, &normal, -t);
        vec3_add(&posA, &delta);
        a->moveTo(&posA, 0);
    }
    if (b->isMovable()) {
        vec3_scaleTo(&delta, &normal, 1.0f - t);
        vec3_add(&posB, &delta);
        b->moveTo(&posB, 1);
    }
    if (a->isMovable()) {
        if (push.x * normal.x + push.y * normal.y + push.z * normal.z < relativeSpeed(v, &vb, &normal)) {
            a->moveTo(&posA, 1);
        } else {
            a->moveTo(&posA, 1);
        }
    }
}

// Separates a and b after a contact (unless one ignores the other or the depth is below
// 1/16), then, outside nested calls, puts each pushed object back on the ground.
void Collision_Separate(GameObject* a, GameObject* b, f32 depth, Vec3f normal, Vec3f* point, f32 t, s32 flag) {
    Vec3f pos;
    GolTriangle triA;
    GolTriangle triB;

    if (a == b->getParent()) {
        return;
    }
    if (b == a->getParent()) {
        return;
    }
    if (depth < 0.0625f) {
        return;
    }
    sSeparateDepth++;
    Collision_PushApart(a, b, depth, normal, point, t, flag);
    sSeparateDepth--;
    if (sSeparateDepth > 0) {
        return;
    }
    if (a->isMovable()) {
        a->copyPosition(&pos);
        if (a->followsGround()) {
            Ground_DropPoint(&pos, &triA);
        } else {
            gCollisionManager->ground.liftToGround(&pos);
        }
        a->moveTo(&pos, 0);
    }
    if (b->isMovable()) {
        b->copyPosition(&pos);
        if (b->followsGround()) {
            Ground_DropPoint(&pos, &triB);
        } else {
            gCollisionManager->ground.liftToGround(&pos);
        }
        b->moveTo(&pos, 0);
    }
    sSeparateDepth = 0;
}

// Separates two touching spheres a and b (no depth from a contact): each moves by half the
// overlap; an object of kind 6 or 20 against one of kind 24 instead moves its target point
// out of the other's sphere.
void Collision_SeparateSpheres(GameObject* a, GameObject* b, f32 t) {
    Vec3f posA;
    Vec3f posB;
    Vec3f dir;
    f32 ra;
    f32 rb;

    if (a == b->getParent()) {
        return;
    }
    if (b == a->getParent()) {
        return;
    }
    s32 ka = a->getDesc()->objectClass;
    s32 kb = b->getDesc()->objectClass;
    if (kb == OBJCLASS_CHASE_CAMERA) {
        s32 k = ka;
        ka = kb;
        kb = k;
        GameObject* o = a;
        a = b;
        b = o;
    }
    if (ka == OBJCLASS_CHASE_CAMERA && (kb == OBJCLASS_HOUSE || kb == OBJCLASS_COLLIDE)) {
        Vec3f target = ((ChaseCamera*)a)->trailPoint;
        Vec3f d;
        Vec3f away;
        a->getObjectCenter(&posA);
        b->getObjectCenter(&posB);
        ra = a->getBoundRadius();
        rb = b->getBoundRadius();
        away.x = posA.x - posB.x;
        away.y = posA.y - posB.y;
        away.z = 0.0f;
        vec3_normalize(&away, &away);
        vec3_scale(&away, ra + rb + 1.0f);
        vec3_sum(&d, &away, &posB);
        d.z = target.z;
        ((ChaseCamera*)a)->trailPoint = d;
    } else {
        Vec3f delta;
        GolTriangle tri;
        a->getObjectCenter(&posA);
        b->getObjectCenter(&posB);
        ra = a->getBoundRadius();
        rb = b->getBoundRadius();
        vec3_sub(&dir, &posB, &posA);
        f32 dist = vec3_length(&dir);
        vec3_normalize(&dir, &dir);
        a->getPosition(&posA);
        b->getPosition(&posB);
        f32 overlap = ra + rb - dist;
        vec3_scaleTo(&delta, &dir, -overlap);
        vec3_add(&posA, &delta);
        vec3_scaleTo(&delta, &dir, overlap);
        vec3_add(&posB, &delta);
        Driving_SnapToGround(&posA, &tri);
        Driving_SnapToGround(&posB, &tri);
        if (a->isMovable()) {
            gCollisionManager->ground.liftToGround(&posA);
            a->moveTo(&posA, 0);
        }
        if (b->isMovable()) {
            gCollisionManager->ground.liftToGround(&posB);
            b->moveTo(&posB, 0);
        }
    }
}

// The distance from pos to obj's sphere.
f32 Collision_DistanceToSphere(Vec3f* pos, GameObject* obj) {
    Vec3f p;
    f32 d;
    obj->getObjectCenter(&p);
    d = distance(pos, &p);
    return d - obj->getBoundRadius();
}

CollisionGrid::CollisionGrid() : enabled(0), clock(0) {
}

CollisionGrid::~CollisionGrid() {
}

void CollisionGrid::reset() {
    s32 i;
    enabled = 0;
    clock = 0;
    for (i = 0; i < 32; i++) {
        bands[i].set(i);
    }
}

void CollisionGrid::tick(s32 dt) {
    s32 i;
    clock += dt;
    for (i = 0; i < 32; i++) {
        bands[i].tick();
    }
}

void CollisionGrid::shutdown() {
    s32 i;
    for (i = 0; i < 32; i++) {
        bands[i].shutdown();
    }
}

// Puts obj into the grid if it fits (at most two bands, inside the grid).
void CollisionGrid::insert(GameObject* obj) {
    if (obj->isPassThrough()) {
        s32 lo = bandAt(obj->getBottom());
        s32 hi = bandAt(obj->getTop());
        if (hi - lo < 2 && lo >= 0 && hi < 32) {
            CollisionGridLink* link = obj->getLink();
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

// Takes obj out of the grid.
void CollisionGrid::remove(GameObject* obj) {
    if (!obj->isPassThrough()) {
        CollisionGridLink* link = &obj->link;
        s32 lo = link->getLowBand();
        s32 hi = link->getHighBand();
        link->setLowBand(-2);
        link->setHighBand(-2);
        bands[lo].unlink(obj);
        if (lo < hi) {
            bands[hi].unlink(obj);
        }
        link->flags |= GRIDLINK_REMOVED;
    }
}

// Handles a contact between a and b: records both as the grid's stand-ins, works out the
// share of the push from their masses (getMass) and pushability, lets a bouncing object
// rebound, sends the hit messages (EV_Bump..EV_Smash) through the dispatcher once per pair every
// 333 ticks, scores a delivery icon ("GIcoin"), and separates them.
void CollisionGrid::handleContact(GameObject* a, GameObject* b, f32* depth, Vec3f* normal, Vec3f* point) {
    Vec3f diff;
    memset(&diff, 0, sizeof(diff));
    f32 ma = a->getMass();
    f32 mb = b->getMass();

    if (b->isCollideObject()) {
        if (a->isPlayerObject()) {
            gPlayer->groundObject = (CollideObject*)b;
            return;
        }
    }
    if (a->isCollideObject()) {
        if (b->isPlayerObject()) {
            gPlayer->groundObject = (CollideObject*)a;
            return;
        }
    }
    entries[0].obj = a;
    a->copyPosition(&entries[0].pos);
    a->getOrientation(&entries[0].dir, &entries[0].up);
    a->getMotion(&entries[0].velocity, &entries[0].speed);
    entries[1].obj = b;
    b->copyPosition(&entries[1].pos);
    b->getOrientation(&entries[1].dir, &entries[1].up);
    b->getMotion(&entries[1].velocity, &entries[1].speed);

    DispatchMessage msg;
    s32 bounced = FALSE;
    f32 share;
    if (!a->isMovable() || mb < 1.0f) {
        share = 0.0f;
    } else if (!b->isMovable() || ma < 1.0f) {
        share = 1.0f;
    } else {
        share = mb / (ma + mb);
    }

    Vec3f vel;
    memset(&vel, 0, sizeof(vel));
    f32 speed = 0.0f;
    if (a->isPlayerObject()) {
        a->getMotion(&vel, &speed);
    } else if (b->isPlayerObject()) {
        b->getMotion(&vel, &speed);
    }
    if (a->isPlayerObject()) {
        if (gPlayer->rightIfFlipped() == 0 && vel.z < -10.0f && entries[0].pos.z > point->z) {
            bounced = TRUE;
            gPlayer->bounced = bounced;
            vel.z = -(vel.z * 0.8f);
            a->setMotion(&vel, speed);
        }
    } else if (b->isPlayerObject()) {
        if (gPlayer->rightIfFlipped() == 0 && vel.z < -10.0f && entries[1].pos.z > point->z) {
            bounced = TRUE;
            gPlayer->bounced = bounced;
            vel.z = -(vel.z * 0.8f);
            b->setMotion(&vel, speed);
        }
    }

    CollisionGridLink* linkA = a->getLink();
    CollisionGridLink* linkB = b->getLink();
    GameObject* lastA = linkA->last;
    u32 timeA = linkA->lastTime;
    GameObject* lastB = linkB->last;
    u32 timeB = linkB->lastTime;
    linkA->last = b;
    linkA->lastTime = clock;
    linkB->last = a;
    linkB->lastTime = clock;
    if ((lastA != b || (u32)clock >= timeA + 333) && (lastB != a || (u32)clock >= timeB + 333)) {
        if (a->hasCoin()) {
            if (b->isPaper()) {
                if (!a->isCoinDropped()) {
                    s8 id = gLevelTable->findCoinObject(a);
                    if (gGameSubContext->isCoinFound(id) == 0) {
                        gGameSubContext->setCoinFound(id);
                        a->flags |= GAMEOBJ_COIN_DROPPED;
                        if (a->isInstanced()) {
                            Vec3f v;
                            memset(&v, 0, sizeof(v));
                            Vec3f offset = { 0.0f, 20.0f, 0.0f };
                            a->shoot(&offset, &v, "GIcoin");
                            ((ParticleEffect*)gPlayer->findScriptEffect(0xE))->emit(a, NULL, -1);
                            ((ParticleEffect*)gPlayer->findScriptEffect(0xD))->emit(a, NULL, -1);
                            gPlayer->playSound(S_COIN);
                        }
                    }
                }
            }
        } else if (b->hasCoin()) {
            if (a->isPaper()) {
                if (!b->isCoinDropped()) {
                    s8 id = gLevelTable->findCoinObject(b);
                    if (gGameSubContext->isCoinFound(id) == 0) {
                        gGameSubContext->setCoinFound(id);
                        b->flags |= GAMEOBJ_COIN_DROPPED;
                        if (b->isInstanced()) {
                            Vec3f v;
                            memset(&v, 0, sizeof(v));
                            Vec3f offset = { 0.0f, 20.0f, 0.0f };
                            b->shoot(&offset, &v, "GIcoin");
                            ((ParticleEffect*)gPlayer->findScriptEffect(0xE))->emit(b, NULL, -1);
                            ((ParticleEffect*)gPlayer->findScriptEffect(0xD))->emit(b, NULL, -1);
                            gPlayer->playSound(S_COIN);
                        }
                    }
                }
            }
        }
        vec3_sub(&diff, &entries[0].velocity, &entries[1].velocity);
        s32 extra = 0; // added to every limit
        f32 dist = vec3_length(&diff);
        if (*depth != 0.0f && !a->isPaper() && !b->isPaper()) {
            dist = (dist + absf(vec3_dot(&diff, normal))) * 0.5f;
        }
        msg.set(b, a, OBB_EV_None);
        if (a->isPlayerObject() && b->getDesc()->slamSpeed * 3 + extra <= dist) {
            if (bounced) {
                a->bump(b);
                msg.set(a, b, OBB_EV_Bump);
            } else {
                a->crash(b);
                msg.set(a, b, OBB_EV_Smash);
            }
            dispatcher()->send(msg, SEND_TO_FIRST);
        } else if (b->getDesc()->slamSpeed + extra <= dist) {
            if (a->isPlayerObject() && bounced) {
                a->bump(b);
                msg.set(a, b, OBB_EV_Bump);
            } else {
                a->crash(b);
                msg.set(a, b, OBB_EV_Slam);
            }
            dispatcher()->send(msg, SEND_TO_FIRST);
            if (b->isPaper() || bounced) {
                a->addScore(msg.c);
            }
        } else if (a->isPlayerObject() && (b->getDesc()->slamSpeed + b->getDesc()->bumpSpeed) / 2 + extra <= dist) {
            a->bump(b);
            msg.set(a, b, OBB_EV_Hit);
            dispatcher()->send(msg, SEND_TO_FIRST);
        } else if (b->getDesc()->bumpSpeed + extra <= dist) {
            if (a->isPlayerObject()) {
                a->bump(b);
                msg.set(a, b, OBB_EV_Bump);
                dispatcher()->send(msg, SEND_TO_FIRST);
            } else {
                a->bump(b);
                msg.set(a, b, OBB_EV_Bump);
                dispatcher()->send(msg, SEND_TO_FIRST);
            }
            if (b->isPaper() || bounced) {
                a->addScore(msg.c);
            }
        }
        if (b->isPlayerObject() && a->getDesc()->slamSpeed * 3 + extra <= dist) {
            if (bounced) {
                b->bump(a);
                msg.set(b, a, OBB_EV_Bump);
            } else {
                b->crash(a);
                msg.set(b, a, OBB_EV_Smash);
            }
            dispatcher()->send(msg, SEND_TO_FIRST);
        } else if (a->getDesc()->slamSpeed + extra < dist) {
            if (b->isPlayerObject() && bounced) {
                b->bump(a);
                msg.set(b, a, OBB_EV_Bump);
            } else {
                b->crash(a);
                msg.set(b, a, OBB_EV_Slam);
            }
            dispatcher()->send(msg, SEND_TO_FIRST);
            if (a->isPaper() || bounced) {
                b->addScore(msg.c);
            }
        } else if (b->isPlayerObject() && (b->getDesc()->slamSpeed + b->getDesc()->bumpSpeed) / 2 + extra <= dist) {
            b->bump(a);
            msg.set(b, a, OBB_EV_Hit);
            dispatcher()->send(msg, SEND_TO_FIRST);
        } else if (a->getDesc()->bumpSpeed + extra < dist) {
            if (b->isPlayerObject()) {
                b->bump(a);
                msg.set(b, a, OBB_EV_Bump);
                dispatcher()->send(msg, SEND_TO_FIRST);
            } else {
                b->bump(a);
                msg.set(b, a, OBB_EV_Bump);
                dispatcher()->send(msg, SEND_TO_FIRST);
            }
            if (a->isPaper() || bounced) {
                b->addScore(msg.c);
            }
        }
    }
    if (*depth == 0.0f) {
        Collision_SeparateSpheres(a, b, share);
    } else {
        do {
            Collision_Separate(a, b, *depth, *normal, point, share, TRUE);
        } while (0);
    }
    entries[0].obj = NULL;
    entries[1].obj = NULL;
}

// Updates obj's place in the grid after it moved (moved: mark it); objects spanning more than
// two bands leave the grid, objects outside it are removed (remove). Then collides it with
// its bands if it moved and the grid is live (enabled).
void CollisionGrid::updateObject(GameObject* obj, s32 moved) {
    CollisionGridLink* link;
    s32 oldLo;
    s32 oldHi;
    s32 lo;
    s32 hi;

    if (obj->isRemoved() || obj->isPassThrough()) {
        return;
    }
    link = obj->getLink();
    if (moved) {
        link->flags |= GRIDLINK_MOVED;
    }
    oldLo = link->getLowBand();
    oldHi = link->getHighBand();
    lo = bandAt(obj->getBottom());
    hi = bandAt(obj->getTop());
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
    bands[lo].resort(obj, moved);
    if (lo != hi) {
        bands[hi].resort(obj, moved);
    }
    if (moved && enabled) {
        bands[lo].collideNeighbors(obj);
        if (lo != hi) {
            bands[hi].collideNeighbors(obj);
        }
    }
}

// The nearest object around obj (in its band below and above) that accept() takes, within
// range; band lo is searched twice (the second search was meant for hi).
GameObject* CollisionGrid::findNearestAround(GameObject* obj, s32 (*accept)(GameObject*), f32 range) {
    Vec3f pos;
    GameObject* r1 = NULL;
    GameObject* r2 = r1;
    s32 lo;
    s32 hi;

    obj->getObjectCenter(&pos);
    lo = bandAt(pos.y - range);
    hi = bandAt(pos.y + range);
    if (lo >= 0 && lo < 32) {
        r1 = bands[lo].findNearest(obj, accept, range);
    }
    if (hi >= 0 && hi < 32 && lo < hi) {
        r2 = bands[lo].findNearest(obj, accept, range);
    }
    if (r2 == NULL) {
        return r1;
    }
    if (r1 == NULL) {
        return r2;
    }
    f32 d1 = Collision_DistanceToSphere(&pos, r1);
    f32 d2 = Collision_DistanceToSphere(&pos, r2);
    if (d1 < d2) {
        return r1;
    }
    return r2;
}

// The first object (other than skip) whose sphere touches the sphere (pos, radius): searches
// the bands skip lies in first, then the bands of the sphere.
GameObject* CollisionGrid::findTouching(Vec3f* pos, f32 radius, GameObject* skip) {
    GameObject* r;
    s32 lo = bandAt(pos->y - radius);
    s32 hi = bandAt(pos->y + radius);
    s32 skipLo = -1;
    s32 skipHi = -1;

    if (skip != NULL) {
        skipLo = bandAt(skip->getBottom());
        skipHi = bandAt(skip->getTop());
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

// obj's position, or its stand-in's.
void CollisionGrid::getPosition(GameObject* obj, Vec3f* out) {
    CollisionGrid_Entry* e = findEntry(obj);
    if (e != NULL) {
        *out = e->pos;
        return;
    }
    *out = obj->pos;
}

// obj's getOrientation values, or its stand-in's.
void CollisionGrid::getOrientation(GameObject* obj, Vec3f* a, Vec3f* b) {
    CollisionGrid_Entry* e = findEntry(obj);
    if (e != NULL) {
        *a = e->dir;
        *b = e->up;
        return;
    }
    obj->getOrientation(a, b);
}

// obj's getMotion values, or its stand-in's while it is in a contact.
void CollisionGrid::getMotion(GameObject* obj, Vec3f* v, f32* f) {
    CollisionGrid_Entry* e = findEntry(obj);
    if (e != NULL) {
        *v = e->velocity;
        *f = e->speed;
        return;
    }
    obj->getMotion(v, f);
}
