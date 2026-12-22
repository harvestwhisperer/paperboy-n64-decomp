#include "common.h"
#include "types/collision_manager.h"
#include "types/player.h"
#include "types/scripted_object.h"
#include "types/round_clock.h"
#include "types/anim_world_object.h"
#include "types/effect.h"
#include "types/particle_effect.h"
#include "types/odb_file.h"
#include "types/track_obj.h"
#include "types/message_dispatcher.h"
#include "types/tutorial.h"
#include "types/object_behavior.h"
#include "types/object_group_iter.h"
#include "types/object_record_list.h"
#include "types/game_object_manager.h"
#include "types/object_desc_db.h"
#include "types/route.h"
#include "types/motion_state.h"
#include "types/motion_state_factory.h"
#include "types/path.h"
#include "types/region.h"
#include "types/effect_master.h"
#include "types/effect_record.h"
#include "types/gol_animated_entity.h"
#include "types/gol_animation_table.h"
#include "types/track_obj_manager.h"
#include "types/cmb_model_part_data.h"
#include "types/gol_model_entity.h"
#include "types/game.h"
#include "ultra_gu.h"
#include "PR/os_libc.h"
#include "src/main/name_utils.h"
#include "src/seg2/scripted_object.h"
#include "src/seg2/track_obj_manager.h"
#include "src/seg2/message_dispatcher.h"
#include "src/seg2/round_clock.h"
#include "src/seg2/tutorial.h"
#include "src/seg2/script_cache.h"
#include "src/seg2/collision_grid.h"
#include "src/seg2/object_group.h"
#include "src/seg2/object_record_list.h"
#include "src/seg2/game_object_manager.h"
#include "src/seg2/player.h"
#include "src/seg2/motion_state_factory.h"
#include "src/seg2/collision_manager.h"
#include "src/seg2/effect_master.h"
#include "src/seg2/input_router.h"
#include "src/seg2/game_settings.h"
#include "src/seg2/level_table.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/ui_manager.h"
#include "types/strict_path_motion.h"
#include "types/newspaper.h"
#include "types/input_router.h"
#include "types/game_settings.h"
#include "types/level_table.h"
#include "types/ui_manager.h"
#include "types/headline_db.h"
#include "ids/sounds.h"
#include "ids/tokens/obb.h"

static char sAddTimeText[16]; // the seconds ADDTIME added, as text
static Vec3f sScriptPoint;    // what the point getters return

static inline f32 absf(f32 x) {
    if (x < 0.0f) {
        return -x;
    }
    return x;
}

void ScriptedObject::setOdb(OdbFile* odb) {
    this->odb = odb;
}

ScriptedObject* ScriptedObject::targetObject() {
    return target;
}

void ScriptedObject::setScript(ObjectBehavior* script) {
    this->script = script;
}

s32 ScriptedObject::isAwake() {
    return GAMEOBJ_BITS(this)->awake;
}

ObjectBehavior* ScriptedObject::getScript() {
    return script;
}

ObjectGroup* ScriptedObject::getGroups() {
    return groups;
}

u32 ScriptedObject::getGroupCount() {
    return groupCount;
}

s8 ScriptedObject::getRegionIndex() {
    return variantRegion;
}

s8 ScriptedObject::getPathIndex() {
    return pathIndex;
}

u8 ScriptedObject::getState() {
    return state;
}

f32 ScriptedObject::getAnimSpeed() {
    return animSpeed;
}

void ScriptedObject::setAnimSpeed(f32 speed) {
    animSpeed = speed;
}

ScriptedObject::ScriptedObject() {
    sphere = 0xFF;
    script = NULL;
    actions = NULL;
    actionCount = 0;
    groupCount = 0;
    groups = NULL;
    groupMask = 0;
    timerCount = 0;
    timers = NULL;
    slowFrames = 0;
    varCount = 0;
    vars = NULL;
    variantRegion = 0;
    pathIndex = 0;
    slot = NULL;
    sender = NULL;
    other = NULL;
    target = NULL;
    speed = 0.0f;
    animDist = 0.0f;
    animSpeed = 0.0f;
    odb = NULL;
    flags = GAMEOBJ_ACTIVE | GAMEOBJ_AWAKE | GAMEOBJ_INSTANCED | GAMEOBJ_PASS_THROUGH;
    targetPos.x = 0.0f;
    targetPos.y = 0.0f;
    targetPos.z = 0.0f;
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 0.0f;
    speed = 0.0f;
    nearDistSq = 225.0f;
    slowRate = 1.0f / 6.0f;
}

ScriptedObject::~ScriptedObject() {
}

// Whether `to - from` points along `dir`.
s32 Script_IsAhead(Vec3f dir, Vec3f up, Vec3f from, Vec3f to) {
    Vec3f d;
    d.x = to.x - from.x;
    d.y = to.y - from.y;
    d.z = to.z - from.z;
    s32 r = TRUE;
    if (!(dir.x * d.x + dir.y * d.y + dir.z * d.z > 0.0f)) {
        r = FALSE;
    }
    return r;
}

// Whether `to - from` is on the side of the plane through `dir` and `up` the cross product
// points to.
s32 Script_IsOnSide(Vec3f dir, Vec3f up, Vec3f from, Vec3f to) {
    Vec3f side;
    Vec3f d;
    side.x = dir.y * up.z - dir.z * up.y;
    side.y = dir.z * up.x - dir.x * up.z;
    side.z = dir.x * up.y - dir.y * up.x;
    d.x = to.x - from.x;
    d.y = to.y - from.y;
    d.z = to.z - from.z;
    s32 r = TRUE;
    if (!(side.x * d.x + side.y * d.y + side.z * d.z < 0.0f)) {
        r = FALSE;
    }
    return r;
}

