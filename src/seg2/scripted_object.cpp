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
#include "src/seg2/object_record.h"
#include "src/seg2/object_record_list.h"
#include "src/seg2/game_object_manager.h"
#include "src/seg2/player.h"
#include "src/seg2/motion_state_factory.h"
#include "src/seg2/collision_manager.h"
#include "src/seg2/effect_master.h"

static inline f32 absf(f32 x) {
    return x < 0.0f ? -x : x;
}

// Classifies `to - from` against `dir` and the side vector `dir x up` (0 to 3).
#ifdef NON_MATCHING
s32 Script_GetQuadrant(Vec3f dir, Vec3f up, Vec3f from, Vec3f to) {  // differs: float registers of the three tests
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
    if (absf(along) < across) {
        return 0;
    }
    if (absf(across) < along) {
        return 1;
    }
    if (absf(along) < -across) {
        return 2;
    }
    return 3;
}
#else
INCLUDE_ASM("src/seg2/scripted_object", Script_GetQuadrant);
#endif

// The direction from `center` towards `pos` moved along `vel` until it leaves the sphere of
// `radius` growing with time (bisected over 0..4 in up to 8 steps), normalized into `out`.
#ifdef NON_MATCHING
void Script_InterceptDir(Vec3f pos, Vec3f vel, Vec3f center, f32 radius, Vec3f* out) {  // differs: the ROM reads the offset through a pointer copy and schedules the bisection differently
    Vec3f rel;
    Vec3f p;
    Vec3f step;
    Vec3f* v;
    rel.x = pos.x - center.x;
    v = &rel;
    v->y = pos.y - center.y;
    v->z = pos.z - center.z;
    if (sqrtf(vel.x * vel.x + vel.y * vel.y + vel.z * vel.z) != 0.0f && radius != 0.0f) {
        f32 lo = 0.0f;
        f32 hi = 4.0f;
        step.x = vel.x * hi;
        step.y = vel.y * hi;
        step.z = vel.z * hi;
        p.x = rel.x + step.x;
        p.y = v->y + step.y;
        p.z = v->z + step.z;
        if (p.x * p.x + p.y * p.y + p.z * p.z < (radius * hi) * (radius * hi)) {
            s32 i = 0;
            while (hi - lo > 0.1f && i++ < 8) {
                f32 mid = (hi + lo) * 0.5f;
                step.x = vel.x * mid;
                step.y = vel.y * mid;
                step.z = vel.z * mid;
                p.x = rel.x + step.x;
                p.y = v->y + step.y;
                p.z = v->z + step.z;
                if (p.x * p.x + p.y * p.y + p.z * p.z < (radius * mid) * (radius * mid)) {
                    hi = mid;
                } else {
                    lo = mid;
                }
            }
        }
        v = &p;
    }
    vec3_normalize(v, out);
}
#else
INCLUDE_ASM("src/seg2/scripted_object", Script_InterceptDir);
#endif

// Runs the global and per-state work at the start of a round: the base's, the script's
// variable 0x31 from the slot, the script's effects, then messages 0x51 and 0x4A.
void ScriptedObject::startObject() {
    GameObject::startObject();
    if (hasVar(0x31) != 0) {
        if (slot != NULL) {
            setVar(0x31, slot->subscriber);
        }
    }
    u32 i = 0;
    if (script != NULL) {
        for (; i < script->unk50; i++) {
            Effect* fx = gEffectMaster->create(script->unk54[i], this);
            fx->activate();
            addEffect(fx);
        }
    }
    handleEvent(0x51);
    handleEvent(0x4A);
    if (desc != NULL) {
        applyHouseMaterials();
    }
    if (slot != NULL && hasVar(0x4C) != 0) {
        House* s = slot;
        u32 n = s->objCount;
        if (n < 2) {
            s->objs[n] = this;
            s->objCount = n + 1;
        }
    }
}

// Makes the timers and variables the script asks for (variables from desc->unk80 when set)
// and starts the state's animation.
#ifdef NON_MATCHING
void ScriptedObject::setupScript() {  // differs: the timer array's construction loop and the copy loops' shape
    if (script == NULL) {
        varCount = 0;
        vars = NULL;
        timerCount = 0;
        timers = NULL;
        return;
    }
    timerCount = script->count28;
    if (timerCount == 0) {
        timers = NULL;
    } else {
        timers = new TimedEvent[timerCount];
        TimedEvent* src = script->unk28;
        for (u32 i = 0; i < timerCount; i++) {
            timers[i].copy(src);
            src++;
            timers[i].arg = this;
        }
    }
    varCount = script->count1C;
    if (varCount == 0) {
        vars = NULL;
    } else {
        vars = new s32[varCount];
        s32* init = script->unk1C;
        for (u32 i = 0; i < varCount; i++) {
            vars[i] = *init++;
        }
        if (values != NULL) {
            for (u32 i = 0; i < varCount; i++) {
                vars[i] = values[i];
            }
        }
    }
    s32 key = script->getBehaviorToken(state);
    if (obj->isAnimated() != 0 && key != 0x27) {
        anim = ((AnimWorldObject*)obj)->data->indexOf(key);
        if (anim != 0xFF) {
            obj->obj->animEntity->setAnim(anim);
        }
    }
}
#else
INCLUDE_ASM("src/seg2/scripted_object", setupScript__14ScriptedObject);
#endif