static inline void vec3_sum(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void vec3_diff(Vec3f* out, Vec3f* a, Vec3f* b) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void vec3_scaled(Vec3f* out, Vec3f* v, f32 s) {
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static inline void vec3_add(Vec3f* v, Vec3f* d) {
    v->x += d->x;
    v->y += d->y;
    v->z += d->z;
}

static inline void vec3_sub(Vec3f* v, Vec3f* d) {
    v->x -= d->x;
    v->y -= d->y;
    v->z -= d->z;
}

static inline void vec3_scale(Vec3f* v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void vec3_addScaled(Vec3f* v, Vec3f* d, f32 s) {
    Vec3f t;

    vec3_scaled(&t, d, s);
    vec3_add(v, &t);
}

static inline void vec3_negate(Vec3f* v) {
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

static inline f32 vec3_dot(Vec3f* a, Vec3f* b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void vec3_cross(Vec3f* out, Vec3f* a, Vec3f* b) {
    f32 x = a->y * b->z - a->z * b->y;
    f32 y = a->z * b->x - a->x * b->z;
    f32 z = a->x * b->y - a->y * b->x;
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline f32 vec3_length(Vec3f* v) {
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline f32 vec3_distSq(Vec3f* a, Vec3f* b) {
    f32 x = a->x - b->x;
    f32 y = a->y - b->y;
    f32 z = a->z - b->z;
    return x * x + y * y + z * z;
}

static inline s32 vec3_isZero(Vec3f* v) {
    s32 r = FALSE;

    if (v->x == 0.0f && v->y == 0.0f && v->z == 0.0f) {
        r = TRUE;
    }
    return r;
}

static inline u32 memberCount(ObjectGroupIter* it) {
    return it->total;
}

// The next number from the random table.
static inline u16 nextRandom() {
    gRandIndex = (gRandIndex + 1) & (RAND_TABLE_SIZE - 1);
    return gRandTable[gRandIndex];
}

static inline Path* pathAt(GameObject* obj, u32 i) {
    return &obj->items[i];
}

static inline u8 nodeCount(Path* path) {
    return path->count;
}

static inline CmbModelPartData* animPart(GolAnimationTable* anims, u32 i) {
    return &anims->parts[i];
}

static inline f32 modelScale(GolModelBase* model) {
    return model->scale;
}

static inline MessageDispatcher* dispatcher() {
    return gMessageDispatcher;
}

// GolAnimatedEntity's accessors, inlined.
static inline GolAnimationTable* animTable(GolAnimatedEntity* e, s32 index) {
    return e->animSet[index];
}

static inline u16 currentAnim(GolAnimatedEntity* e) {
    return e->animIndex;
}

static inline void startPlaying(GolAnimatedEntity* e) {
    e->flags |= ENTITY_PLAYING;
}

static inline void stopPlaying(GolAnimatedEntity* e) {
    e->flags &= ~ENTITY_PLAYING;
}

static inline GolAnimatedEntity* animEntity(WorldObject* obj) {
    return obj->obj->animEntity;
}

// Shows frame `frame` of animation `anim`.
static inline void poseAnim(GolAnimatedEntity* e, s32 anim, s32 frame) {
    startPlaying(e);
    e->setAnimAt(anim, frame);
    e->poseSkeleton(0);
}

static inline CollisionGrid* collisionGrid() {
    return &gCollisionManager->table;
}

static inline u32 animCount(GolAnimatedEntity* e) {
    return animTable(e, 0)->numParts;
}

static inline s32 isHouse(ObjectDesc* desc) {
    return desc->flags & OBJDESC_HOUSE;
}

static inline s32 isSubscriber(House* house) {
    return house->subscriber;
}

// Classifies `to - from` against `dir` and the side vector `dir x up` (0 to 3).
s32 Script_GetQuadrant(Vec3f dir, Vec3f up, Vec3f from, Vec3f to) {
    Vec3f side;
    Vec3f d;
    side.x = dir.y * up.z - dir.z * up.y;
    side.y = dir.z * up.x - dir.x * up.z;
    side.z = dir.x * up.y - dir.y * up.x;
    d.x = to.x - from.x;
    d.y = to.y - from.y;
    d.z = to.z - from.z;
    f32 along = dir.x * d.x + dir.y * d.y + dir.z * d.z;
    f32 across = side.x * d.x + side.y * d.y + side.z * d.z;
    if (across > absf(along)) {
        return 0;
    }
    if (along > absf(across)) {
        return 1;
    }
    if (-across > absf(along)) {
        return 2;
    }
    return 3;
}

// The direction from `center` towards `pos` moved along `vel` until it leaves the sphere of
// `radius` growing with time (bisected over 0..4 in up to 8 steps), normalized into `out`.
void Script_InterceptDir(Vec3f pos, Vec3f vel, Vec3f center, f32 radius, Vec3f* out) {
    Vec3f rel;
    Vec3f p;
    Vec3f step;
    Vec3f* v = &rel;
    vec3_diff(v, &pos, &center);
    if (vec3_length(&vel) != 0.0f && radius != 0.0f) {
        f32 lo = 0.0f;
        f32 hi = 4.0f;
        f32 reach = radius * hi;
        vec3_scaled(&step, &vel, hi);
        vec3_sum(&p, &rel, &step);
        if (vec3_dot(&p, &p) < reach * reach) {
            s32 i = 0;
            while (hi - lo > 0.1f && i++ < 8) {
                f32 mid = (hi + lo) * 0.5f;
                reach = radius * mid;
                vec3_scaled(&step, &vel, mid);
                vec3_sum(&p, &rel, &step);
                if (vec3_dot(&p, &p) < reach * reach) {
                    hi = mid;
                } else {
                    lo = mid;
                }
            }
        }
        vec3_normalize(&p, out);
    } else {
        vec3_normalize(v, out);
    }
}

void ScriptedObject::reset() {
    state = 0;
    prevState = 0;
    action = 0;
    anim = 0;
    slowFrames = 0;
}

void ScriptedObject::newScript() {
    script = new ObjectBehavior;
}

void ScriptedObject::deleteScript() {
    if (script != NULL) {
        delete script;
    }
}

// Runs the global and per-state work at the start of a round: the base's, the script's
// VAR_SUBSCRIBING from the slot, the script's effects, then EV_Created and EV_InitBehavior.
void ScriptedObject::startObject() {
    GameObject::startObject();
    if (hasVar(OBB_VAR_SUBSCRIBING) != 0) {
        if (slot != NULL) {
            setVar(OBB_VAR_SUBSCRIBING, slot->subscriber);
        }
    }
    u32 i = 0;
    if (script != NULL) {
        for (; i < script->effectCount; i++) {
            Effect* fx = gEffectMaster->create(script->effectNames[i], this);
            fx->activate();
            addEffect(fx);
        }
    }
    handleEvent(OBB_EV_Created);
    handleEvent(OBB_EV_InitBehavior);
    if (desc != NULL) {
        applyHouseMaterials();
    }
    if (slot != NULL && hasVar(OBB_VAR_HASARROW) != 0) {
        House* s = slot;
        u32 n = s->objCount;
        if (n < 2) {
            s->objs[n] = this;
            s->objCount = n + 1;
        }
    }
}

void ScriptedObject::init() {
    findNearGroups();
    if (hasVar(OBB_VAR_NEAR) != 0) {
        s8 d = getVar(OBB_VAR_NEAR);
        nearDistSq = d * d;
    }
}

// Makes the actions `ids` (one per state) and starts the first.
void ScriptedObject::makeMotionStates(u32 count, u8* ids) {
    actionCount = count;
    if (count == 0) {
        actions = NULL;
        return;
    }
    actions = new MotionState*[count];
    for (u32 i = 0; i < count; i++) {
        MotionState* a = gMotionStateFactory->create(ids[i], this);
        actions[i] = a;
    }
    if (desc->movable != 0) {
        flags |= GAMEOBJ_MOVABLE;
    }
    actions[0]->begin();
}

// The groups the script's EV_Near handlers name.
void ScriptedObject::findNearGroups() {
    u32 i = 0;
    if (script != NULL) {
        u32 n = script->countA;
        groupMask = 0;
        for (; i < n; i++) {
            CompiledScript* cmd = script->getTriggerScript(i);
            if (cmd->event == OBB_EV_Near) {
                groupMask |= 1 << cmd->group;
            }
        }
    }
}

// Makes the timers and variables the script asks for (variables from the object's `values`)
// and starts the state's animation.
void ScriptedObject::setupScript() {
    if (script == NULL) {
        varCount = 0;
        vars = NULL;
        timerCount = 0;
        timers = NULL;
        return;
    }
    timerCount = script->timerCount;
    if (timerCount == 0) {
        timers = NULL;
    } else {
        timers = new TimedEvent[timerCount];
        TimedEvent* src = script->timers;
        for (u32 i = 0; i < timerCount; i++) {
            timers[i].copy(&src[i]);
            timers[i].arg = this;
        }
    }
    varCount = script->varCount;
    if (varCount == 0) {
        vars = NULL;
    } else {
        vars = new s32[varCount];
        s32* init = script->varValues;
        for (u32 i = 0; i < varCount; i++) {
            vars[i] = init[i];
        }
        if (values != NULL) {
            for (u32 i = 0; i < varCount; i++) {
                vars[i] = values[i];
            }
        }
    }
    s32 key = script->getBehaviorToken(state);
    if (obj->isAnimated() != 0 && key != OBB_AS_NONE) {
        anim = ((AnimWorldObject*)obj)->data->indexOf(key);
        if (anim != 0xFF) {
            obj->obj->animEntity->setAnim(anim);
        }
    }
}

// Releases the timers, variables, groups, actions, script and object database.
void ScriptedObject::release() {
    if (timers != NULL) {
        delete[] timers;
    }
    timers = NULL;
    timerCount = 0;
    if (vars != NULL) {
        delete[] vars;
        vars = NULL;
    }
    varCount = 0;
    freeGroups();
    if (actions != NULL) {
        for (u32 i = 0; i < actionCount; i++) {
            MotionState* a = actions[i];
            gMotionStateFactory->destroy(a);
        }
        if (actions != NULL) {
            delete[] actions;
        }
        actions = NULL;
        actionCount = 0;
    }
    if (script != NULL) {
        gGameObjectManager->releaseObb(script);
        script = NULL;
    }
    if (odb != NULL) {
        gGameObjectManager->releaseOdb(odb);
        odb = NULL;
    }
    GameObject::release();
}

// The frame update: slowed (flag 0x10) by slowRate for slowFrames frames; runs the state's
// action, plays the animation at a speed matching the movement (flag 4), sends EV_AnimOver or
// EV_AnimLooped when the animation ends, then the sphere and nearby-object messages.
void ScriptedObject::advance(s32 frames) {
    if (isRemoved()) {
        return;
    }
    if (isFrozen()) {
        if ((u32)frames >= slowFrames) {
            unfreeze();
        } else {
            slowFrames -= frames;
            frames = (u32)(slowRate * frames);
            if (frames == 0) {
                return;
            }
        }
    }
    if (!isRunning()) {
        return;
    }
    if (actions != NULL) {
        MotionState* a = actions[action];
        if (a != NULL) {
            a->update(frames);
        }
    }
    if (isAwake()) {
        if (animDist > 0.1f && speed > 0.1f) {
            obj->obj->animEntity->speed = animSpeed * (speed / animDist);
        }
        s32 ended = obj->update(frames);
        if (script == NULL) {
            return;
        }
        switch (ended) {
            case 0:
                break;
            case 1:
                handleEvent(OBB_EV_AnimOver);
                break;
            case 2:
                handleEvent(OBB_EV_AnimLooped);
                break;
        }
        checkRegions();
        sendNear();
    }
    GameObject::advance(frames);
}

// Sends EV_EnterRegion when the object enters one of its watched spheres (REGION_WATCHED) and
// EV_LeaveRegion when it leaves it; `sphere` says which.
void ScriptedObject::checkRegions() {
    u32 n = getRegionCount();
    for (u32 i = 0; i < n; i++) {
        if (spheres[i].flags & REGION_WATCHED) {
            Vec3f p = pos;
            if (spheres[i].contains(&p)) {
                if (!(spheres[i].flags & REGION_INSIDE)) {
                    sphere = i;
                    handleEvent(OBB_EV_EnterRegion);
                    spheres[i].flags |= REGION_INSIDE;
                }
            } else if (spheres[i].flags & REGION_INSIDE) {
                sphere = i;
                handleEvent(OBB_EV_LeaveRegion);
                spheres[i].flags &= ~REGION_INSIDE;
            }
        }
    }
}

// Sends EV_Near to the objects of the groups in groupMask that are near (within nearDistSq on
// the ground plane) or, without a distance, that touch this one.
void ScriptedObject::sendNear() {
    ObjectGroupIter it;
    Vec3f p;
    Vec3f q;
    GameObject* o;
    s32 mask = groupMask;
    s32 g = 0;
    if (nearDistSq > 0.0f) {
        copyPosition(&p);
        for (; mask != 0; mask >>= 1, g++) {
            if (mask & 1) {
                it.start(&groups[g]);
                while ((o = it.nextInWorld()) != NULL) {
                    if (!o->isRetired()) {
                        o->copyPosition(&q);
                        f32 dx = p.x - q.x;
                        f32 dy = p.y - q.y;
                        if (dx * dx + dy * dy <= nearDistSq) {
                            DispatchMessage msg((DispatchEntity*)this, (DispatchEntity*)o, OBB_EV_Near);
                            dispatcher()->send(msg, SEND_TO_FIRST);
                        }
                    }
                }
            }
        }
    } else {
        for (; mask != 0; mask >>= 1, g++) {
            if (mask & 1) {
                it.start(&groups[g]);
                while ((o = it.nextInWorld()) != NULL) {
                    Vec3f normal;
                    Vec3f point;
                    f32 depth;
                    if (testCollision(o, &depth, &normal, &point) != 0) {
                        DispatchMessage msg((DispatchEntity*)this, (DispatchEntity*)o, OBB_EV_Near);
                        dispatcher()->send(msg, SEND_TO_FIRST);
                    }
                }
            }
        }
    }
}

// Runs the script's handler for message `key`: the first command with that key whose group
// holds `other` (0xFF: any) and whose variant is the last sphere (0xFF: any), in the current
// state.
void ScriptedObject::handleEvent(s32 key) {
    s32 active = FALSE;
    if (script != NULL && !isRemoved()) {
        active = !isRetired();
    }
    if (!active) {
        return;
    }
    CompiledScript* cmd = NULL;
    u32 i = 0;
    u32 n = script->countA;
    while (1) {
        if (i >= n) {
            break;
        }
        cmd = script->getTriggerScript(i);
        if (cmd->event == key) {
            break;
        }
        i++;
    }
    if (cmd == NULL) {
        return;
    }
    s32 ok = FALSE;
    while (cmd->event == key) {
        u8 group = cmd->group;
        if (group == 0xFF) {
            ok = TRUE;
        } else if (other != NULL) {
            ok = groups[group].contains(other);
        }
        if (ok) {
            break;
        }
        i++;
        if (i >= n) {
            break;
        }
        cmd = script->getTriggerScript(i);
    }
    if (!ok) {
        return;
    }
    u8 region = cmd->region;
    if (region != 0xFF) {
        ok = FALSE;
        while (1) {
            if (cmd->event != key) {
                goto searched;
            }
            if (region == (u8)sphere) {
                break;
            }
            i++;
            if (i >= n) {
                goto searched;
            }
            cmd = script->getTriggerScript(i);
            region = cmd->region;
        }
        ok = TRUE;
    searched:
        if (!ok) {
            return;
        }
    }
    if (cmd != NULL) {
        s32 found;
        u8* code = cmd->findEntry(state, &found);
        if (found) {
            interpret(code);
        }
    }
}

// Gives the horizontal part of `dir` the length `length`, through `v`.
static inline void levelTo(Vec3f* dir, Vec2f* v, f32 length) {
    v->x = dir->x;
    v->y = dir->y;
    vec2_normalize(&v->x, &v->x);
    v->x *= length;
    v->y *= length;
    dir->x = v->x;
    dir->y = v->y;
}

// Reads a byte of a script.
static inline u8 nextByte(u8** pc) {
    return *(*pc)++;
}

static inline void readByte(u8** pc, u8* out) {
    *out = *(*pc)++;
}

// StrictPathMotion::setPath, inlined.
static inline void setPath(StrictPathMotion* motion, Path* path) {
    motion->path = path;
}

static inline s32 isHard() {
    return gGameSettings->difficulty == 2;
}

// Runs a command list of the script: `code[1]` bytes of commands after a two-byte header, each
// an opcode and its arguments (readArg: a variable, a constant, a group, a path or a sphere). The
// tests (IF..ELSE) set `cond`; once a test has run (`tested`), the commands after it run only
// while `cond` holds, until ENDIF ends the conditional run (ELSEIF and ELSE are false after a true
// branch). Nothing runs while the object is out of the world.
void ScriptedObject::interpret(u8* code) {
    s32 cond = TRUE;
    s32 tested = FALSE;
    u8 index;
    u8 x;
    u8 v;

    if (isRemoved()) {
        return;
    }
    code++;
    u8 size = *code++;
    u8* end = code + size;
    while (code < end) {
        s32 op = *code++;
        switch (op) {
            // Tests.
            case OBB_IF:  // the argument is non-zero
                cond = readArg(&code, NULL);
                tested = TRUE;
                break;
            case OBB_IFN:  // the argument is zero
                cond = readArg(&code, NULL) == 0;
                tested = TRUE;
                break;
            case OBB_IFE: {  // equal
                x = readArg(&code, NULL);
                cond = x == (u8)readArg(&code, NULL);
                tested = TRUE;
                break;
            }
            case OBB_IFNE: {  // not equal
                x = readArg(&code, NULL);
                cond = x != (u8)readArg(&code, NULL);
                tested = TRUE;
                break;
            }
            case OBB_IFL: {  // less
                x = readArg(&code, NULL);
                cond = x < (u8)readArg(&code, NULL);
                tested = TRUE;
                break;
            }
            case OBB_IFLE: {  // less or equal
                x = readArg(&code, NULL);
                cond = x <= (u8)readArg(&code, NULL);
                tested = TRUE;
                break;
            }
            case OBB_IFG: {  // greater
                x = readArg(&code, NULL);
                cond = x > (u8)readArg(&code, NULL);
                tested = TRUE;
                break;
            }
            case OBB_IFGE: {  // greater or equal
                x = readArg(&code, NULL);
                cond = x >= (u8)readArg(&code, NULL);
                tested = TRUE;
                break;
            }
            case OBB_IFIN:  // inside a sphere (this object, or any of a group's)
                if (*code == OBB_G) {
                    u8 g = readArg(&code, NULL);
                    cond = groups[g].anyInSphere(&spheres[(u8)readArg(&code, NULL)]);
                } else {
                    cond = isInRegion(&spheres[(u8)readArg(&code, NULL)]);
                }
                tested = TRUE;
                break;
            case OBB_IFNIN:  // outside a sphere
                if (*code == OBB_G) {
                    u8 g = readArg(&code, NULL);
                    cond = groups[g].anyInSphere(&spheres[(u8)readArg(&code, NULL)]) == 0;
                } else {
                    cond = isInRegion(&spheres[(u8)readArg(&code, NULL)]) == 0;
                }
                tested = TRUE;
                break;
            case OBB_ENDIF:  // end of the conditional run
                tested = FALSE;
                break;
            case OBB_ELSEIF:  // not run after a true branch
                if (!cond) {
                    cond = readArg(&code, NULL);
                } else {
                    cond = FALSE;
                    readArg(&code, NULL);
                }
                tested = TRUE;
                break;
            case OBB_ELSE:  // not
                tested = TRUE;
                cond = !cond;
                break;

            // Variables.
            case OBB_MOV: {  // set
                x = readArg(&code, NULL);
                readArg(&code, &index);
                if (!tested || cond) {
                    vars[index] = x;
                }
                break;
            }
            case OBB_ADD: {  // add
                x = readArg(&code, NULL);
                v = readArg(&code, &index);
                if (!tested || cond) {
                    vars[index] = x + v;
                }
                break;
            }
            case OBB_SUB: {  // subtract
                x = readArg(&code, NULL);
                v = readArg(&code, &index);
                if (!tested || cond) {
                    vars[index] = v - x;
                }
                break;
            }
            case OBB_MUL: {  // multiply
                x = readArg(&code, NULL);
                v = readArg(&code, &index);
                if (!tested || cond) {
                    vars[index] = v * x;
                }
                break;
            }
            case OBB_NOT: {  // logical not
                v = readArg(&code, &index);
                if (!tested || cond) {
                    vars[index] = v == 0;
                }
                break;
            }
            case OBB_INC: {  // increment
                v = readArg(&code, &index);
                if (!tested || cond) {
                    vars[index] = v + 1;
                }
                break;
            }
            case OBB_DEC: {  // decrement
                v = readArg(&code, &index);
                if (!tested || cond) {
                    vars[index] = v - 1;
                }
                break;
            }

            // Flow.
            case OBB_B: {  // enter a state
                u8** pc = &code;
                s8 x = *(*pc)++;
                if (!tested || cond) {
                    enterBehavior(x);
                }
                break;
            }
            case OBB_E: {  // run an expression of the script
                s32 size;
                u8** pc = &code;
                s8 x = *(*pc)++;
                if (!tested || cond) {
                    u8* sub = script->getExpression(x)->getCode(&size);
                    if (size != 0) {
                        interpret(sub);
                    }
                }
                break;
            }
            case OBB_V:  // a variable operand on its own: select it
            case OBB_I:
                if (op == OBB_I) {
                    nextByte(&code);
                } else {
                    index = script->findVariableIndex(nextByte(&code));
                }
                break;

            // Actions on itself.
            case OBB_POWERUP:
                if (!tested || cond) {
                    perform(OBB_POWERUP, 0);
                }
                break;
            case OBB_CENTRALIZE: {  // sink into the ground by its radius
                Vec3f p;
                Vec3f dir;
                Vec3f up;
                Vec3f down = { 0.0f, 0.0f, 1.0f };
                copyPosition(&p);
                getOrientation(&dir, &up);
                f32 k = absf(vec3_dot(&up, &down));
                vec3_addScaled(&p, &down, -(k * getBoundRadius()));
                moveTo(&p, 0);
                break;
            }
            case OBB_ATTACK:  // hit the target (EV_Slam); a player target takes damage
                if (!tested || cond) {
                    if (target != NULL && target->isInstanced()) {
                        DispatchMessage msg(this, target, OBB_EV_Slam);
                        dispatcher()->send(msg, SEND_TO_SECOND);
                        if (target->isPlayerObject()) {
                            gGameSubContext->takeDamage(((Player*)target)->slamDamage);
                        }
                    }
                }
                break;
            case OBB_BUMP:  // EV_Bump to the target
                if (!tested || cond) {
                    if (target != NULL && target->isInstanced()) {
                        DispatchMessage msg(this, target, OBB_EV_Bump);
                        dispatcher()->send(msg, SEND_TO_SECOND);
                    }
                }
                break;

            // The target.
            case OBB_TARGET:
                if ((!tested || cond) && other != NULL) {
                    setTargetObject(other);
                }
                break;
            case OBB_TARGETPBOY:
                if (!tested || cond) {
                    setTargetObject((ScriptedObject*)gPlayer);
                }
                break;
            case OBB_TARGETSELF:
                if (!tested || cond) {
                    setTargetObject(this);
                }
                break;
            case OBB_UNTARGET:
                if (!tested || cond) {
                    setTargetObject(NULL);
                }
                break;
            case OBB_TARGETINDEX: {  // a given member/point
                s8 kind = *code;
                s8 x = readArg(&code, NULL);
                s8 y = readArg(&code, NULL);
                if (!tested || cond) {
                    switch (kind) {
                        case OBB_G:
                            setTargetObject((ScriptedObject*)groupMember(x, y));
                            break;
                        case OBB_R:
                            setTargetPoint(regionCenter(x));
                            break;
                        case OBB_P:
                            setTargetPoint(pathPoint(x, y));
                            break;
                    }
                }
                break;
            }
            case OBB_TARGETRANDOM: {  // a random one
                s8 kind = *code;
                s8 x = readArg(&code, NULL);
                if (!tested || cond) {
                    switch (kind) {
                        case OBB_G:
                            setTargetObject((ScriptedObject*)randomInGroup(x));
                            break;
                        case OBB_R:
                            setTargetPoint(randomRegionPoint(x));
                            break;
                        case OBB_P:
                            setTargetPoint(randomPathPoint(x));
                            break;
                    }
                }
                break;
            }
            case OBB_TARGETNEAREST: {  // the nearest
                s8 kind = *code;
                s8 x = readArg(&code, NULL);
                if (!tested || cond) {
                    switch (kind) {
                        case OBB_G:
                            setTargetObject((ScriptedObject*)nearestInGroup(x));
                            break;
                        case OBB_R:
                            setTargetPoint(nearestRegionPoint(x));
                            break;
                        case OBB_P:
                            setTargetPoint(nearestPathPoint(x));
                            break;
                    }
                }
                break;
            }
            case OBB_TARGETFARTHEST: {  // the farthest
                s8 kind = *code;
                s8 x = readArg(&code, NULL);
                if (!tested || cond) {
                    switch (kind) {
                        case OBB_G:
                            setTargetObject((ScriptedObject*)farthestInGroup(x));
                            break;
                        case OBB_R:
                            setTargetPoint(farthestRegionPoint(x));
                            break;
                        case OBB_P:
                            setTargetPoint(farthestPathPoint(x));
                            break;
                    }
                }
                break;
            }
            case OBB_SETPATHNODE:  // the strict-path action jumps to the path point nearest the target
                if ((!tested || cond) && items != NULL) {
                    Vec3f a;
                    getTargetPos(&a);
                    u8 node = nearestPathPointIndex(pathIndex, &a);
                    u32 i;
                    for (i = 0; i < actionCount; i++) {
                        MotionState* state = actions[i];
                        if (state->kind == OBB_MS_StrictPath) {
                            break;
                        }
                    }
                    if (i < actionCount) {
                        ((StrictPathMotion*)actions[i])->jumpToNode(node);
                    }
                }
                break;

            // Rumble and timers.
            case OBB_RUMBLESTART: {
                s8 x = readArg(&code, NULL);
                s8 t = readArg(&code, NULL);
                if (!tested || cond) {
                    gInputRouter->startRumble(0, x * 33, t);
                }
                break;
            }
            case OBB_RUMBLESTOP:
                if (!tested || cond) {
                    gInputRouter->stopRumble(0);
                }
                break;
            case OBB_STARTTIMER: {
                s8 t = readArg(&code, NULL);
                if (t >= 0 && t < (s32)timerCount && (!tested || cond)) {
                    gRoundClock->queue(&timers[t]);
                }
                break;
            }
            case OBB_ENDTIMER: {
                s8 t = readArg(&code, NULL);
                if (t >= 0 && t < (s32)timerCount && (!tested || cond)) {
                    gRoundClock->cancel(&timers[t]);
                }
                break;
            }
            case OBB_CUSTOM: {
                u8 x = readArg(&code, NULL);
                if (!tested || cond) {
                    custom(x);
                }
                break;
            }

            // Effects (by the script's effect names; STARTFXP..SPITFXP the player's).
            case OBB_STARTFX: {
                s8 e = readArg(&code, NULL);
                if (!tested || cond) {
                    findEffect(script->effectNames[e])->enable();
                }
                break;
            }
            case OBB_ENDFX: {
                s8 e = readArg(&code, NULL);
                if (!tested || cond) {
                    findEffect(script->effectNames[e])->disable();
                }
                break;
            }
            case OBB_SPITFX: {
                s8 e = readArg(&code, NULL);
                if (!tested || cond) {
                    ((ParticleEffect*)findEffect(script->effectNames[e]))->emit(NULL, NULL, -1);
                }
                break;
            }
            case OBB_STARTFXP: {
                s8 e = readArg(&code, NULL);
                if (!tested || cond) {
                    gPlayer->findEffect(gPlayer->script->effectNames[e])->enable();
                }
                break;
            }
            case OBB_ENDFXP: {
                s8 e = readArg(&code, NULL);
                if (!tested || cond) {
                    gPlayer->findEffect(gPlayer->script->effectNames[e])->disable();
                }
                break;
            }
            case OBB_SPITFXP: {
                s8 e = readArg(&code, NULL);
                if (!tested || cond) {
                    ((ParticleEffect*)gPlayer->findEffect(gPlayer->script->effectNames[e]))->emit(this, NULL, -1);
                }
                break;
            }

            case OBB_RESET: {  // back to the record's place, unless the player is there
                Vec3f a;
                Vec3f b;
                Vec3f c;
                a = offset;
                b = GameObject::dir;
                c = GameObject::up;
                if (!tested || cond) {
                    GameObjectManager* manager = gGameObjectManager;
                    if (!manager->touchesPlayer(&a, getBoundRadius())) {
                        moveTo(&a, 1);
                        turnTo(&b, &c);
                        for (u32 i = 0; i < actionCount; i++) {
                            actions[i]->reset();
                        }
                    } else {
                        activate();
                    }
                }
                break;
            }
            case OBB_JUMP: {
                u8 x = readArg(&code, NULL);
                if (!tested || cond) {
                    perform(OBB_JUMP, x);
                }
                break;
            }
            case OBB_TURBO: {
                u8 x = readArg(&code, NULL);
                if (!tested || cond) {
                    perform(OBB_TURBO, x);
                }
                break;
            }
            case OBB_SHOOT: {  // launch an object (offset, part, name)
                Vec3f a;
                Vec3f b;
                f32 x = readArg(&code, NULL);
                f32 y = readArg(&code, NULL);
                f32 z = readArg(&code, NULL);
                f32 px = readArg(&code, NULL);
                f32 py = readArg(&code, NULL);
                f32 pz = readArg(&code, NULL);
                char* name = readString((char**)&code);
                if (!tested || cond) {
                    b.x = x;
                    b.y = -z;
                    b.z = y;
                    a.x = px;
                    a.y = -pz;
                    a.z = py;
                    shoot(&b, &a, name);
                }
                break;
            }
            case OBB_EVENT: {  // handle a message key
                u8 key = readArg(&code, NULL);
                if (!tested || cond) {
                    handleEvent(key);
                }
                break;
            }
            case OBB_GETSPEED:  // variable = its speed
                if (!tested || cond) {
                    Vec3f v;
                    f32 f;
                    getMotion(&v, &f);
                    code++;
                    readByte(&code, &index);
                    vars[index] = (s8)(s32)f;
                }
                break;
            case OBB_GETDIFFICULTY:  // variable = the difficulty
                if (!tested || cond) {
                    code++;
                    readByte(&code, &index);
                    s8 difficulty = gGameSettings->difficulty;
                    vars[index] = difficulty;
                }
                break;
            case OBB_GETSUBSCRIBERS: {  // variable = the route's subscribers (+3 on hard)
                if (!tested || cond) {
                    code++;
                    readByte(&code, &index);
                    Route* route = gRoute;
                    route->updateStats();
                    vars[index] = (s8)route->subscribers;
                    if (isHard()) {
                        vars[index] += 3;
                    }
                }
                break;
            }
            case OBB_DELETE:
                if (!tested || cond) {
                    stopLoops();
                    remove();
                }
                break;
            case OBB_DISAPPEAR:
                if (!tested || cond) {
                    stopLoops();
                    disappear();
                }
                break;
            case OBB_APPEAR:
                if (!tested || cond) {
                    appear();
                }
                break;
            case OBB_VARIATION: {
                s8 part = readArg(&code, NULL);
                if (!tested || cond) {
                    obj->showPart(part);
                }
                break;
            }
            case OBB_GETQUADRANT: {  // variable = the target's quadrant around the other object (1 without one)
                Vec3f dir;
                Vec3f up;
                Vec3f p;
                Vec3f to;
                copyPosition(&p);
                getOrientation(&dir, &up);
                getTargetPos(&to);
                code++;
                readByte(&code, &index);
                if (!tested || cond) {
                    if (other != NULL) {
                        vars[index] = (s8)Script_GetQuadrant(dir, up, p, to);
                    } else {
                        vars[index] = 1;
                    }
                }
                break;
            }
            case OBB_GETLEFT: {  // variable = the target is to the side
                Vec3f dir;
                Vec3f up;
                Vec3f side;
                Vec3f p;
                Vec3f to;
                Vec3f d;
                f32 radius;
                copyPosition(&p);
                getOrientation(&dir, &up);
                vec3_cross(&side, &dir, &up);
                if (target != NULL) {
                    gCollisionManager->table.getMotion(target, &d, &radius);
                } else {
                    to = targetPos;
                    vec3_diff(&d, &p, &to);
                }
                code++;
                readByte(&code, &index);
                if (!tested || cond) {
                    if (vec3_dot(&side, &d) > 0.0f) {
                        vars[index] = 1;
                    } else {
                        vars[index] = 0;
                    }
                    break;
                }
                // Not run: falls into the command below, which reads its own arguments.
            }
            case OBB_TIG: {  // variable = a group holds the other object
                u8 i;
                u8 g = readArg(&code, NULL);
                readArg(&code, &i);
                if (groups != NULL) {
                    ObjectGroup* group = &groups[g];
                    if (!tested || cond) {
                        vars[i] = group->contains(other);
                    }
                }
                break;
            }
            case OBB_BOUNCE: {  // bounce off the target
                f32 k = readArg(&code, NULL);
                if (!tested || cond) {
                    bounce(target, k);
                }
                break;
            }
            case OBB_RAND: {  // variable = random below the argument
                u8 i;
                u8 n = readArg(&code, NULL);
                readArg(&code, &i);
                if (!tested || cond) {
                    vars[i] = nextRandom() % n;
                }
                break;
            }
            case OBB_BPREV:  // back to the previous state
                if (!tested || cond) {
                    enterBehavior((s8)prevState);
                }
                break;

            // Turning.
            case OBB_AIM: {  // head to intercept the target at the argument's speed
                f32 speed = readArg(&code, NULL);
                if ((!tested || cond) && target != NULL) {
                    Vec3f a;
                    Vec3f b;
                    Vec3f c;
                    Vec3f d;
                    Vec3f side;
                    Vec2f n;
                    Vec3f vel;
                    f32 radius;
                    CollisionGrid* grid = collisionGrid();
                    grid->getPosition(this, &a);
                    grid->getPosition(target, &b);
                    grid->getOrientation(this, &c, &d);
                    vec3_cross(&side, &c, &d);
                    vec3_cross(&d, &side, &c);
                    vec3_normalize(&d, &d);
                    grid->getMotion(target, &vel, &radius);
                    Script_InterceptDir(b, vel, a, speed, &c);
                    if (c.z > 0.5f) {
                        c.z = 0.5f;
                        levelTo(&c, &n, 0.75f);
                    } else if (c.z < -0.5f) {
                        c.z = -0.5f;
                        levelTo(&c, &n, 0.75f);
                    }
                    vec3_cross(&side, &c, &d);
                    vec3_cross(&d, &side, &c);
                    vec3_normalize(&d, &d);
                    turnTo(&c, &d);
                }
                break;
            }
            case OBB_FACE:  // face away from the target point
                if (!tested || cond) {
                    Vec3f a;
                    Vec3f b;
                    Vec3f c;
                    Vec3f d;
                    Vec3f side;
                    copyPosition(&a);
                    getOrientation(&c, &d);
                    getTargetPos(&b);
                    vec3_cross(&side, &c, &d);
                    vec3_cross(&d, &side, &c);
                    vec3_diff(&c, &a, &b);
                    vec3_cross(&side, &c, &d);
                    vec3_cross(&c, &d, &side);
                    vec3_normalize(&c, &c);
                    vec3_normalize(&d, &d);
                    turnTo(&c, &d);
                }
                break;
            case OBB_AWAY:  // face towards the target point
                if (!tested || cond) {
                    Vec3f a;
                    Vec3f b;
                    Vec3f c;
                    Vec3f d;
                    Vec3f side;
                    copyPosition(&a);
                    getOrientation(&c, &d);
                    getTargetPos(&b);
                    vec3_cross(&side, &c, &d);
                    vec3_cross(&d, &side, &c);
                    vec3_diff(&c, &b, &a);
                    vec3_cross(&side, &c, &d);
                    vec3_cross(&c, &d, &side);
                    vec3_normalize(&c, &c);
                    vec3_normalize(&d, &d);
                    turnTo(&c, &d);
                }
                break;
            case OBB_VFACE:  // face away from the target's velocity (its place without one)
                if ((!tested || cond) && target != NULL) {
                    Vec3f a;
                    Vec3f b;
                    Vec3f c;
                    Vec3f d;
                    Vec3f side;
                    f32 radius;
                    CollisionGrid* grid = collisionGrid();
                    grid->getPosition(this, &a);
                    grid->getPosition(target, &b);
                    grid->getOrientation(this, &c, &d);
                    vec3_cross(&side, &c, &d);
                    vec3_cross(&d, &side, &c);
                    vec3_normalize(&d, &d);
                    grid->getMotion(target, &c, &radius);
                    if (!vec3_isZero(&c)) {
                        vec3_negate(&c);
                        vec3_normalize(&c, &c);
                        f32 k = absf(vec3_dot(&c, &d));
                        if (k > 0.9f) {
                            vec3_diff(&c, &a, &b);
                            vec3_normalize(&c, &c);
                        }
                    } else {
                        vec3_diff(&c, &a, &b);
                    }
                    if (vec3_isZero(&c)) {
                        c.x = 1.0f;
                    }
                    vec3_cross(&side, &c, &d);
                    vec3_cross(&c, &d, &side);
                    vec3_normalize(&c, &c);
                    vec3_normalize(&d, &d);
                    turnTo(&c, &d);
                }
                break;
            case OBB_VAWAY:  // face along the target's velocity (its place without one)
                if ((!tested || cond) && target != NULL) {
                    Vec3f a;
                    Vec3f b;
                    Vec3f c;
                    Vec3f d;
                    Vec3f side;
                    Vec3f vel;
                    f32 radius;
                    CollisionGrid* grid = collisionGrid();
                    grid->getPosition(this, &a);
                    grid->getPosition(target, &b);
                    grid->getOrientation(this, &c, &d);
                    vec3_cross(&side, &c, &d);
                    vec3_cross(&d, &side, &c);
                    vec3_normalize(&d, &d);
                    grid->getMotion(target, &vel, &radius);
                    if (!vec3_isZero(&vel)) {
                        vec3_normalize(&vel, &c);
                        f32 k = absf(vec3_dot(&c, &d));
                        if (k > 0.9f) {
                            vec3_diff(&c, &b, &a);
                            vec3_normalize(&c, &c);
                        }
                    } else {
                        vec3_diff(&c, &b, &a);
                    }
                    vec3_cross(&side, &c, &d);
                    vec3_cross(&c, &d, &side);
                    vec3_normalize(&c, &c);
                    vec3_normalize(&d, &d);
                    turnTo(&c, &d);
                }
                break;
            case OBB_REVERSE:  // reverse the current action
                if (!tested || cond) {
                    actions[action]->reverse();
                }
                break;

            // The house in the slot.
            case OBB_STUNT:
                if ((!tested || cond) && slot != NULL) {
                    slot->stunt();
                }
                break;
            case OBB_BIGSTUNT:
                if ((!tested || cond) && slot != NULL) {
                    slot->bigStunt();
                }
                break;
            case OBB_DAMAGE:
                if ((!tested || cond) && slot != NULL) {
                    slot->damage();
                }
                break;
            case OBB_PERFECT:
                if (!tested || cond) {
                    f32 dist = 0.0f;
                    if (target != NULL) {
                        dist = ((Newspaper*)target)->getThrowDistance();
                    }
                    if (slot != NULL) {
                        slot->perfect(dist);
                    }
                }
                break;
            case OBB_DELIVERY:
                if ((!tested || cond) && slot != NULL) {
                    slot->deliver();
                }
                break;

            // The player.
            case 0x82:
                readArg(&code, NULL);
                break;
            case OBB_GETPBOK: {  // variable = the player can throw
                u8 i;
                readArg(&code, &i);
                if (!tested || cond) {
                    vars[i] = gPlayer->isInControl();
                }
                break;
            }
            case OBB_GETPBDIST: {  // variable = the distance to the player (120 beyond 127)
                u8 i;
                readArg(&code, &i);
                if (!tested || cond) {
                    Vec3f a;
                    Vec3f b;
                    copyPosition(&a);
                    gPlayer->copyPosition(&b);
                    vec3_sub(&a, &b);
                    f32 dist = vec3_length(&a);
                    if (dist > 127.0f) {
                        dist = 120.0f;
                    }
                    vars[i] = (u8)(u32)dist;
                }
                break;
            }
            case OBB_GETPBSIDE: {  // variable = the player's sideways distance
                u8 i;
                readArg(&code, &i);
                if (!tested || cond) {
                    Vec3f a;
                    Vec3f b;
                    Vec3f dir;
                    Vec3f up;
                    Vec3f side;
                    copyPosition(&a);
                    gPlayer->copyPosition(&b);
                    getOrientation(&dir, &up);
                    vec3_cross(&side, &dir, &up);
                    vec3_sub(&a, &b);
                    f32 dist = vec3_dot(&a, &side);
                    if (dist < 0.0f) {
                        dist = -dist;
                    }
                    if (dist > 127.0f) {
                        dist = 120.0f;
                    }
                    vars[i] = (u8)(u32)dist;
                }
                break;
            }
            // Timers.
            case OBB_Time: {
                u8 t = readArg(&code, NULL);
                u8 v = readArg(&code, NULL);
                if (t < timerCount && (!tested || cond)) {
                    timers[t].time = v * 33;
                }
                break;
            }
            case OBB_LoopTime: {  // the second argument is the timer's index too
                readArg(&code, NULL);
                u8 v = readArg(&code, NULL);
                if (!tested || cond) {
                    timers[v].period = v * 33;
                }
                break;
            }
            case OBB_LoopCount: {  // the second argument is the timer's index too
                readArg(&code, NULL);
                u8 v = readArg(&code, NULL);
                if (!tested || cond) {
                    timers[v].repeat = v;
                }
                break;
            }

            case OBB_PASSTHRU:
                if (!tested || cond) {
                    setPassThrough();
                }
                break;
            case OBB_PASSTHRUOFF:
                if (!tested || cond) {
                    clearPassThrough();
                }
                break;
            case OBB_R: {  // the sphere a variant needs (unk10C)
                u8** pc = &code;
                s8 s = *(*pc)++;
                if ((!tested || cond) && (u8)s < numSpheres) {
                    variantRegion = s;
                }
                break;
            }
            case OBB_P: {  // the path of the strict-path action (unk10D)
                u8** pc = &code;
                s8 p = *(*pc)++;
                if (!tested || cond) {
                    u32 i;
                    for (i = 0; i < actionCount; i++) {
                        MotionState* state = actions[i];
                        if (state->kind == OBB_MS_StrictPath) {
                            break;
                        }
                    }
                    StrictPathMotion* motion = (StrictPathMotion*)actions[i];
                    if (motion->kind == OBB_MS_StrictPath) {
                        setPath(motion, &items[(u8)p]);
                    }
                    if ((u8)p < numItems) {
                        pathIndex = p;
                    }
                }
                break;
            }
            case OBB_ROTATE: {  // turn by the argument in degrees about the up vector
                u8 deg = readArg(&code, NULL);
                if (!tested || cond) {
                    Vec3f a;
                    Vec3f b;
                    getOrientation(&a, &b);
                    vec3_rotate_axis_angle(&a, &a, &b, deg * 6.2831855f * 0.0027777778f);
                    turnTo(&a, &b);
                }
                break;
            }
            case OBB_GETFRONT: {  // variable = the target is ahead
                Vec3f dir;
                Vec3f up;
                Vec3f p;
                Vec3f to;
                Vec3f d;
                f32 radius;
                copyPosition(&p);
                getOrientation(&dir, &up);
                if (target != NULL) {
                    gCollisionManager->table.getMotion(target, &d, &radius);
                } else {
                    to = targetPos;
                    vec3_diff(&d, &p, &to);
                }
                code++;
                readByte(&code, &index);
                if (!tested || cond) {
                    if (vec3_dot(&dir, &d) < 0.0f) {
                        vars[index] = 0;
                    } else {
                        vars[index] = 1;
                    }
                    break;
                }
                // Not run: falls into the command below, which reads its own arguments.
            }
            case OBB_BONUS:
                if (!tested || cond) {
                    gLevelTable->addKindBonus();
                }
                break;

            // Messages EV_Send0 + n.
            case OBB_SEND: {  // to a group
                s8 g = readArg(&code, NULL);
                s8 n = readArg(&code, NULL);
                if (!tested || cond) {
                    DispatchMessage msg((DispatchEntity*)NULL, this, n + OBB_EV_Send0);
                    groups[g].sendMessage(msg, NULL);
                }
                break;
            }
            case OBB_SENDCHILD: {  // to a group's children of this object
                s8 g = readArg(&code, NULL);
                s8 n = readArg(&code, NULL);
                if (!tested || cond) {
                    DispatchMessage msg((DispatchEntity*)NULL, this, n + OBB_EV_Send0);
                    groups[g].sendMessage(msg, this);
                }
                break;
            }
            case OBB_SENDPARENT: {  // to the parent
                s8 n = readArg(&code, NULL);
                if ((!tested || cond) && parent != NULL && parent->isInstanced()) {
                    DispatchMessage msg((DispatchEntity*)NULL, this, n + OBB_EV_Send0);
                    parent->onMessage(msg);
                }
                break;
            }
            case OBB_SENDTARGET: {  // to the target
                s8 n = readArg(&code, NULL);
                if (!tested || cond) {
                    ScriptedObject* t = target;
                    if (t != NULL && t->isInstanced()) {
                        DispatchMessage msg((DispatchEntity*)NULL, this, n + OBB_EV_Send0);
                        t->onMessage(msg);
                    }
                }
                break;
            }
            case OBB_SENDNEXT: {  // to the next instance of its description (or the first)
                s8 n = readArg(&code, NULL);
                if (!tested || cond) {
                    GameObject* to = next;
                    if (to == NULL) {
                        to = desc->head;
                    }
                    DispatchMessage msg((DispatchEntity*)NULL, this, n + OBB_EV_Send0);
                    to->onMessage(msg);
                }
                break;
            }

            case OBB_STOP:  // stop
                if (!tested || cond) {
                    dir.clear();
                    speed = 0.0f;
                }
                break;
            case S_QUIET:
                if (!tested || cond) {
                    stopSound();
                }
                break;
            case S_QUIET_LOOPS:
                if (!tested || cond) {
                    stopLoops();
                }
                break;
            case OBB_PUBERTY:
                if (!tested || cond) {
                    parent = NULL;
                }
                break;
            case OBB_TRANS: {
                s32 delay = readArg(&code, NULL);
                if (!tested || cond) {
                    setAnimDelay(delay);
                }
                break;
            }
            case OBB_NEAR: {  // the near distance (VAR_NEAR)
                s32 dist = readArg(&code, NULL);
                if ((!tested || cond) && hasVar(OBB_VAR_NEAR)) {
                    nearDistSq = dist * dist;
                }
                break;
            }
            case OBB_HEADLINE: {
                s32 h = readArg(&code, NULL);
                if (!tested || cond) {
                    gHeadlineDb->queueSpecial(h);
                }
                break;
            }
            case OBB_ADDTIME: {  // add seconds to the clock, shown as a trick score
                s8 secs = readArg(&code, NULL);
                if ((!tested || cond) && !gLevelTable->isGoalMet() && secs != 0) {
                    sAddTimeText[0] = '\0';
                    sprintf(sAddTimeText, "%d", secs);
                    gUiManager->setTrickTime(sAddTimeText);
                    gUiManager->setTrickName(NULL);
                    gUiManager->setTrickPoints(NULL);
                    gRoundClock->addSecondsWhileRunning(secs);
                }
                break;
            }
            case OBB_ADDHEALTH: {
                s8 n = readArg(&code, NULL);
                if (!tested || cond) {
                    gGameSubContext->addHealth(n);
                }
                break;
            }
            case OBB_ADDLIVES: {
                s8 n = readArg(&code, NULL);
                if (!tested || cond) {
                    gGameSubContext->addLives(n);
                }
                break;
            }
            case OBB_GRAP:  // variable = the player's height above it
                readArg(&code, &index);
                if (!tested || cond) {
                    Vec3f a;
                    Vec3f b;
                    copyPosition(&a);
                    gPlayer->copyPosition(&b);
                    vars[index] = (s8)(s32)(b.z - a.z);
                }
                break;
            case OBB_FREEZE: {  // freeze for seconds at a rate
                s32 ms = readArg(&code, NULL);
                ms *= 1000;
                f32 rate = readArg(&code, NULL);
                if (rate != 0.0f) {
                    rate = 1.0f / rate;
                }
                if (!tested || cond) {
                    freeze(ms, rate);
                }
                break;
            }
            case OBB_UNFREEZE:
                if (!tested || cond) {
                    unfreeze();
                }
                break;
            case OBB_FREEZETARGET: {  // freeze the target; a player target that is not fast takes damage
                s32 ms = readArg(&code, NULL);
                ms *= 1000;
                f32 rate = readArg(&code, NULL);
                if (rate != 0.0f) {
                    rate = 1.0f / rate;
                }
                if (!tested || cond) {
                    ScriptedObject* t = target;
                    if (t != NULL) {
                        if (parent != t) {
                            t->freeze(ms, rate);
                        }
                        if (t->isPlayerObject()) {
                            if (!gPlayer->isMonster()) {
                                gGameSubContext->takeDamage(gPlayer->slamDamage);
                            }
                        }
                    }
                }
                break;
            }
            case OBB_UNFREEZETARGET:
                if ((!tested || cond) && target != NULL) {
                    target->unfreeze();
                }
                break;
            case OBB_TUTORIAL: {  // a player action bit
                s32 n = readArg(&code, NULL);
                if (!tested || cond) {
                    switch ((u32)n) {
                        case 0:
                            gPlayer->actions |= PLAYERACT_HIT_MAILBOX;
                            break;
                        case 1:
                            gPlayer->actions |= PLAYERACT_HIT_PORCH;
                            break;
                        case 2:
                            gPlayer->actions |= PLAYERACT_HIT_WINDOW;
                            break;
                        case 3:
                            gPlayer->actions |= PLAYERACT_HIT_TRASH_CAN;
                            break;
                    }
                }
                break;
            }
            case S_SKID:  // its sound, unless the player is idle
                if (!tested || cond) {
                    s32 idle = FALSE;
                    if (gPlayer->backGrounded == 0) {
                        idle = gPlayer->frontGrounded == 0;
                    }
                    if (!idle) {
                        playSound(op);
                    }
                }
                break;
            default:  // S_Hit1..0x106: play the sound of that id
                if ((!tested || cond) && (u32)(op - S_Hit1) < 0x66) {
                    playSound(op);
                }
                break;
        }
    }
}

void ScriptedObject::wake() {
    activate();
}

// Starts (flag 4) and sends EV_Active.
void ScriptedObject::activate() {
    flags |= GAMEOBJ_AWAKE;
    handleEvent(OBB_EV_Active);
}

void ScriptedObject::sleep() {
    deactivate();
}

// Stops (flag 4 off) and sends EV_NotActive.
void ScriptedObject::deactivate() {
    flags &= ~GAMEOBJ_AWAKE;
    stopLoops();
    handleEvent(OBB_EV_NotActive);
}

// A message from the dispatcher: runs the handler of its key with its sender and object.
void ScriptedObject::onMessage(DispatchMessage msg) {
    if (gRoundClock->isPaused() == 0) {
        sender = msg.a;
        other = (ScriptedObject*)msg.b;
        handleEvent(msg.c);
        sender = NULL;
        other = NULL;
    }
}

// Sends message `key` to the children (flag 0x20) and itself.
void ScriptedObject::signal(s32 key) {
    for (u32 i = 0; i < numChildren; i++) {
        ScriptedObject* child = (ScriptedObject*)children[i];
        if (child->isInstanced()) {
            child->handleEvent(key);
        }
    }
    handleEvent(key);
}

// Whether the state handles message `key`.
s32 ScriptedObject::handlesEvent(s32 key, u8 st) {
    if (script != NULL) {
        CompiledScript* end = script->findTriggerScript(key);
        if (end != NULL) {
            s32 found;
            end->findEntry(state, &found);
            if (found) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

// Enters state `state`: stops the sounds, sends EV_ExitBehavior and EV_InitBehavior around it,
// starts the state's animation (looping unless the state handles EV_AnimOver, the animation's
// end) with the movement speed it is meant for, and starts the state's action.
void ScriptedObject::enterBehavior(s8 state) {
    if ((u8)state < script->behaviorCount) {
        stopLoops();
        handleEvent(OBB_EV_ExitBehavior);
        prevState = this->state;
        this->state = state;
        s32 key = script->getBehaviorToken(this->state);
        if (obj->isAnimated() != 0 && key != OBB_AS_NONE) {
            anim = ((AnimWorldObject*)obj)->data->indexOf(key);
            if (anim != 0xFF) {
                if (handlesEvent(OBB_EV_AnimOver, this->state)) {
                    obj->obj->playAnim(anim, FALSE);
                } else {
                    obj->obj->playAnim(anim, TRUE);
                }
                CmbModelPartData* part = animPart(obj->obj->anims, anim);
                Vec3f vel = part->vel;
                animDist = vec3_length(&vel);
                GolAnimatedEntity* entity = obj->obj->animEntity;
                animDist = animDist * (entity->scale * modelScale(entity->models[0])) * 30.0f;
                animSpeed = part->speed;
            }
        }
        u8 a = script->getBehaviorId(this->state);
        MotionState_Arg arg;
        arg.p = target;
        actions[a]->setParam(arg);
        actions[a]->begin();
        action = a;
        gCollisionManager->table.updateObject(this, 0);
        handleEvent(OBB_EV_InitBehavior);
    }
}

void ScriptedObject::getMotion(Vec3f* out, f32* speed) {
    *out = dir;
    *speed = this->speed;
}

void ScriptedObject::setMotion(Vec3f* dir, f32 speed) {
    this->dir = *dir;
    this->speed = speed;
}

// VAR_MASS, else the description's mass.
s32 ScriptedObject::getMass() {
    if (script != NULL && script->findVariable(OBB_VAR_MASS) != 0) {
        return vars[script->findVariableIndex(OBB_VAR_MASS)];
    }
    return desc->mass;
}

// Runs a command list.
void ScriptedObject::runCommands(CompiledScript* cmd) {
    s32 found;
    u8* code = cmd->getCode(&found);
    if (found) {
        interpret(code);
    }
}

// Plays the animation `frames` frames slower (0: stops it at its first frame).
void ScriptedObject::setAnimDelay(u32 frames) {
    f32 rate = frames * 33.333332f;
    if (rate == 0.0f) {
        obj->obj->animEntity->setAnim(anim);
        obj->obj->animEntity->update(0);
        return;
    }
    obj->obj->animEntity->blendRate = 1.0f / rate;
}

// Reads a number argument of a script command: V a variable (its index into `index`),
// I and T F G P R a signed byte.
s32 ScriptedObject::readArg(u8** pc, u8* index) {
    s32 value;
    u8* p = *pc;
    switch (*p++) {
        case OBB_I:
        case OBB_T:
        case OBB_F:
        case OBB_G:
        case OBB_P:
        case OBB_R:
            value = *(s8*)p++;
            break;
        case OBB_V: {
            u8 i = *p++;
            if (i >= varCount) {
                i = varCount - 1;
            }
            value = vars[i];
            if (index != NULL) {
                *index = i;
            }
            break;
        }
    }
    *pc = p;
    return value;
}

// Reads a string argument of a script command.
char* ScriptedObject::readString(char** pc) {
    char* s = *pc + 1;
    char* str = s;
    s += strlen(s) + 1;
    *pc = s;
    return str;
}

// Object `i` of group `group`.
GameObject* ScriptedObject::groupMember(u32 group, u32 i) {
    ObjectGroupIter it;
    it.start(&groups[group]);
    return it.getAt(i);
}

// A random object of group `group`.
GameObject* ScriptedObject::randomInGroup(u32 group) {
    if (group < getGroupDefCount()) {
        ObjectGroupIter it;
        it.start(&groups[group]);
        return it.getAt(nextRandom() % memberCount(&it));
    }
    return NULL;
}

// The object of group `group` nearest to `point`.
GameObject* ScriptedObject::nearestInGroupTo(u32 group, Vec3f point) {
    if (group >= getGroupDefCount()) {
        return NULL;
    }
    ObjectGroupIter it;
    it.start(&groups[group]);
    if (memberCount(&it) == 0) {
        return NULL;
    }
    GameObject* best = it.nextInWorld();
    if (best != NULL) {
        Vec3f p;
        copyPosition(&p);
        Vec3f q;
        best->copyPosition(&q);
        f32 bestDist = vec3_distSq(&point, &q);
        GameObject* o;
        while ((o = it.nextInWorld()) != NULL) {
            if (!o->isRemoved()) {
                o->copyPosition(&q);
                f32 d = vec3_distSq(&p, &q);
                if (d < bestDist) {
                    best = o;
                    bestDist = d;
                }
            }
        }
    }
    return best;
}

// The object of group `group` nearest to this one.
GameObject* ScriptedObject::nearestInGroup(u32 group) {
    if (group >= getGroupDefCount()) {
        return NULL;
    }
    ObjectGroupIter it;
    it.start(&groups[group]);
    if (memberCount(&it) == 0) {
        return NULL;
    }
    GameObject* best = it.nextInWorld();
    if (best != NULL) {
        Vec3f p;
        copyPosition(&p);
        Vec3f q;
        best->copyPosition(&q);
        f32 bestDist = vec3_distSq(&p, &q);
        GameObject* o;
        while ((o = it.nextInWorld()) != NULL) {
            if (!o->isRemoved()) {
                o->copyPosition(&q);
                f32 d = vec3_distSq(&p, &q);
                if (d < bestDist) {
                    best = o;
                    bestDist = d;
                }
            }
        }
    }
    return best;
}

// The object of group `group` farthest from this one.
GameObject* ScriptedObject::farthestInGroup(u32 group) {
    if (group >= getGroupDefCount()) {
        return NULL;
    }
    ObjectGroupIter it;
    it.start(&groups[group]);
    if (memberCount(&it) == 0) {
        return NULL;
    }
    GameObject* best = it.nextInWorld();
    Vec3f p;
        copyPosition(&p);
    Vec3f q;
        best->copyPosition(&q);
    f32 bestDist = vec3_distSq(&p, &q);
    GameObject* o;
    while ((o = it.nextInWorld()) != NULL) {
        if (!o->isRemoved()) {
            o->copyPosition(&q);
            f32 d = vec3_distSq(&p, &q);
            if (bestDist < d) {
                best = o;
                bestDist = d;
            }
        }
    }
    return best;
}

// Point `j` of set `i`.
Vec3f* ScriptedObject::pathPoint(u32 i, u32 j) {
    if (i < getPathCount()) {
        items[i].getNode(j, &sScriptPoint);
    } else {
        sScriptPoint = pos;
    }
    return &sScriptPoint;
}

// A random point of set `i`.
Vec3f* ScriptedObject::randomPathPoint(u32 i) {
    if (i < getPathCount() && (u8)items[i].count != 0) {
        u8 n = items[i].count;
        gRandIndex = (gRandIndex + 1) & (RAND_TABLE_SIZE - 1);
        items[i].getNode((s32)gRandTable[gRandIndex] % n, &sScriptPoint);
    } else {
        sScriptPoint = pos;
    }
    return &sScriptPoint;
}

// The point of set `i` nearest to the object.
Vec3f* ScriptedObject::nearestPathPoint(u32 i) {
    Vec3f p;
    Vec3f* point;
    copyPosition(&p);
    if (i >= getPathCount()) {
        sScriptPoint = p;
        point = &sScriptPoint;
    } else {
        items[i].getNode(nearestPathPointIndex(i, &p), &sScriptPoint);
        point = &sScriptPoint;
    }
    return point;
}

// The index of the point of set `i` nearest to `pos`.
u8 ScriptedObject::nearestPathPointIndex(u32 i, Vec3f* pos) {
    u8 nearest = 0;
    if (i < getPathCount()) {
        f32 best = 10000000.0f;
        u8 n = nodeCount(&items[i]);
        Vec3f p = *pos;
        if (n != 0) {
            for (u8 j = 0; j < n; j++) {
                Vec3f q;
                items[i].getNode(j, &q);
                f32 d = vec3_distSq(&q, &p);
                if (d < best) {
                    best = d;
                    nearest = j;
                }
            }
        }
    }
    return nearest;
}

// The point of set `i` farthest from the object (its position if there is no such set).
Vec3f* ScriptedObject::farthestPathPoint(u32 i) {
    if (i < getPathCount()) {
        f32 best = 0.0f;
        u8 n = nodeCount(&getPaths()[i]);
        Vec3f p;
        copyPosition(&p);
        for (u8 j = 0; j < n; j++) {
            Vec3f q;
            pathAt(this, i)->getNode(j, &q);
            f32 d = vec3_distSq(&q, &p);
            if (best < d) {
                sScriptPoint = q;
                best = d;
            }
        }
    } else {
        copyPosition(&sScriptPoint);
    }
    return &sScriptPoint;
}

// The centre of sphere `i`.
Vec3f* ScriptedObject::regionCenter(u32 i) {
    if (i < getRegionCount()) {
        spheres[i].getWorldPos(&sScriptPoint);
    } else {
        sScriptPoint = pos;
    }
    return &sScriptPoint;
}

// The point of sphere `i`'s surface nearest to the object.
Vec3f* ScriptedObject::nearestRegionPoint(u32 i) {
    if (i < getRegionCount()) {
        spheres[i].getWorldPos(&sScriptPoint);
        Vec3f p = pos;
        f32 r = spheres[i].radius;
        Vec3f d;
        Vec3f* q = &p;
        d.x = sScriptPoint.x - p.x;
        d.y = sScriptPoint.y - q->y;
        d.z = sScriptPoint.z - q->z;
        vec3_normalize(&d, &d);
        d.x *= r;
        d.y *= r;
        d.z *= r;
        sScriptPoint.x -= d.x;
        sScriptPoint.y -= d.y;
        sScriptPoint.z -= d.z;
    } else {
        sScriptPoint = pos;
    }
    return &sScriptPoint;
}

// The point of sphere `i`'s surface farthest from the object.
Vec3f* ScriptedObject::farthestRegionPoint(u32 i) {
    if (i < getRegionCount()) {
        spheres[i].getWorldPos(&sScriptPoint);
        Vec3f p = pos;
        f32 r = spheres[i].radius;
        Vec3f d;
        Vec3f* q = &p;
        d.x = sScriptPoint.x - p.x;
        d.y = sScriptPoint.y - q->y;
        d.z = sScriptPoint.z - q->z;
        vec3_normalize(&d, &d);
        d.x *= r;
        d.y *= r;
        d.z *= r;
        sScriptPoint.x += d.x;
        sScriptPoint.y += d.y;
        sScriptPoint.z += d.z;
    } else {
        sScriptPoint = pos;
    }
    return &sScriptPoint;
}

// A random point around sphere `i`'s centre (within its radius on x and y).
Vec3f* ScriptedObject::randomRegionPoint(u32 i) {
    if (i < getRegionCount()) {
        spheres[i].getWorldPos(&sScriptPoint);
        s32 r = (s32)spheres[i].radius;
        gRandIndex = (gRandIndex + 1) & (RAND_TABLE_SIZE - 1);
        sScriptPoint.x += (s32)gRandTable[gRandIndex] % r - (r >> 1);
        gRandIndex = (gRandIndex + 1) & (RAND_TABLE_SIZE - 1);
        sScriptPoint.y += (s32)gRandTable[gRandIndex] % r - (r >> 1);
    } else {
        sScriptPoint = pos;
    }
    return &sScriptPoint;
}

// Whether the script keeps a variable for message `key`.
s32 ScriptedObject::hasVar(s32 key) {
    s32 has = 0;
    if (script != NULL) {
        has = script->findVariable(key);
    }
    return has;
}

void ScriptedObject::setVar(s32 key, s32 value) {
    vars[script->findVariableIndex(key)] = value;
}

// The variable the script keeps for message `key`.
s8 ScriptedObject::getVar(s32 key) {
    return vars[script->findVariableIndex(key)];
}

// Pushes the object by `amount` along its velocity (JUMP: up; TURBO: its direction; STRAFE:
// sideways).
void ScriptedObject::perform(s32 kind, u8 amount) {
    switch (kind) {
        case OBB_JUMP: {
            Vec3f v;
            f32 s;
            getMotion(&v, &s);
            v.z += amount;
            setMotion(&v, s);
            break;
        }
        case OBB_TURBO: {
            Vec3f v;
            Vec3f dir;
            Vec3f up;
            f32 s;
            getMotion(&v, &s);
            getOrientation(&dir, &up);
            vec3_scale(&dir, amount);
            vec3_add(&v, &dir);
            setMotion(&v, vec3_length(&v));
            break;
        }
        case OBB_STRAFE: {
            Vec3f v;
            Vec3f dir;
            Vec3f up;
            Vec3f side;
            f32 s;
            getMotion(&v, &s);
            getOrientation(&dir, &up);
            vec3_cross(&side, &dir, &up);
            vec3_scale(&side, amount);
            vec3_add(&v, &side);
            setMotion(&v, vec3_length(&v));
            break;
        }
    }
}

// Launches an object of the description `name` from part `part` of this one's model, at
// `offset` (along, sideways, up) in this one's frame, with this one's orientation and
// velocity; it remembers this one as its parent and gets EV_Created.
void ScriptedObject::shoot(Vec3f* offset, Vec3f* part, const char* name) {
    char key[8];
    Vec3f p;
    Vec3f v;
    Vec3f a;
    Vec3f c;
    Vec3f b;
    Vec3f dir;
    Vec3f up;
    Vec3f side;
    Vec3f at;
    f32 s;
    ScriptedObject* o;
    Name8_Copy(key, name);
    ObjectDesc* d = gObjectDescDb->find(key);
    if (d->cur != NULL) {
        o = (ScriptedObject*)d->nextObject();
        o->restore();
        o->enterBehavior(0);
    } else {
        o = gGameObjectManager->makeObject(gObjectRecordList->add(d), 1);
        o->makeGroups();
        o->startObject();
    }
    other = o;
    getOrientation(&dir, &up);
    copyPosition(&p);
    getMotion(&v, &s);
    vec3_cross(&side, &dir, &up);
    obj->obj->entity->localToWorldDir(part, &at);
    vec3_add(&p, &at);
    a = dir;
    c = up;
    b = side;
    vec3_scale(&a, offset->x);
    vec3_scale(&b, offset->y);
    vec3_scale(&c, offset->z);
    vec3_add(&v, &a);
    vec3_add(&v, &c);
    vec3_add(&v, &b);
    o->setParent(this);
    o->turnTo(&dir, &up);
    o->moveTo(&p, 1);
    o->GameObject::offset = p;
    o->GameObject::dir = dir;
    o->GameObject::up = up;
    if (!isFrozen()) {
        o->unfreeze();
    }
    o->setMotion(&v, s);
    o->handleEvent(OBB_EV_Created);
}

// The next animation of the model (nextAnim) and the previous one (prevAnim).
void ScriptedObject::nextAnim() {
    GolAnimatedEntity* e = animEntity(getWorldObject());
    if (e != NULL && animTable(e, 0) != NULL) {
        u32 n = animCount(e);
        if (n >= 2) {
            s32 index = currentAnim(e);
            if (index == n - 1) {
                index = 0;
            } else {
                index++;
            }
            poseAnim(e, index, 0);
            stopPlaying(e);
            collisionGrid()->updateObject(this, 1);
        }
    }
}

void ScriptedObject::prevAnim() {
    GolAnimatedEntity* e = animEntity(getWorldObject());
    if (e != NULL && animTable(e, 0) != NULL) {
        u32 n = animCount(e);
        if (n >= 2) {
            s32 index = currentAnim(e);
            if (index == 0) {
                index = n - 1;
            } else {
                index--;
            }
            poseAnim(e, index, 0);
            stopPlaying(e);
            collisionGrid()->updateObject(this, 1);
        }
    }
}

// Bounces off `other`: the velocity's part towards it is reflected and scaled by
// 1 + percent / 100.
void ScriptedObject::bounce(GameObject* other, f32 percent) {
    Vec3f v;
    Vec3f p;
    Vec3f a;
    Vec3f d;
    Vec3f b;
    Vec3f n;
    f32 s;
    if (other == NULL) {
        return;
    }
    other->getObjectCenter(&a);
    getObjectCenter(&b);
    vec3_diff(&d, &a, &b);
    getMotion(&v, &s);
    if (vec3_dot(&d, &v) <= 0.0f) {
        return;
    }
    vec3_normalize(&d, &n);
    percent *= 0.01f;
    vec3_scaled(&p, &n, vec3_dot(&v, &n));
    percent += 1.0f;
    vec3_scale(&p, percent);
    percent -= 1.0f;
    vec3_sub(&v, &p);
    vec3_scale(&v, percent);
    s = vec3_length(&v);
    setMotion(&v, s);
}

// The effect made from the script's effect `i`.
Effect* ScriptedObject::findScriptEffect(s8 i) {
    Effect* fx = effects;
    if (script == NULL) {
        return NULL;
    }
    char* name = script->effectNames[i];
    if (name == NULL) {
        return NULL;
    }
    while (1) {
        if (fx == NULL) {
            break;
        }
        if (Name8_ICompare(name, fx->record->name) == 0) {
            return fx;
        }
        fx = fx->next;
    }
    return NULL;
}

void ScriptedObject::freeGroups() {
    ObjectGroup_FreeAll(groups, groupCount);
    groups = NULL;
    groupCount = 0;
}

void ScriptedObject::setGroups(ObjectGroup* g) {
    groups = g;
}

void ScriptedObject::setGroupCount(u32 n) {
    groupCount = n;
}

// Makes the groups of the description's group list.
void ScriptedObject::makeGroups() {
    ObjectGroup* g;
    u32 count;
    u32 n = getGroupDefCount();
    GroupDef* defs = getGroupDefs();
    if (script != NULL) {
        g = ObjectGroup_BuildAll(defs, n, &count);
    } else {
        g = NULL;
        count = 0;
    }
    freeGroups();
    setGroups(g);
    setGroupCount(count);
}

// Kind 9: ends the round when the clock allows it; kind 10: the player's "CHECKPOINT".
void ScriptedObject::custom(u8 kind) {
    switch (kind) {
        case 9:
            if (gRoundClock->running != 0) {
                gTutorial->exitReached = 1;
            }
            break;
        case 10:
            gPlayer->showText("CHECKPOINT");
            break;
    }
}

// Whether the house got its paper or a bonus.
static inline s32 wasServed(House* house) {
    s32 served = FALSE;
    if (house->delivered != 0 || house->bonus != 0) {
        served = TRUE;
    }
    return served;
}

// Gives a house (description flag 0x1000) the materials of its slot's state, then its
// children (flag 0x20) theirs.
void ScriptedObject::applyHouseMaterials() {
    if (isHouse(desc)) {
        if (slot != NULL) {
            if (isSubscriber(slot)) {
                if (wasServed(slot)) {
                    obj->setMaterialTable(gTrackObjManager->houseTables[2]);
                } else {
                    obj->setMaterialTable(gTrackObjManager->houseTables[1]);
                }
            } else {
                obj->setMaterialTable(gTrackObjManager->houseTables[0]);
            }
        } else {
            obj->setMaterialTable(gTrackObjManager->houseTables[1]);
        }
    }
    for (u32 i = 0; i < numChildren; i++) {
        ScriptedObject* child = (ScriptedObject*)children[i];
        if (child->isInstanced()) {
            child->applyHouseMaterials();
        }
    }
}

void ScriptedObject::setHouse(House* slot) {
    this->slot = slot;
    for (u32 i = 0; i < numChildren; i++) {
        ScriptedObject* child = (ScriptedObject*)children[i];
        if (child->isInstanced()) {
            gRoute->attachChild(slot, child);
        }
    }
}

House* ScriptedObject::getHouse() {
    return slot;
}

void ScriptedObject::remove() {
    GameObject::remove();
    if (slot != NULL) {
        gRoute->leaveHouse(this);
    }
}

// Slows the object down to `rate` for `frames` frames (flag 0x10); the timers run on.
void ScriptedObject::freeze(s32 frames, f32 rate) {
    u32 i = 0;
    slowRate = rate;
    slowFrames += frames;
    for (; i < timerCount; i++) {
        RoundClock* clock = gRoundClock;
        clock->reschedule(&timers[i], frames);
    }
    flags |= GAMEOBJ_FROZEN;
}

// Ends the slow motion: the timers get back the frames they lost.
void ScriptedObject::unfreeze() {
    u32 i = 0;
    if (isFrozen()) {
        for (; i < timerCount; i++) {
            RoundClock* clock = gRoundClock;
            clock->reschedule(&timers[i], -slowFrames);
        }
    }
    slowFrames = 0;
    slowRate = 1.0f / 6.0f;
    flags &= ~GAMEOBJ_FROZEN;
}

s32 ScriptedObject::isInRegion(Region* sphere) {
    Vec3f p = pos;
    return sphere->contains(&p);
}

void ScriptedObject::getTargetPos(Vec3f* out) {
    if (target != NULL) {
        target->getPosition(out);
        return;
    }
    *out = targetPos;
}

void ScriptedObject::getTargetCenter(Vec3f* out) {
    if (target != NULL) {
        target->getCenter(out);
        return;
    }
    *out = targetPos;
}

void ScriptedObject::setTargetPoint(Vec3f* pos) {
    targetPos = *pos;
    target = NULL;
}

// Follows `target` (its position into targetPos), or nothing.
void ScriptedObject::setTargetObject(ScriptedObject* target) {
    this->target = target;
    if (target != NULL) {
        target->getPosition(&targetPos);
        return;
    }
    Vec3f* p = &targetPos;
    p->z = 0.0f;
    p->y = 0.0f;
    targetPos.x = 0.0f;
}

ScriptedObject* ScriptedObject::getTargetObject() {
    return target;
}

// Hit (once): shows the description's points with FXfont when the object is a child
// (flag 0x20), half more for kind EV_Slam, and scores them (addScore of the base).
void ScriptedObject::addScore(s32 kind) {
    if (isFrozen()) {
        unfreeze();
    }
    if (!isScored()) {
        flags |= GAMEOBJ_SCORED;
        s32 points = desc->points;
        if (points > 0) {
            char font[8];
            char text[24];
            if (kind == OBB_EV_Slam) {
                points += points >> 1;
            }
            Name8_Copy(font, "FXfont");
            sprintf(text, "%d", points);
            if (isInstanced()) {
                ParticleEffect* fx = (ParticleEffect*)gPlayer->findEffect(font);
                if (fx != NULL) {
                    fx->emitText(text, this);
                }
            }
        }
        GameObject::addScore(kind);
    }
}

// Scales the positions of the model's parts.
void ScriptedObject::scaleParts(f32 scale) {
    Vec3f p;
    TrackObj* o = obj->obj;
    u32 n = o->anims->numParts;
    for (u32 i = 0; i < n; i++) {
        CmbModelPartData* part = &o->anims->parts[i];
        part->getPos(&p.x);
        vec3_scale(&p, scale);
        part->setPos(&p.x);
    }
}

// Plays animation `anim` from second `seconds`, stopped.
void ScriptedObject::setPose(u8 anim, u8 seconds) {
    if (obj->isAnimated() != 0) {
        GolAnimatedEntity* e = obj->obj->animEntity;
        poseAnim(e, anim, seconds * 30);
        e->speed = 0.0f;
    }
}

// Draws the object and its effects when it is shown (flag 1).
s32 ScriptedObject::render() {
    if (!(flags & GAMEOBJ_ACTIVE)) {
        return 0;
    }
    s32 drawn = obj->draw();
    if (effects != NULL) {
        effects->draw();
    }
    return drawn;
}

void ScriptedObject::setVarAt(u32 i, s32 value) {
    if (i < varCount && vars != NULL) {
        vars[i] = value;
    }
}