// Releases the timers, variables, groups, actions, script and object database.
#ifdef NON_MATCHING
void ScriptedObject::release() {  // differs: the actions loop shape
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
            gMotionStateFactory->destroy(actions[i]);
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
#else
INCLUDE_ASM("src/seg2/scripted_object", release__14ScriptedObject);
#endif

// The frame update: slowed (flag 0x10) by slowRate for slowFrames frames; runs the state's
// action, plays the animation at a speed matching the movement (flag 4), sends 0x34/0x35 when
// the animation ends, then the sphere and nearby-object messages.
#ifdef NON_MATCHING
void ScriptedObject::advance(s32 frames) {  // differs: branch layout of the slow-motion and update tests
    u32 steps = frames;
    if ((flags >> 1) & 1) {
        return;
    }
    if ((flags >> 4) & 1) {
        if (steps >= slowFrames) {
            unfreeze();
        } else {
            f32 slow = slowRate * steps;
            slowFrames -= steps;
            steps = (u32)slow;
            if (steps == 0) {
                return;
            }
        }
    }
    s32 active = FALSE;
    if (flags & 0xC) {
        active = unkD0 == 0;
    }
    if (!active) {
        return;
    }
    if (actions != NULL) {
        MotionState* a = actions[action];
        if (a != NULL) {
            a->update(steps);
        }
    }
    if ((flags >> 2) & 1) {
        if (animDist > 0.1f && speed > 0.1f) {
            obj->obj->animEntity->speed = animSpeed * (speed / animDist);
        }
        s32 ended = obj->update(steps);
        if (script == NULL) {
            return;
        }
        switch (ended) {
            case 1:
                handleEvent(0x34);
                break;
            case 2:
                handleEvent(0x35);
                break;
        }
        checkRegions();
        sendNear();
    }
    GameObject::advance(steps);
}
#else
INCLUDE_ASM("src/seg2/scripted_object", advance__14ScriptedObjectl);
#endif

INCLUDE_RODATA("src/seg2/scripted_object", D_800B8F94);

INCLUDE_RODATA("src/seg2/scripted_object", D_800B8FA0);

// Sends 0x38 when the object enters one of its watched spheres (flag 2) and 0x39 when it
// leaves it; `sphere` says which.
void ScriptedObject::checkRegions() {
    u32 n = getRegionCount();
    for (u32 i = 0; i < n; i++) {
        if (spheres[i].flags & 2) {
            Vec3f p = pos;
            if (spheres[i].contains(&p)) {
                if (!(spheres[i].flags & 4)) {
                    sphere = i;
                    handleEvent(0x38);
                    spheres[i].flags |= 4;
                }
            } else if (spheres[i].flags & 4) {
                sphere = i;
                handleEvent(0x39);
                spheres[i].flags &= ~4;
            }
        }
    }
}

// Sends 0x33 to the objects of the groups in groupMask that are near (within nearDistSq on
// the ground plane) or, without a distance, that touch this one.
#ifdef NON_MATCHING
void ScriptedObject::sendNear() {  // differs: the message temporaries' layout
    ObjectGroupIter it;
    s32 mask = groupMask;
    s32 g = 0;
    if (nearDistSq > 0.0f) {
        Vec3f p = pos;
        for (; mask != 0; mask >>= 1, g++) {
            if (mask & 1) {
                it.start(&groups[g]);
                GameObject* o;
                while ((o = it.nextInWorld()) != NULL) {
                    if (o->unkD0 == 0) {
                        Vec3f q = o->pos;
                        f32 dx = p.x - q.x;
                        f32 dy = p.y - q.y;
                        if (dx * dx + dy * dy <= nearDistSq) {
                            gMessageDispatcher->send(DispatchMessage((Player*)this, (Player*)o, 0x33), 1);
                        }
                    }
                }
            }
        }
    } else {
        for (; mask != 0; mask >>= 1, g++) {
            if (mask & 1) {
                it.start(&groups[g]);
                GameObject* o;
                while ((o = it.nextInWorld()) != NULL) {
                    Vec3f point;
                    Vec3f normal;
                    f32 depth;
                    if (testCollision(o, &depth, &normal, &point) != 0) {
                        gMessageDispatcher->send(DispatchMessage((Player*)this, (Player*)o, 0x33), 1);
                    }
                }
            }
        }
    }
}
#else
INCLUDE_ASM("src/seg2/scripted_object", sendNear__14ScriptedObject);
#endif

// Runs the script's handler for message `key`: the first command with that key whose group
// holds `other` (0xFF: any) and whose variant is the last sphere (0xFF: any), in the current
// state.
#ifdef NON_MATCHING
void ScriptedObject::handleEvent(s32 key) {  // differs: layout of the command search loops
    s32 active = FALSE;
    if (script != NULL && !((flags >> 1) & 1)) {
        active = unkD0 == 0;
    }
    if (!active) {
        return;
    }
    CompiledScript* cmd = NULL;
    u32 n = script->countA;
    u32 i;
    for (i = 0; i < n; i++) {
        cmd = script->getTriggerScript(i);
        if (cmd->unk0 == key) {
            break;
        }
    }
    if (cmd == NULL) {
        return;
    }
    s32 ok = FALSE;
    while (cmd->unk0 == key) {
        if (cmd->unk4 == 0xFF) {
            ok = TRUE;
        } else if (other != NULL) {
            ok = groups[cmd->unk4].contains(other);
        }
        if (ok) {
            break;
        }
        if (++i >= n) {
            break;
        }
        cmd = script->getTriggerScript(i);
    }
    if (!ok) {
        return;
    }
    if (cmd->unk5 != 0xFF) {
        ok = FALSE;
        while (cmd->unk0 == key) {
            i++;
            if (cmd->unk5 == (u8)sphere) {
                ok = TRUE;
                break;
            }
            if (i >= n) {
                break;
            }
            cmd = script->getTriggerScript(i);
        }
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
#else
INCLUDE_ASM("src/seg2/scripted_object", handleEvent__14ScriptedObjectl);
#endif

INCLUDE_ASM("src/seg2/scripted_object", interpret__14ScriptedObjectPUc);

// handlesEvent, inlined into enterBehavior.
static inline s32 hasHandler(ScriptedObject* obj, s32 key) {
    if (obj->script != NULL) {
        CompiledScript* end = obj->script->findTriggerScript(key);
        if (end != NULL) {
            s32 found;
            end->findEntry(obj->state, &found);
            if (found) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

// Enters state `state`: stops the sounds, sends 0x4B (leave) and 0x4A (enter) around it,
// starts the state's animation (looping unless the state handles 0x34, the animation's end)
// with the movement speed it is meant for, and starts the state's action.
#ifdef NON_MATCHING
void ScriptedObject::enterBehavior(u8 state) {  // differs: the u8 state's register and the velocity copy
    if (state < script->count8) {
        stopLoops();
        handleEvent(0x4B);
        u8 prev = this->state;
        this->state = state;
        prevState = prev;
        s32 key = script->getBehaviorToken(state);
        if (obj->isAnimated() != 0 && key != 0x27) {
            anim = ((AnimWorldObject*)obj)->data->indexOf(key);
            if (anim != 0xFF) {
                if (hasHandler(this, 0x34)) {
                    obj->obj->playAnim(anim, FALSE);
                } else {
                    obj->obj->playAnim(anim, TRUE);
                }
                CmbModelPartData* part = &obj->obj->anims->parts[anim];
                Vec3f vel = part->vel;
                animDist = sqrtf(vel.x * vel.x + vel.y * vel.y + vel.z * vel.z);
                GolAnimatedEntity* entity = obj->obj->animEntity;
                animDist = animDist * (entity->scale * entity->anim[0]->unk40) * 30.0f;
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
        handleEvent(0x4A);
    }
}
#else
INCLUDE_ASM("src/seg2/scripted_object", enterBehavior__14ScriptedObjectUc);
#endif

// The object of group `group` nearest to `point`.
#ifdef NON_MATCHING
GameObject* ScriptedObject::nearestInGroupTo(u32 group, Vec3f point) {  // differs: vector copies
    if (group >= getGroupDefCount()) {
        return NULL;
    }
    ObjectGroupIter it;
    it.start(&groups[group]);
    if (it.total == 0) {
        return NULL;
    }
    GameObject* best = it.nextInWorld();
    if (best != NULL) {
        Vec3f p = pos;
        Vec3f q = best->pos;
        f32 dx = point.x - q.x;
        f32 dy = point.y - q.y;
        f32 dz = point.z - q.z;
        f32 bestDist = dx * dx + dy * dy + dz * dz;
        GameObject* o;
        while ((o = it.nextInWorld()) != NULL) {
            if (!((o->flags >> 1) & 1)) {
                q = o->pos;
                dx = p.x - q.x;
                dy = p.y - q.y;
                dz = p.z - q.z;
                f32 d = dx * dx + dy * dy + dz * dz;
                if (d < bestDist) {
                    best = o;
                    bestDist = d;
                }
            }
        }
    }
    return best;
}
#else
INCLUDE_ASM("src/seg2/scripted_object", nearestInGroupTo__14ScriptedObjectUlG5Vec3f);
#endif

// The object of group `group` nearest to this one.
#ifdef NON_MATCHING
GameObject* ScriptedObject::nearestInGroup(u32 group) {  // differs: vector copies
    if (group >= getGroupDefCount()) {
        return NULL;
    }
    ObjectGroupIter it;
    it.start(&groups[group]);
    if (it.total == 0) {
        return NULL;
    }
    GameObject* best = it.nextInWorld();
    if (best != NULL) {
        Vec3f p = pos;
        Vec3f q = best->pos;
        f32 dx = p.x - q.x;
        f32 dy = p.y - q.y;
        f32 dz = p.z - q.z;
        f32 bestDist = dx * dx + dy * dy + dz * dz;
        GameObject* o;
        while ((o = it.nextInWorld()) != NULL) {
            if (!((o->flags >> 1) & 1)) {
                q = o->pos;
                dx = p.x - q.x;
                dy = p.y - q.y;
                dz = p.z - q.z;
                f32 d = dx * dx + dy * dy + dz * dz;
                if (d < bestDist) {
                    best = o;
                    bestDist = d;
                }
            }
        }
    }
    return best;
}
#else
INCLUDE_ASM("src/seg2/scripted_object", nearestInGroup__14ScriptedObjectUl);
#endif

// The object of group `group` farthest from this one.
#ifdef NON_MATCHING
GameObject* ScriptedObject::farthestInGroup(u32 group) {  // differs: vector copies
    if (group >= getGroupDefCount()) {
        return NULL;
    }
    ObjectGroupIter it;
    it.start(&groups[group]);
    if (it.total == 0) {
        return NULL;
    }
    GameObject* best = it.nextInWorld();
    Vec3f p = pos;
    Vec3f q = best->pos;
    f32 dx = p.x - q.x;
    f32 dy = p.y - q.y;
    f32 dz = p.z - q.z;
    f32 bestDist = dx * dx + dy * dy + dz * dz;
    GameObject* o;
    while ((o = it.nextInWorld()) != NULL) {
        if (!((o->flags >> 1) & 1)) {
            q = o->pos;
            dx = p.x - q.x;
            dy = p.y - q.y;
            dz = p.z - q.z;
            f32 d = dx * dx + dy * dy + dz * dz;
            if (bestDist < d) {
                best = o;
                bestDist = d;
            }
        }
    }
    return best;
}
#else
INCLUDE_ASM("src/seg2/scripted_object", farthestInGroup__14ScriptedObjectUl);
#endif

// The point of set `i` farthest from the object (its position if there is no such set).
#ifdef NON_MATCHING
Vec3f* ScriptedObject::farthestPathPoint(u32 i) {  // differs: loop shape and the farthest point's copy
    u32 j = 0;
    if (i < getPathCount()) {
        f32 best = 0.0f;
        Vec3f p = pos;
        u32 n = (u8)items[i].count;
        for (; (u8)j < n; j++) {
            Vec3f q;
            items[i].getNode(j, &q);
            f32 dx = q.x - p.x;
            f32 dy = q.y - p.y;
            f32 dz = q.z - p.z;
            f32 d = dx * dx + dy * dy + dz * dz;
            if (best < d) {
                sScriptPoint = q;
                best = d;
            }
        }
    } else {
        sScriptPoint = pos;
    }
    return &sScriptPoint;
}
#else
INCLUDE_ASM("src/seg2/scripted_object", farthestPathPoint__14ScriptedObjectUl);
#endif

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
        gRandIndex = (gRandIndex + 1) & 0x3FF;
        sScriptPoint.x += (s32)gRandTable[gRandIndex] % r - (r >> 1);
        gRandIndex = (gRandIndex + 1) & 0x3FF;
        sScriptPoint.y += (s32)gRandTable[gRandIndex] % r - (r >> 1);
    } else {
        sScriptPoint = pos;
    }
    return &sScriptPoint;
}

// Pushes the object by `amount` along its velocity (0x48: up; 0x49: its direction; 0x4A:
// sideways).
#ifdef NON_MATCHING
void ScriptedObject::perform(s32 kind, u8 amount) {  // differs: case layout and the vector temporaries
    switch (kind) {
        case 0x48: {
            Vec3f v;
            f32 s;
            getMotion(&v, &s);
            v.z += amount;
            setMotion(&v, s);
            break;
        }
        case 0x49: {
            Vec3f v;
            Vec3f dir;
            Vec3f up;
            f32 s;
            getMotion(&v, &s);
            getOrientation(&dir, &up);
            f32 a = amount;
            dir.x *= a;
            dir.y *= a;
            dir.z *= a;
            v.x += dir.x;
            v.y += dir.y;
            v.z += dir.z;
            setMotion(&v, sqrtf(v.x * v.x + v.y * v.y + v.z * v.z));
            break;
        }
        case 0x4A: {
            Vec3f v;
            Vec3f dir;
            Vec3f up;
            Vec3f side;
            f32 s;
            getMotion(&v, &s);
            getOrientation(&dir, &up);
            side.x = dir.y * up.z - dir.z * up.y;
            side.y = dir.z * up.x - dir.x * up.z;
            side.z = dir.x * up.y - dir.y * up.x;
            f32 a = amount;
            side.x *= a;
            side.y *= a;
            side.z *= a;
            v.x += side.x;
            v.y += side.y;
            v.z += side.z;
            setMotion(&v, sqrtf(v.x * v.x + v.y * v.y + v.z * v.z));
            break;
        }
    }
}
#else
INCLUDE_ASM("src/seg2/scripted_object", perform__14ScriptedObjectlUc);
#endif

// Launches an object of the description `name` from part `part` of this one's model, at
// `offset` (along, sideways, up) in this one's frame, with this one's orientation and
// velocity; it remembers this one as its parent (unk8C) and gets message 0x51.
#ifdef NON_MATCHING
void ScriptedObject::shoot(Vec3f* offset, Vec3f* part, const char* name) {  // differs: stack layout of the vector temporaries and the order of the sums
    char key[8];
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
    Vec3f dir;
    Vec3f up;
    other = o;
    getOrientation(&dir, &up);
    Vec3f p = this->pos;
    Vec3f v;
    f32 s;
    getMotion(&v, &s);
    Vec3f side;
    side.x = dir.y * up.z - dir.z * up.y;
    side.y = dir.z * up.x - dir.x * up.z;
    side.z = dir.x * up.y - dir.y * up.x;
    Vec3f at;
    obj->obj->entity->localToWorldDir(part, &at);
    p.x += at.x;
    p.y += at.y;
    p.z += at.z;
    Vec3f a = dir;
    Vec3f c = up;
    Vec3f b = side;
    a.x *= offset->x;
    a.y *= offset->x;
    a.z *= offset->x;
    b.x *= offset->y;
    b.y *= offset->y;
    b.z *= offset->y;
    c.x *= offset->z;
    c.y *= offset->z;
    c.z *= offset->z;
    v.x += a.x;
    v.y += a.y;
    v.z += a.z;
    v.x += c.x;
    v.y += c.y;
    v.z += c.z;
    v.x += b.x;
    v.y += b.y;
    v.z += b.z;
    o->parent = this;
    o->turnTo(&dir, &up);
    o->moveTo(&p, 1);
    o->GameObject::offset = p;
    o->GameObject::dir = dir;
    o->GameObject::up = up;
    if (!((flags >> 4) & 1)) {
        o->unfreeze();
    }
    o->setMotion(&v, s);
    o->handleEvent(0x51);
}
#else
INCLUDE_ASM("src/seg2/scripted_object", shoot__14ScriptedObjectP5Vec3fT1PCc);
#endif

// The next animation of the model (vfunc36) and the previous one (vfunc37).
#ifdef NON_MATCHING
void ScriptedObject::nextAnim() {  // differs: the animation count and index swap registers
    GolAnimatedEntity* e = obj->obj->animEntity;
    if (e != NULL && e->animSet[0] != NULL) {
        u32 n = e->animSet[0]->numParts;
        if (n >= 2) {
            u16 index = e->animIndex;
            s32 next = index + 1;
            if (index == n - 1) {
                next = 0;
            }
            e->flags |= 0x10000;
            e->setAnimAt(next, 0);
            e->poseSkeleton(0);
            e->flags &= ~0x10000;
            gCollisionManager->table.updateObject(this, 1);
        }
    }
}
#else
INCLUDE_ASM("src/seg2/scripted_object", nextAnim__14ScriptedObject);
#endif

#ifdef NON_MATCHING
void ScriptedObject::prevAnim() {  // differs: the animation index's register
    GolAnimatedEntity* e = obj->obj->animEntity;
    if (e != NULL && e->animSet[0] != NULL) {
        u32 n = e->animSet[0]->numParts;
        if (n >= 2) {
            u16 index = e->animIndex;
            s32 prev = index - 1;
            if (index == 0) {
                prev = n - 1;
            }
            e->flags |= 0x10000;
            e->setAnimAt(prev, 0);
            e->poseSkeleton(0);
            e->flags &= ~0x10000;
            gCollisionManager->table.updateObject(this, 1);
        }
    }
}
#else
INCLUDE_ASM("src/seg2/scripted_object", prevAnim__14ScriptedObject);
#endif

// Bounces off `other`: the velocity's part towards it is reflected and scaled by
// 1 + percent / 100.
#ifdef NON_MATCHING
void ScriptedObject::bounce(GameObject* other, f32 percent) {  // differs: the reflection's temporaries
    if (other != NULL) {
        Vec3f a;
        Vec3f b;
        Vec3f d;
        Vec3f v;
        Vec3f n;
        f32 s;
        other->getObjectCenter(&a);
        getObjectCenter(&b);
        d.x = a.x - b.x;
        d.y = a.y - b.y;
        d.z = a.z - b.z;
        getMotion(&v, &s);
        if (!(d.x * v.x + d.y * v.y + d.z * v.z <= 0.0f)) {
            vec3_normalize(&d, &n);
            f32 dot = v.x * n.x + v.y * n.y + v.z * n.z;
            Vec3f p;
            p.x = n.x * dot;
            p.y = n.y * dot;
            p.z = n.z * dot;
            f32 k = percent * 0.01f + 1.0f;
            p.x *= k;
            p.y *= k;
            p.z *= k;
            k -= 1.0f;
            v.x -= p.x;
            v.y -= p.y;
            v.z -= p.z;
            v.x *= k;
            v.y *= k;
            v.z *= k;
            s = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
            setMotion(&v, s);
        }
    }
}
#else
INCLUDE_ASM("src/seg2/scripted_object", bounce__14ScriptedObjectP10GameObjectf);
#endif

INCLUDE_RODATA("src/seg2/scripted_object", D_800B92EC);

// Gives a house (description flag 0x1000) the materials of its slot's state, then its
// children (flag 0x20) theirs.
#ifdef NON_MATCHING
void ScriptedObject::applyHouseMaterials() {  // differs: branch layout of the house-table choice
    u32 i = 0;
    if (desc->flags & 0x1000) {
        GolModelMaterialTable* table;
        if (slot != NULL) {
            if (slot->subscriber != 0) {
                s32 both = FALSE;
                if (slot->delivered != 0 || slot->bonus != 0) {
                    both = TRUE;
                }
                if (!both) {
                    goto none;
                }
                table = gTrackObjManager->houseTables[2];
            } else {
                table = gTrackObjManager->houseTables[0];
            }
        } else {
        none:
            table = gTrackObjManager->houseTables[1];
        }
        i = 0;
        obj->setMaterialTable(table);
    }
    for (; i < numChildren; i++) {
        ScriptedObject* child = (ScriptedObject*)children[i];
        if ((child->flags >> 5) & 1) {
            child->applyHouseMaterials();
        }
    }
}
#else
INCLUDE_ASM("src/seg2/scripted_object", applyHouseMaterials__14ScriptedObject);
#endif

void ScriptedObject::setVarAt(u32 i, s32 value) {
    if (i < varCount && vars != NULL) {
        vars[i] = value;
    }
}

// Draws the object and its effects when it is shown (flag 1).
s32 ScriptedObject::render() {
    if (!(flags & 1)) {
        return 0;
    }
    s32 drawn = obj->draw();
    if (effects != NULL) {
        effects->draw();
    }
    return drawn;
}

// Plays animation `anim` from second `seconds`, stopped.
void ScriptedObject::setPose(u8 anim, u8 seconds) {
    if (obj->isAnimated() != 0) {
        GolAnimatedEntity* e = obj->obj->animEntity;
        e->flags |= 0x10000;
        e->setAnimAt(anim, seconds * 30);
        e->poseSkeleton(0);
        e->speed = 0.0f;
    }
}

// Scales the positions of the model's parts.
#ifdef NON_MATCHING
void ScriptedObject::scaleParts(f32 scale) {  // differs: the loop's registers
    u32 i = 0;
    Vec3f p;
    Vec3f* v = &p;
    TrackObj* o = obj->obj;
    u32 n = o->anims->numParts;
    for (; i < n; i++) {
        CmbModelPartData* part = &o->anims->parts[i];
        part->getPos(&p.x);
        p.x *= scale;
        v->y *= scale;
        v->z *= scale;
        part->setPos(&p.x);
    }
}
#else
INCLUDE_ASM("src/seg2/scripted_object", scaleParts__14ScriptedObjectf);
#endif

// Hit (once): shows the description's points with FXfont when the object is a child
// (flag 0x20), half more for kind 0x2E, and scores them (vfunc55 of the base).
void ScriptedObject::addScore(s32 kind) {
    if ((flags >> 4) & 1) {
        unfreeze();
    }
    if (!((flags >> 17) & 1)) {
        flags |= 0x20000;
        s32 points = desc->points;
        if (points > 0) {
            char font[8];
            char text[0x18];
            if (kind == 0x2E) {
                points += points >> 1;
            }
            Name8_Copy(font, "FXfont");
            sprintf(text, D_800B8FA0, points);
            if ((flags >> 5) & 1) {
                ParticleEffect* fx = (ParticleEffect*)gPlayer->findEffect(font);
                if (fx != NULL) {
                    fx->emitText(text, (s32)this);
                }
            }
        }
        GameObject::addScore(kind);
    }
}

INCLUDE_RODATA("src/seg2/scripted_object", _vt.14ScriptedObject);

ScriptedObject* ScriptedObject::getTargetObject() {
    return target;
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

void ScriptedObject::setTargetPoint(Vec3f* pos) {
    targetPos = *pos;
    target = NULL;
}

void ScriptedObject::getTargetCenter(Vec3f* out) {
    if (target != NULL) {
        target->getCenter(out);
        return;
    }
    *out = targetPos;
}

void ScriptedObject::getTargetPos(Vec3f* out) {
    if (target != NULL) {
        target->getPosition(out);
        return;
    }
    *out = targetPos;
}

s32 ScriptedObject::isInRegion(Region* sphere) {
    Vec3f p = pos;
    return sphere->contains(&p);
}

// Ends the slow motion: the timers get back the frames they lost.
void ScriptedObject::unfreeze() {
    u32 i = 0;
    if ((flags >> 4) & 1) {
        for (; i < timerCount; i++) {
            RoundClock* clock = gRoundClock;
            clock->reschedule(&timers[i], -slowFrames);
        }
    }
    slowFrames = 0;
    slowRate = 1.0f / 6.0f;
    flags &= ~0x10;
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
    flags |= 0x10;
}

void ScriptedObject::remove() {
    GameObject::remove();
    if (slot != NULL) {
        gRoute->leaveHouse(this);
    }
}

House* ScriptedObject::getHouse() {
    return slot;
}

void ScriptedObject::setHouse(House* slot) {
    this->slot = slot;
    for (u32 i = 0; i < numChildren; i++) {
        ScriptedObject* child = (ScriptedObject*)children[i];
        if ((child->flags >> 5) & 1) {
            gRoute->attachChild(slot, child);
        }
    }
}

// Kind 9: ends the round when the clock allows it; kind 10: the player's "CHECKPOINT".
void ScriptedObject::custom(u8 kind) {
    switch (kind) {
        case 9:
            if (gRoundClock->running != 0) {
                gTutorial->hidden = 1;
            }
            break;
        case 10:
            gPlayer->showText(D_800B92EC);
            break;
    }
}

// Makes the groups of the description's group list.
#ifdef NON_MATCHING
void ScriptedObject::makeGroups() {  // differs: the null group's store is scheduled earlier
    u32 n = getGroupDefCount();
    ObjectGroup* g = NULL;
    u32 count;
    if (script != NULL) {
        g = ObjectGroup_BuildAll(blobs, n, &count);
    } else {
        count = 0;
    }
    ObjectGroup_FreeAll(groups, groupCount);
    groups = NULL;
    groupCount = 0;
    groups = g;
    groupCount = count;
}
#else
INCLUDE_ASM("src/seg2/scripted_object", makeGroups__14ScriptedObject);
#endif

void ScriptedObject::setGroupCount(u32 n) {
    groupCount = n;
}

void ScriptedObject::setGroups(ObjectGroup* g) {
    groups = g;
}

void ScriptedObject::freeGroups() {
    ObjectGroup_FreeAll(groups, groupCount);
    groups = NULL;
    groupCount = 0;
}

// The effect made from the script's effect `i`.
#ifdef NON_MATCHING
Effect* ScriptedObject::findScriptEffect(s8 i) {  // differs: the search loop's layout
    Effect* fx = effects;
    if (script == NULL) {
        return NULL;
    }
    char* name = script->unk54[i];
    if (name == NULL) {
        return NULL;
    }
    while (1) {
        if (fx == NULL) {
            return NULL;
        }
        if (Name8_ICompare(name, (char*)&fx->record->unk14) == 0) {
            return fx;
        }
        fx = fx->next;
    }
}
#else
INCLUDE_ASM("src/seg2/scripted_object", findScriptEffect__14ScriptedObjectSc);
#endif

// The variable the script keeps for message `key`.
s8 ScriptedObject::getVar(s32 key) {
    return vars[script->findVariableIndex(key)];
}

void ScriptedObject::setVar(s32 key, s32 value) {
    vars[script->findVariableIndex(key)] = value;
}

// Whether the script keeps a variable for message `key`.
s32 ScriptedObject::hasVar(s32 key) {
    s32 has = 0;
    if (script != NULL) {
        has = script->findVariable(key);
    }
    return has;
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

// The index of the point of set `i` nearest to `pos`.
#ifdef NON_MATCHING
u8 ScriptedObject::nearestPathPointIndex(u32 i, Vec3f* pos) {  // differs: the loop's shape (the ROM tests the masked index at the top)
    u32 nearest = 0;
    if (i < getPathCount()) {
        f32 best = 10000000.0f;
        Vec3f p = *pos;
        u32 n = (u8)items[i].count;
        for (u32 j = 0; (u8)j < n; j++) {
            Vec3f q;
            items[i].getNode(j, &q);
            f32 dx = q.x - p.x;
            f32 dy = q.y - p.y;
            f32 dz = q.z - p.z;
            f32 d = dx * dx + dy * dy + dz * dz;
            if (d < best) {
                best = d;
                nearest = j;
            }
        }
    }
    return nearest;
}
#else
INCLUDE_ASM("src/seg2/scripted_object", nearestPathPointIndex__14ScriptedObjectUlP5Vec3f);
#endif

// The point of set `i` nearest to the object.
#ifdef NON_MATCHING
Vec3f* ScriptedObject::nearestPathPoint(u32 i) {  // differs: the position copy
    Vec3f p = pos;
    if (i >= getPathCount()) {
        sScriptPoint = p;
    } else {
        items[i].getNode(nearestPathPointIndex(i, &p), &sScriptPoint);
    }
    return &sScriptPoint;
}
#else
INCLUDE_ASM("src/seg2/scripted_object", nearestPathPoint__14ScriptedObjectUl);
#endif

// A random point of set `i`.
Vec3f* ScriptedObject::randomPathPoint(u32 i) {
    if (i < getPathCount() && (u8)items[i].count != 0) {
        u8 n = items[i].count;
        gRandIndex = (gRandIndex + 1) & 0x3FF;
        items[i].getNode((s32)gRandTable[gRandIndex] % n, &sScriptPoint);
    } else {
        sScriptPoint = pos;
    }
    return &sScriptPoint;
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

// A random object of group `group`.
#ifdef NON_MATCHING
GameObject* ScriptedObject::randomInGroup(u32 group) {  // differs: the random index
    if (group < getGroupDefCount()) {
        ObjectGroupIter it;
        it.start(&groups[group]);
        gRandIndex = (gRandIndex + 1) & 0x3FF;
        return it.getAt(gRandTable[gRandIndex] % it.total);
    }
    return NULL;
}
#else
INCLUDE_ASM("src/seg2/scripted_object", randomInGroup__14ScriptedObjectUl);
#endif

// Object `i` of group `group`.
GameObject* ScriptedObject::groupMember(u32 group, u32 i) {
    ObjectGroupIter it;
    it.start(&groups[group]);
    return it.getAt(i);
}

// Reads a string argument of a script command.
char* ScriptedObject::readString(char** pc) {
    char* s = *pc + 1;
    char* str = s;
    s += strlen(s) + 1;
    *pc = s;
    return str;
}

// Reads a number argument of a script command: 0x3F a variable (its index into `index`),
// 0x40 and 0x42..0x46 a signed byte.
#ifdef NON_MATCHING
s32 ScriptedObject::readArg(u8** pc, u8* index) {  // differs: the switch's layout
    s32 value;
    u8* p = *pc;
    switch (*p++) {
        case 0x3F: {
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
        case 0x40:
        case 0x42:
        case 0x43:
        case 0x44:
        case 0x45:
        case 0x46:
            value = *(s8*)p++;
            break;
    }
    *pc = p;
    return value;
}
#else
INCLUDE_ASM("src/seg2/scripted_object", readArg__14ScriptedObjectPPUcPUc);
#endif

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

// Runs a command list.
void ScriptedObject::runCommands(CompiledScript* cmd) {
    s32 found;
    u8* code = cmd->getCode(&found);
    if (found) {
        interpret(code);
    }
}

// The variable for message 0x35, else the description's unk70.
s32 ScriptedObject::getMass() {
    if (script != NULL && script->findVariable(0x35) != 0) {
        return vars[script->findVariableIndex(0x35)];
    }
    return desc->unk70;
}

void ScriptedObject::setMotion(Vec3f* dir, f32 speed) {
    this->dir = *dir;
    this->speed = speed;
}

void ScriptedObject::getMotion(Vec3f* out, f32* speed) {
    *out = dir;
    *speed = this->speed;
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

// Sends message `key` to the children (flag 0x20) and itself.
void ScriptedObject::signal(s32 key) {
    for (u32 i = 0; i < numChildren; i++) {
        ScriptedObject* child = (ScriptedObject*)children[i];
        if ((child->flags >> 5) & 1) {
            child->handleEvent(key);
        }
    }
    handleEvent(key);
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

// Stops (flag 4 off) and sends 0x31.
void ScriptedObject::deactivate() {
    flags &= ~4;
    stopLoops();
    handleEvent(0x31);
}

void ScriptedObject::sleep() {
    deactivate();
}

// Starts (flag 4) and sends 0x30.
void ScriptedObject::activate() {
    flags |= 4;
    handleEvent(0x30);
}

void ScriptedObject::wake() {
    activate();
}

// The groups the script's 0x33 handlers name.
void ScriptedObject::findNearGroups() {
    u32 i = 0;
    if (script != NULL) {
        u32 n = script->countA;
        groupMask = 0;
        for (; i < n; i++) {
            CompiledScript* cmd = script->getTriggerScript(i);
            if (cmd->unk0 == 0x33) {
                groupMask |= 1 << cmd->unk4;
            }
        }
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
    if (desc->unk80 != 0) {
        flags |= 0x40;
    }
    actions[0]->begin();
}

void ScriptedObject::init() {
    findNearGroups();
    if (hasVar(0x2D) != 0) {
        s8 d = getVar(0x2D);
        nearDistSq = d * d;
    }
}

void ScriptedObject::deleteScript() {
    if (script != NULL) {
        delete script;
    }
}

void ScriptedObject::newScript() {
    script = new ObjectBehavior;
}

void ScriptedObject::reset() {
    state = 0;
    prevState = 0;
    action = 0;
    anim = 0;
    slowFrames = 0;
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

ScriptedObject::~ScriptedObject() {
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
    unk10C = 0;
    unk10D = 0;
    slot = NULL;
    sender = NULL;
    other = NULL;
    target = NULL;
    speed = 0.0f;
    animDist = 0.0f;
    animSpeed = 0.0f;
    odb = NULL;
    flags = 0xA5;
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

void ScriptedObject::setAnimSpeed(f32 speed) {
    animSpeed = speed;
}

f32 ScriptedObject::getAnimSpeed() {
    return animSpeed;
}

u8 ScriptedObject::getState() {
    return state;
}

s8 ScriptedObject::getPathIndex() {
    return unk10D;
}

s8 ScriptedObject::getRegionIndex() {
    return unk10C;
}

u32 ScriptedObject::getGroupCount() {
    return groupCount;
}

ObjectGroup* ScriptedObject::getGroups() {
    return groups;
}

ObjectBehavior* ScriptedObject::getScript() {
    return script;
}

s32 ScriptedObject::isAwake() {
    return (flags >> 2) & 1;
}

void ScriptedObject::setScript(ObjectBehavior* script) {
    this->script = script;
}

ScriptedObject* ScriptedObject::targetObject() {
    return target;
}

void ScriptedObject::setOdb(OdbFile* odb) {
    this->odb = odb;
}
