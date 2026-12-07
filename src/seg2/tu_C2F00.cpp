#include "common.h"
#include "types/unk_80111504.h"
#include "types/unk_80128FD8.h"
#include "types/unk_800B9300.h"
#include "types/unk_800CFBA0.h"
#include "types/unk_800BC418.h"
#include "types/unk_800BC6D0.h"
#include "types/unk_800BC8F8.h"
#include "types/unk_800C6CA0.h"
#include "types/unk_800C87D8.h"
#include "types/unk_800CBF94.h"
#include "types/unk_800EADD0.h"
#include "types/unk_800EC440.h"
#include "types/unk_800F0B74.h"
#include "types/unk_800F1F80.h"
#include "types/unk_800B8730.h"
#include "types/unk_800F537C.h"
#include "types/unk_800F7678.h"
#include "types/unk_800BB200.h"
#include "types/unk_8010D22C.h"
#include "types/unk_80113180.h"
#include "types/unk_80113994.h"
#include "types/unk_801198C8.h"
#include "types/unk_8011AFC4.h"
#include "types/unk_80001820.h"
#include "types/unk_80000FA0.h"
#include "types/unk_800B46D8.h"
#include "types/cmb_model_part_data.h"
#include "types/gol_model_entity.h"
#include "types/game.h"
#include "ultra_gu.h"
#include "PR/os_libc.h"
#include "src/main/tu_DD50.h"
#include "src/seg2/tu_C2F00.h"
#include "src/seg2/tu_90C10.h"
#include "src/seg2/tu_93D30.h"
#include "src/seg2/tu_97030.h"
#include "src/seg2/tu_B2220.h"
#include "src/seg2/tu_B31D0.h"
#include "src/seg2/tu_B4920.h"
#include "src/seg2/tu_B8300.h"
#include "src/seg2/tu_BA020.h"
#include "src/seg2/tu_BA380.h"
#include "src/seg2/tu_CA860.h"
#include "src/seg2/tu_D5370.h"
#include "src/seg2/tu_D9810.h"
#include "src/seg2/tu_E1810.h"

static inline f32 absf(f32 x) {
    return x < 0.0f ? -x : x;
}

// Classifies `to - from` against `dir` and the side vector `dir x up` (0 to 3).
#ifdef NON_MATCHING
s32 func_800FAB20(Vec3f dir, Vec3f up, Vec3f from, Vec3f to) {  // differs: float registers of the three tests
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
INCLUDE_ASM("src/seg2/tu_C2F00", func_800FAB20);
#endif

// The direction from `center` towards `pos` moved along `vel` until it leaves the sphere of
// `radius` growing with time (bisected over 0..4 in up to 8 steps), normalized into `out`.
#ifdef NON_MATCHING
void func_800FAC64(Vec3f pos, Vec3f vel, Vec3f center, f32 radius, Vec3f* out) {  // differs: the ROM reads the offset through a pointer copy and schedules the bisection differently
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
INCLUDE_ASM("src/seg2/tu_C2F00", func_800FAC64);
#endif

// Runs the global and per-state work at the start of a round: the base's, the script's
// variable 0x31 from the slot, the script's effects, then messages 0x51 and 0x4A.
void Unk_800B9300::vfunc28() {
    Unk_800B8BC8::vfunc28();
    if (func_80101078(0x31) != 0) {
        if (slot != NULL) {
            func_80101030(0x31, slot->subscriber);
        }
    }
    u32 i = 0;
    if (script != NULL) {
        for (; i < script->unk50; i++) {
            Unk_800BC6D0* fx = D_80129570->func_80119430(((char(*)[8])script->unk54)[i], (Unk_800BC6D0_Owner*)this);
            fx->vfunc9();
            func_800F9810(fx);
        }
    }
    func_800FB8D0(0x51);
    func_800FB8D0(0x4A);
    if (desc != NULL) {
        func_801006EC();
    }
    if (slot != NULL && func_80101078(0x4C) != 0) {
        Unk_800F7678_Entry* s = slot;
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
void Unk_800B9300::func_800FAFEC() {  // differs: the timer array's construction loop and the copy loops' shape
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
        timers = new Unk_800CFC7C[timerCount];
        u8* src = (u8*)script->unk28;
        for (u32 i = 0; i < timerCount; i++) {
            timers[i].func_800CFC24((Unk_800CFC7C*)src);
            src += 0x1C;
            timers[i].arg = (s32)this;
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
    s32 key = script->func_800EC328(state);
    if (obj->vfunc10() != 0 && key != 0x27) {
        anim = ((Unk_800EB46C*)((Unk_800BC418*)obj)->data)->func_800EB424(key);
        if (anim != 0xFF) {
            obj->obj->animEntity->func_8001FEB8(anim);
        }
    }
}
#else
INCLUDE_ASM("src/seg2/tu_C2F00", func_800FAFEC);
#endif

// Releases the timers, variables, groups, actions, script and object database.
#ifdef NON_MATCHING
void Unk_800B9300::vfunc24() {  // differs: needs the atlas name of func_800CFC58 (_._12Unk_800CFC7C) for delete[]; the actions loop shape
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
    func_80100F40();
    if (actions != NULL) {
        for (u32 i = 0; i < actionCount; i++) {
            D_80129020->func_8010D23C(actions[i]);
        }
        if (actions != NULL) {
            delete[] actions;
        }
        actions = NULL;
        actionCount = 0;
    }
    if (script != NULL) {
        ((Unk_800B8730*)D_801286E0)->func_800F3DFC(script);
        script = NULL;
    }
    if (odb != NULL) {
        func_800F3C08((Unk_800B8730*)D_801286E0, odb);
        odb = NULL;
    }
    Unk_800B8BC8::vfunc24();
}
#else
INCLUDE_ASM("src/seg2/tu_C2F00", func_800FB21C);
#endif

// The frame update: slowed (flag 0x10) by slowRate for slowFrames frames; runs the state's
// action, plays the animation at a speed matching the movement (flag 4), sends 0x34/0x35 when
// the animation ends, then the sphere and nearby-object messages.
#ifdef NON_MATCHING
void Unk_800B9300::vfunc26(s32 frames) {  // differs: branch layout of the slow-motion and update tests
    u32 steps = frames;
    if ((flags >> 1) & 1) {
        return;
    }
    if ((flags >> 4) & 1) {
        if (steps >= slowFrames) {
            vfunc42();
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
        Unk_800BB200* a = actions[action];
        if (a != NULL) {
            a->vfunc4(steps);
        }
    }
    if ((flags >> 2) & 1) {
        if (animDist > 0.1f && speed > 0.1f) {
            obj->obj->animEntity->speed = animSpeed * (speed / animDist);
        }
        s32 ended = obj->vfunc3(steps);
        if (script == NULL) {
            return;
        }
        switch (ended) {
            case 1:
                func_800FB8D0(0x34);
                break;
            case 2:
                func_800FB8D0(0x35);
                break;
        }
        func_800FB564();
        func_800FB67C();
    }
    Unk_800B8BC8::vfunc26(steps);
}
#else
INCLUDE_ASM("src/seg2/tu_C2F00", func_800FB360);
#endif

INCLUDE_RODATA("src/seg2/tu_C2F00", D_800B8F94);

INCLUDE_RODATA("src/seg2/tu_C2F00", D_800B8FA0);

// Sends 0x38 when the object enters one of its watched spheres (flag 2) and 0x39 when it
// leaves it; `sphere` says which.
void Unk_800B9300::func_800FB564() {
    u32 n = func_800F9ECC();
    for (u32 i = 0; i < n; i++) {
        if (spheres[i].flags & 2) {
            Vec3f p = pos;
            if (spheres[i].func_801135A4(&p)) {
                if (!(spheres[i].flags & 4)) {
                    sphere = i;
                    func_800FB8D0(0x38);
                    spheres[i].flags |= 4;
                }
            } else if (spheres[i].flags & 4) {
                sphere = i;
                func_800FB8D0(0x39);
                spheres[i].flags &= ~4;
            }
        }
    }
}

// Sends 0x33 to the objects of the groups in groupMask that are near (within nearDistSq on
// the ground plane) or, without a distance, that touch this one.
#ifdef NON_MATCHING
void Unk_800B9300::func_800FB67C() {  // differs: needs the atlas name of func_800F0B50 (_._12Unk_800F0B74); the message temporaries' layout
    Unk_800F0B74 it;
    s32 mask = groupMask;
    s32 g = 0;
    if (nearDistSq > 0.0f) {
        Vec3f p = pos;
        for (; mask != 0; mask >>= 1, g++) {
            if (mask & 1) {
                it.func_800F0A64(&groups[g]);
                Unk_800B8BC8* o;
                while ((o = it.func_800F0994()) != NULL) {
                    if (o->unkD0 == 0) {
                        Vec3f q = o->pos;
                        f32 dx = p.x - q.x;
                        f32 dy = p.y - q.y;
                        if (dx * dx + dy * dy <= nearDistSq) {
                            D_80127304->func_800CB950(Unk_800CB950((Unk_80128FD8*)this, (Unk_80128FD8*)o, 0x33), 1);
                        }
                    }
                }
            }
        }
    } else {
        for (; mask != 0; mask >>= 1, g++) {
            if (mask & 1) {
                it.func_800F0A64(&groups[g]);
                Unk_800B8BC8* o;
                while ((o = it.func_800F0994()) != NULL) {
                    u8 a[0x10];
                    u8 b[0x20];
                    u8 c[0x10];
                    if (func_800F7DC0(o, (f32*)c, (Vec3f*)b, (Vec3f*)a) != 0) {
                        D_80127304->func_800CB950(Unk_800CB950((Unk_80128FD8*)this, (Unk_80128FD8*)o, 0x33), 1);
                    }
                }
            }
        }
    }
}
#else
INCLUDE_ASM("src/seg2/tu_C2F00", func_800FB67C);
#endif

// Runs the script's handler for message `key`: the first command with that key whose group
// holds `other` (0xFF: any) and whose variant is the last sphere (0xFF: any), in the current
// state.
#ifdef NON_MATCHING
void Unk_800B9300::func_800FB8D0(s32 key) {  // differs: layout of the command search loops
    s32 active = FALSE;
    if (script != NULL && !((flags >> 1) & 1)) {
        active = unkD0 == 0;
    }
    if (!active) {
        return;
    }
    Unk_800EAEE4* cmd = NULL;
    u32 n = script->countA;
    u32 i;
    for (i = 0; i < n; i++) {
        cmd = script->func_800EC4A0(i);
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
            ok = groups[cmd->unk4].func_800F09E0(other);
        }
        if (ok) {
            break;
        }
        if (++i >= n) {
            break;
        }
        cmd = script->func_800EC4A0(i);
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
            cmd = script->func_800EC4A0(i);
        }
        if (!ok) {
            return;
        }
    }
    if (cmd != NULL) {
        s32 found;
        u8* code = cmd->func_800EADF0(state, &found);
        if (found) {
            func_800FBA94(code);
        }
    }
}
#else
INCLUDE_ASM("src/seg2/tu_C2F00", func_800FB8D0);
#endif

INCLUDE_ASM("src/seg2/tu_C2F00", func_800FBA94);

// func_8010185C, inlined into func_800FEFFC.
static inline s32 hasHandler(Unk_800B9300* obj, s32 key) {
    if (obj->script != NULL) {
        Unk_800EAEE4* end = obj->script->func_800EC3E0(key);
        if (end != NULL) {
            s32 found;
            end->func_800EADF0(obj->state, &found);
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
void Unk_800B9300::func_800FEFFC(u8 state) {  // differs: the u8 state's register and the velocity copy
    if (state < script->count8) {
        vfunc46();
        func_800FB8D0(0x4B);
        u8 prev = this->state;
        this->state = state;
        prevState = prev;
        s32 key = script->func_800EC328(state);
        if (obj->vfunc10() != 0 && key != 0x27) {
            anim = ((Unk_800EB46C*)((Unk_800BC418*)obj)->data)->func_800EB424(key);
            if (anim != 0xFF) {
                if (hasHandler(this, 0x34)) {
                    obj->obj->func_800C85CC(anim, FALSE);
                } else {
                    obj->obj->func_800C85CC(anim, TRUE);
                }
                CmbModelPartData* part = &obj->obj->anims->parts[anim];
                Vec3f vel = part->vel;
                animDist = sqrtf(vel.x * vel.x + vel.y * vel.y + vel.z * vel.z);
                Unk_80001820* entity = obj->obj->animEntity;
                animDist = animDist * (entity->scale * entity->anim[0]->unk40) * 30.0f;
                animSpeed = part->speed;
            }
        }
        u8 a = script->func_800EC398(this->state);
        Unk_800BB200_Arg arg;
        arg.p = target;
        actions[a]->vfunc2(arg);
        actions[a]->vfunc3();
        action = a;
        D_80129040->table.func_800EE6E8(this, 0);
        func_800FB8D0(0x4A);
    }
}
#else
INCLUDE_ASM("src/seg2/tu_C2F00", func_800FEFFC);
#endif

// The object of group `group` nearest to `point`.
#ifdef NON_MATCHING
Unk_800B8BC8* Unk_800B9300::func_800FF28C(u32 group, Vec3f point) {  // differs: needs the atlas name of func_800F0B50 (_._12Unk_800F0B74); vector copies
    if (group >= func_800F9EC0()) {
        return NULL;
    }
    Unk_800F0B74 it;
    it.func_800F0A64(&groups[group]);
    if (it.total == 0) {
        return NULL;
    }
    Unk_800B8BC8* best = it.func_800F0994();
    if (best != NULL) {
        Vec3f p = pos;
        Vec3f q = best->pos;
        f32 dx = point.x - q.x;
        f32 dy = point.y - q.y;
        f32 dz = point.z - q.z;
        f32 bestDist = dx * dx + dy * dy + dz * dz;
        Unk_800B8BC8* o;
        while ((o = it.func_800F0994()) != NULL) {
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
INCLUDE_ASM("src/seg2/tu_C2F00", func_800FF28C);
#endif

// The object of group `group` nearest to this one.
#ifdef NON_MATCHING
Unk_800B8BC8* Unk_800B9300::func_800FF434(u32 group) {  // differs: needs the atlas name of func_800F0B50 (_._12Unk_800F0B74); vector copies
    if (group >= func_800F9EC0()) {
        return NULL;
    }
    Unk_800F0B74 it;
    it.func_800F0A64(&groups[group]);
    if (it.total == 0) {
        return NULL;
    }
    Unk_800B8BC8* best = it.func_800F0994();
    if (best != NULL) {
        Vec3f p = pos;
        Vec3f q = best->pos;
        f32 dx = p.x - q.x;
        f32 dy = p.y - q.y;
        f32 dz = p.z - q.z;
        f32 bestDist = dx * dx + dy * dy + dz * dz;
        Unk_800B8BC8* o;
        while ((o = it.func_800F0994()) != NULL) {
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
INCLUDE_ASM("src/seg2/tu_C2F00", func_800FF434);
#endif

// The object of group `group` farthest from this one.
#ifdef NON_MATCHING
Unk_800B8BC8* Unk_800B9300::func_800FF5D4(u32 group) {  // differs: needs the atlas name of func_800F0B50 (_._12Unk_800F0B74); vector copies
    if (group >= func_800F9EC0()) {
        return NULL;
    }
    Unk_800F0B74 it;
    it.func_800F0A64(&groups[group]);
    if (it.total == 0) {
        return NULL;
    }
    Unk_800B8BC8* best = it.func_800F0994();
    Vec3f p = pos;
    Vec3f q = best->pos;
    f32 dx = p.x - q.x;
    f32 dy = p.y - q.y;
    f32 dz = p.z - q.z;
    f32 bestDist = dx * dx + dy * dy + dz * dz;
    Unk_800B8BC8* o;
    while ((o = it.func_800F0994()) != NULL) {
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
INCLUDE_ASM("src/seg2/tu_C2F00", func_800FF5D4);
#endif

// The point of set `i` farthest from the object (its position if there is no such set).
#ifdef NON_MATCHING
Vec3f* Unk_800B9300::func_800FF76C(u32 i) {  // differs: loop shape and the farthest point's copy
    u32 j = 0;
    if (i < func_800F9ED8()) {
        f32 best = 0.0f;
        Vec3f p = pos;
        u32 n = (u8)items[i].count;
        for (; (u8)j < n; j++) {
            Vec3f q;
            items[i].func_80112BE0(j, &q);
            f32 dx = q.x - p.x;
            f32 dy = q.y - p.y;
            f32 dz = q.z - p.z;
            f32 d = dx * dx + dy * dy + dz * dz;
            if (best < d) {
                D_80129610 = q;
                best = d;
            }
        }
    } else {
        D_80129610 = pos;
    }
    return &D_80129610;
}
#else
INCLUDE_ASM("src/seg2/tu_C2F00", func_800FF76C);
#endif

// The point of sphere `i`'s surface nearest to the object.
Vec3f* Unk_800B9300::func_800FF8C8(u32 i) {
    if (i < func_800F9ECC()) {
        spheres[i].func_801137C0(&D_80129610);
        Vec3f p = pos;
        f32 r = spheres[i].radius;
        Vec3f d;
        Vec3f* q = &p;
        d.x = D_80129610.x - p.x;
        d.y = D_80129610.y - q->y;
        d.z = D_80129610.z - q->z;
        vec3_normalize(&d, &d);
        d.x *= r;
        d.y *= r;
        d.z *= r;
        D_80129610.x -= d.x;
        D_80129610.y -= d.y;
        D_80129610.z -= d.z;
    } else {
        D_80129610 = pos;
    }
    return &D_80129610;
}

// The point of sphere `i`'s surface farthest from the object.
Vec3f* Unk_800B9300::func_800FFA20(u32 i) {
    if (i < func_800F9ECC()) {
        spheres[i].func_801137C0(&D_80129610);
        Vec3f p = pos;
        f32 r = spheres[i].radius;
        Vec3f d;
        Vec3f* q = &p;
        d.x = D_80129610.x - p.x;
        d.y = D_80129610.y - q->y;
        d.z = D_80129610.z - q->z;
        vec3_normalize(&d, &d);
        d.x *= r;
        d.y *= r;
        d.z *= r;
        D_80129610.x += d.x;
        D_80129610.y += d.y;
        D_80129610.z += d.z;
    } else {
        D_80129610 = pos;
    }
    return &D_80129610;
}

// A random point around sphere `i`'s centre (within its radius on x and y).
Vec3f* Unk_800B9300::func_800FFB78(u32 i) {
    if (i < func_800F9ECC()) {
        spheres[i].func_801137C0(&D_80129610);
        s32 r = (s32)spheres[i].radius;
        D_8006B5E0 = (D_8006B5E0 + 1) & 0x3FF;
        D_80129610.x += (s32)D_8006ADE0[D_8006B5E0] % r - (r >> 1);
        D_8006B5E0 = (D_8006B5E0 + 1) & 0x3FF;
        D_80129610.y += (s32)D_8006ADE0[D_8006B5E0] % r - (r >> 1);
    } else {
        D_80129610 = pos;
    }
    return &D_80129610;
}

// Pushes the object by `amount` along its velocity (0x48: up; 0x49: its direction; 0x4A:
// sideways).
#ifdef NON_MATCHING
void Unk_800B9300::vfunc58(s32 kind, u8 amount) {  // differs: case layout and the vector temporaries
    switch (kind) {
        case 0x48: {
            Vec3f v;
            f32 s;
            vfunc33(&v, &s);
            v.z += amount;
            vfunc34(&v, s);
            break;
        }
        case 0x49: {
            Vec3f v;
            Vec3f dir;
            Vec3f up;
            f32 s;
            vfunc33(&v, &s);
            vfunc30(&dir, &up);
            f32 a = amount;
            dir.x *= a;
            dir.y *= a;
            dir.z *= a;
            v.x += dir.x;
            v.y += dir.y;
            v.z += dir.z;
            vfunc34(&v, sqrtf(v.x * v.x + v.y * v.y + v.z * v.z));
            break;
        }
        case 0x4A: {
            Vec3f v;
            Vec3f dir;
            Vec3f up;
            Vec3f side;
            f32 s;
            vfunc33(&v, &s);
            vfunc30(&dir, &up);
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
            vfunc34(&v, sqrtf(v.x * v.x + v.y * v.y + v.z * v.z));
            break;
        }
    }
}
#else
INCLUDE_ASM("src/seg2/tu_C2F00", func_800FFCF4);
#endif

// Launches an object of the description `name` from part `part` of this one's model, at
// `offset` (along, sideways, up) in this one's frame, with this one's orientation and
// velocity; it remembers this one as its parent (unk8C) and gets message 0x51.
#ifdef NON_MATCHING
void Unk_800B9300::vfunc35(Vec3f* offset, Vec3f* part, const char* name) {  // differs: stack layout of the vector temporaries and the order of the sums
    char key[8];
    Unk_800B9300* o;
    func_8000D270(key, name);
    Unk_800C79C0* d = ((Unk_800F537C*)D_80128710)->func_800F5120(key);
    if (d->cur != NULL) {
        o = (Unk_800B9300*)d->func_800F4854();
        o->func_800FA4B8();
        o->func_800FEFFC(0);
    } else {
        o = (Unk_800B9300*)func_800F252C(D_801286E0, (Unk_800CEAC0*)D_801286D0->func_800F1C40(d));
        o->func_80100EB8();
        o->vfunc28();
    }
    Vec3f dir;
    Vec3f up;
    other = o;
    vfunc30(&dir, &up);
    Vec3f p = this->pos;
    Vec3f v;
    f32 s;
    vfunc33(&v, &s);
    Vec3f side;
    side.x = dir.y * up.z - dir.z * up.y;
    side.y = dir.z * up.x - dir.x * up.z;
    side.z = dir.x * up.y - dir.y * up.x;
    Vec3f at;
    obj->obj->entity->vfunc14(part, &at);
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
    o->vfunc31(&dir, &up);
    o->vfunc32(&p, 1);
    o->Unk_800B8BC8::offset = p;
    o->Unk_800B8BC8::dir = dir;
    o->Unk_800B8BC8::up = up;
    if (!((flags >> 4) & 1)) {
        o->vfunc42();
    }
    o->vfunc34(&v, s);
    o->func_800FB8D0(0x51);
}
#else
INCLUDE_ASM("src/seg2/tu_C2F00", func_800FFF64);
#endif

// The next animation of the model (vfunc36) and the previous one (vfunc37).
#ifdef NON_MATCHING
void Unk_800B9300::vfunc36() {  // differs: the animation count and index swap registers
    Unk_80001820* e = obj->obj->animEntity;
    if (e != NULL && e->animSet[0] != NULL) {
        u32 n = e->animSet[0]->numParts;
        if (n >= 2) {
            u16 index = e->animIndex;
            s32 next = index + 1;
            if (index == n - 1) {
                next = 0;
            }
            e->flags |= 0x10000;
            e->func_8001FD7C(next, 0);
            e->vfunc24(0);
            e->flags &= ~0x10000;
            D_80129040->table.func_800EE6E8(this, 1);
        }
    }
}
#else
INCLUDE_ASM("src/seg2/tu_C2F00", func_80100348);
#endif

#ifdef NON_MATCHING
void Unk_800B9300::vfunc37() {  // differs: the animation index's register
    Unk_80001820* e = obj->obj->animEntity;
    if (e != NULL && e->animSet[0] != NULL) {
        u32 n = e->animSet[0]->numParts;
        if (n >= 2) {
            u16 index = e->animIndex;
            s32 prev = index - 1;
            if (index == 0) {
                prev = n - 1;
            }
            e->flags |= 0x10000;
            e->func_8001FD7C(prev, 0);
            e->vfunc24(0);
            e->flags &= ~0x10000;
            D_80129040->table.func_800EE6E8(this, 1);
        }
    }
}
#else
INCLUDE_ASM("src/seg2/tu_C2F00", func_80100410);
#endif

// Bounces off `other`: the velocity's part towards it is reflected and scaled by
// 1 + percent / 100.
#ifdef NON_MATCHING
void Unk_800B9300::func_801004D8(Unk_800B8BC8* other, f32 percent) {  // differs: the reflection's temporaries
    if (other != NULL) {
        Vec3f a;
        Vec3f b;
        Vec3f d;
        Vec3f v;
        Vec3f n;
        f32 s;
        other->func_800FA30C(&a);
        func_800FA30C(&b);
        d.x = a.x - b.x;
        d.y = a.y - b.y;
        d.z = a.z - b.z;
        vfunc33(&v, &s);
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
            vfunc34(&v, s);
        }
    }
}
#else
INCLUDE_ASM("src/seg2/tu_C2F00", func_801004D8);
#endif

INCLUDE_RODATA("src/seg2/tu_C2F00", D_800B92EC);

// Gives a house (description flag 0x1000) the materials of its slot's state, then its
// children (flag 0x20) theirs.
#ifdef NON_MATCHING
void Unk_800B9300::func_801006EC() {  // differs: branch layout of the house-table choice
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
                table = D_801272D0->houseTables[2];
            } else {
                table = D_801272D0->houseTables[0];
            }
        } else {
        none:
            table = D_801272D0->houseTables[1];
        }
        i = 0;
        obj->func_801178F4(table);
    }
    for (; i < numChildren; i++) {
        Unk_800B9300* child = (Unk_800B9300*)children[i];
        if ((child->flags >> 5) & 1) {
            child->func_801006EC();
        }
    }
}
#else
INCLUDE_ASM("src/seg2/tu_C2F00", func_801006EC);
#endif

void Unk_800B9300::func_801007E0(u32 i, s32 value) {
    if (i < varCount && vars != NULL) {
        vars[i] = value;
    }
}

// Draws the object and its effects when it is shown (flag 1).
s32 Unk_800B9300::vfunc27() {
    if (!(flags & 1)) {
        return 0;
    }
    s32 drawn = obj->vfunc4();
    if (effects != NULL) {
        effects->vfunc4();
    }
    return drawn;
}

// Plays animation `anim` from second `seconds`, stopped.
void Unk_800B9300::func_80100878(u8 anim, u8 seconds) {
    if (obj->vfunc10() != 0) {
        Unk_80001820* e = obj->obj->animEntity;
        e->flags |= 0x10000;
        e->func_8001FD7C(anim, seconds * 30);
        e->vfunc24(0);
        e->speed = 0.0f;
    }
}

// Scales the positions of the model's parts.
#ifdef NON_MATCHING
void Unk_800B9300::vfunc56(f32 scale) {  // differs: the loop's registers
    u32 i = 0;
    Vec3f p;
    Vec3f* v = &p;
    Unk_800C87D8* o = obj->obj;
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
INCLUDE_ASM("src/seg2/tu_C2F00", func_80100920);
#endif

// Hit (once): shows the description's points with FXfont when the object is a child
// (flag 0x20), half more for kind 0x2E, and scores them (vfunc55 of the base).
void Unk_800B9300::vfunc55(s32 kind) {
    if ((flags >> 4) & 1) {
        vfunc42();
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
            func_8000D270(font, "FXfont");
            sprintf(text, D_800B8FA0, points);
            if ((flags >> 5) & 1) {
                Unk_800BC8F8* fx = (Unk_800BC8F8*)((Unk_800B8BC8*)D_80128FD8)->func_800F97B8(font);
                if (fx != NULL) {
                    fx->func_8011A580(text, (s32)this);
                }
            }
        }
        Unk_800B8BC8::vfunc55(kind);
    }
}

INCLUDE_RODATA("src/seg2/tu_C2F00", D_800B9300);

GolWorldEntity* Unk_800B9300::func_80100AEC() {
    return target;
}

// Follows `target` (its position into targetPos), or nothing.
void Unk_800B9300::func_80100AF8(GolWorldEntity* target) {
    this->target = target;
    if (target != NULL) {
        target->vfunc2(&targetPos);
        return;
    }
    Vec3f* p = &targetPos;
    p->z = 0.0f;
    p->y = 0.0f;
    targetPos.x = 0.0f;
}

void Unk_800B9300::func_80100B48(Vec3f* pos) {
    targetPos = *pos;
    target = NULL;
}

void Unk_800B9300::func_80100B68(Vec3f* out) {
    if (target != NULL) {
        target->func_80122414(out);
        return;
    }
    *out = targetPos;
}

void Unk_800B9300::func_80100BB4(Vec3f* out) {
    if (target != NULL) {
        target->vfunc2(out);
        return;
    }
    *out = targetPos;
}

s32 Unk_800B9300::func_80100C08(Unk_80113994* sphere) {
    Vec3f p = pos;
    return sphere->func_801135A4(&p);
}

// Ends the slow motion: the timers get back the frames they lost.
void Unk_800B9300::vfunc42() {
    u32 i = 0;
    if ((flags >> 4) & 1) {
        for (; i < timerCount; i++) {
            Unk_800CFBA0* clock = D_801274D0;
            clock->func_800CF2D0(&timers[i], -slowFrames);
        }
    }
    slowFrames = 0;
    slowRate = 1.0f / 6.0f;
    flags &= ~0x10;
}

// Slows the object down to `rate` for `frames` frames (flag 0x10); the timers run on.
void Unk_800B9300::vfunc41(s32 frames, f32 rate) {
    u32 i = 0;
    slowRate = rate;
    slowFrames += frames;
    for (; i < timerCount; i++) {
        Unk_800CFBA0* clock = D_801274D0;
        clock->func_800CF2D0(&timers[i], frames);
    }
    flags |= 0x10;
}

void Unk_800B9300::vfunc38() {
    Unk_800B8BC8::vfunc38();
    if (slot != NULL) {
        D_80128720->func_800F7508(this);
    }
}

Unk_800F7678_Entry* Unk_800B9300::func_80100DB8() {
    return slot;
}

void Unk_800B9300::func_80100DC4(Unk_800F7678_Entry* slot) {
    this->slot = slot;
    for (u32 i = 0; i < numChildren; i++) {
        Unk_800B9300* child = (Unk_800B9300*)children[i];
        if ((child->flags >> 5) & 1) {
            D_80128720->func_800F75D8(slot, child);
        }
    }
}

// Kind 9: ends the round when the clock allows it; kind 10: the player's "CHECKPOINT".
void Unk_800B9300::vfunc59(u8 kind) {
    switch (kind) {
        case 9:
            if (D_801274D0->running != 0) {
                D_80128630->hidden = 1;
            }
            break;
        case 10:
            D_80128FD8->func_80105EB4(D_800B92EC);
            break;
    }
}

// Makes the groups of the description's group list.
#ifdef NON_MATCHING
void Unk_800B9300::func_80100EB8() {  // differs: the null group's store is scheduled earlier
    u32 n = func_800F9EC0();
    Unk_800F0CF8* g = NULL;
    u32 count;
    if (script != NULL) {
        g = func_800EFF20(blobs, n, &count);
    } else {
        count = 0;
    }
    func_800F0B7C(groups, groupCount);
    groups = NULL;
    groupCount = 0;
    groups = g;
    groupCount = count;
}
#else
INCLUDE_ASM("src/seg2/tu_C2F00", func_80100EB8);
#endif

void Unk_800B9300::func_80100F30(u32 n) {
    groupCount = n;
}

void Unk_800B9300::func_80100F38(Unk_800F0CF8* g) {
    groups = g;
}

void Unk_800B9300::func_80100F40() {
    func_800F0B7C(groups, groupCount);
    groups = NULL;
    groupCount = 0;
}

// The effect made from the script's effect `i`.
#ifdef NON_MATCHING
Unk_800BC6D0* Unk_800B9300::func_80100F78(s8 i) {  // differs: the search loop's layout
    Unk_800BC6D0* fx = effects;
    if (script == NULL) {
        return NULL;
    }
    char* name = ((char(*)[8])script->unk54)[i];
    if (name == NULL) {
        return NULL;
    }
    while (1) {
        if (fx == NULL) {
            return NULL;
        }
        if (func_8000D374(name, (char*)&fx->record->unk14) == 0) {
            return fx;
        }
        fx = fx->next;
    }
}
#else
INCLUDE_ASM("src/seg2/tu_C2F00", func_80100F78);
#endif

// The variable the script keeps for message `key`.
s32 Unk_800B9300::func_80100FF0(s32 key) {
    return vars[(u8)script->func_800EC374(key)];
}

void Unk_800B9300::func_80101030(s32 key, s32 value) {
    vars[(u8)script->func_800EC374(key)] = value;
}

// Whether the script keeps a variable for message `key`.
s32 Unk_800B9300::func_80101078(s32 key) {
    s32 has = 0;
    if (script != NULL) {
        has = script->func_800EC354(key);
    }
    return has;
}

// The centre of sphere `i`.
Vec3f* Unk_800B9300::func_801010A0(u32 i) {
    if (i < func_800F9ECC()) {
        spheres[i].func_801137C0(&D_80129610);
    } else {
        D_80129610 = pos;
    }
    return &D_80129610;
}

// The index of the point of set `i` nearest to `pos`.
#ifdef NON_MATCHING
u8 Unk_800B9300::func_8010112C(u32 i, Vec3f* pos) {  // differs: the loop's shape (the ROM tests the masked index at the top)
    u32 nearest = 0;
    if (i < func_800F9ED8()) {
        f32 best = 10000000.0f;
        Vec3f p = *pos;
        u32 n = (u8)items[i].count;
        for (u32 j = 0; (u8)j < n; j++) {
            Vec3f q;
            items[i].func_80112BE0(j, &q);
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
INCLUDE_ASM("src/seg2/tu_C2F00", func_8010112C);
#endif

// The point of set `i` nearest to the object.
#ifdef NON_MATCHING
Vec3f* Unk_800B9300::func_80101260(u32 i) {  // differs: the position copy
    Vec3f p = pos;
    if (i >= func_800F9ED8()) {
        D_80129610 = p;
    } else {
        items[i].func_80112BE0(func_8010112C(i, &p), &D_80129610);
    }
    return &D_80129610;
}
#else
INCLUDE_ASM("src/seg2/tu_C2F00", func_80101260);
#endif

// A random point of set `i`.
Vec3f* Unk_800B9300::func_80101328(u32 i) {
    if (i < func_800F9ED8() && (u8)items[i].count != 0) {
        u8 n = (u8)items[i].count;
        D_8006B5E0 = (D_8006B5E0 + 1) & 0x3FF;
        items[i].func_80112BE0((s32)D_8006ADE0[D_8006B5E0] % n, &D_80129610);
    } else {
        D_80129610 = pos;
    }
    return &D_80129610;
}

// Point `j` of set `i`.
Vec3f* Unk_800B9300::func_80101418(u32 i, u32 j) {
    if (i < func_800F9ED8()) {
        items[i].func_80112BE0(j, &D_80129610);
    } else {
        D_80129610 = pos;
    }
    return &D_80129610;
}

// A random object of group `group`.
#ifdef NON_MATCHING
Unk_800B8BC8* Unk_800B9300::func_801014B4(u32 group) {  // differs: needs the atlas name of func_800F0B50 (_._12Unk_800F0B74); the random index
    if (group < func_800F9EC0()) {
        Unk_800F0B74 it;
        it.func_800F0A64(&groups[group]);
        D_8006B5E0 = (D_8006B5E0 + 1) & 0x3FF;
        return it.func_800F05E4(D_8006ADE0[D_8006B5E0] % it.total);
    }
    return NULL;
}
#else
INCLUDE_ASM("src/seg2/tu_C2F00", func_801014B4);
#endif

// Object `i` of group `group`.
#ifdef NON_MATCHING
Unk_800B8BC8* Unk_800B9300::func_80101570(u32 group, u32 i) {  // differs: matches; needs the atlas name of func_800F0B50 (_._12Unk_800F0B74)
    Unk_800F0B74 it;
    it.func_800F0A64(&groups[group]);
    return it.func_800F05E4(i);
}
#else
INCLUDE_ASM("src/seg2/tu_C2F00", func_80101570);
#endif

// Reads a string argument of a script command.
char* Unk_800B9300::func_801015E4(char** pc) {
    char* s = *pc + 1;
    char* str = s;
    s += strlen(s) + 1;
    *pc = s;
    return str;
}

// Reads a number argument of a script command: 0x3F a variable (its index into `index`),
// 0x40 and 0x42..0x46 a signed byte.
#ifdef NON_MATCHING
s32 Unk_800B9300::func_80101630(u8** pc, u8* index) {  // differs: the switch's layout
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
INCLUDE_ASM("src/seg2/tu_C2F00", func_80101630);
#endif

// Plays the animation `frames` frames slower (0: stops it at its first frame).
void Unk_800B9300::func_801016B0(u32 frames) {
    f32 rate = frames * 33.333332f;
    if (rate == 0.0f) {
        obj->obj->animEntity->func_8001FEB8(anim);
        obj->obj->animEntity->vfunc4(0);
        return;
    }
    obj->obj->animEntity->blendRate = 1.0f / rate;
}

// Runs a command list.
void Unk_800B9300::func_8010176C(Unk_800EAEE4* cmd) {
    s32 found;
    u8* code = cmd->func_800EAE40(&found);
    if (found) {
        func_800FBA94(code);
    }
}

// The variable for message 0x35, else the description's unk70.
s32 Unk_800B9300::vfunc29() {
    if (script != NULL && script->func_800EC354(0x35) != 0) {
        return vars[(u8)script->func_800EC374(0x35)];
    }
    return desc->unk70;
}

void Unk_800B9300::vfunc34(Vec3f* dir, f32 speed) {
    this->dir = *dir;
    this->speed = speed;
}

void Unk_800B9300::vfunc33(Vec3f* out, f32* speed) {
    *out = dir;
    *speed = this->speed;
}

// Whether the state handles message `key`.
s32 Unk_800B9300::func_8010185C(s32 key, u8 st) {
    if (script != NULL) {
        Unk_800EAEE4* end = script->func_800EC3E0(key);
        if (end != NULL) {
            s32 found;
            end->func_800EADF0(state, &found);
            if (found) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

// Sends message `key` to the children (flag 0x20) and itself.
void Unk_800B9300::func_801018B4(s32 key) {
    for (u32 i = 0; i < numChildren; i++) {
        Unk_800B9300* child = (Unk_800B9300*)children[i];
        if ((child->flags >> 5) & 1) {
            child->func_800FB8D0(key);
        }
    }
    func_800FB8D0(key);
}

// A message from the dispatcher: runs the handler of its key with its sender and object.
void Unk_800B9300::vfunc20(Unk_800CB950 msg) {
    if (D_801274D0->func_800CFB3C() == 0) {
        sender = msg.a;
        other = (Unk_800B9300*)msg.b;
        func_800FB8D0(msg.c);
        sender = NULL;
        other = NULL;
    }
}

// Stops (flag 4 off) and sends 0x31.
void Unk_800B9300::func_8010199C() {
    flags &= ~4;
    vfunc46();
    func_800FB8D0(0x31);
}

void Unk_800B9300::func_801019EC() {
    func_8010199C();
}

// Starts (flag 4) and sends 0x30.
void Unk_800B9300::func_80101A08() {
    flags |= 4;
    func_800FB8D0(0x30);
}

void Unk_800B9300::func_80101A30() {
    func_80101A08();
}

// The groups the script's 0x33 handlers name.
void Unk_800B9300::func_80101A4C() {
    u32 i = 0;
    if (script != NULL) {
        u32 n = script->countA;
        groupMask = 0;
        for (; i < n; i++) {
            Unk_800EAEE4* cmd = script->func_800EC4A0(i);
            if (cmd->unk0 == 0x33) {
                groupMask |= 1 << cmd->unk4;
            }
        }
    }
}

// Makes the actions `ids` (one per state) and starts the first.
void Unk_800B9300::func_80101AE8(u32 count, u8* ids) {
    actionCount = count;
    if (count == 0) {
        actions = NULL;
        return;
    }
    actions = new Unk_800BB200*[count];
    for (u32 i = 0; i < count; i++) {
        Unk_800BB200* a = D_80129020->func_8010CF90(ids[i], this);
        actions[i] = a;
    }
    if (desc->unk80 != 0) {
        flags |= 0x40;
    }
    actions[0]->vfunc3();
}

void Unk_800B9300::vfunc25() {
    func_80101A4C();
    if (func_80101078(0x2D) != 0) {
        s8 d = func_80100FF0(0x2D);
        nearDistSq = d * d;
    }
}

#ifdef NON_MATCHING
void Unk_800B9300::func_80101C1C() {  // differs: matches; needs the atlas name of func_800EC41C (_._12Unk_800EC440)
    if (script != NULL) {
        delete script;
    }
}
#else
INCLUDE_ASM("src/seg2/tu_C2F00", func_80101C1C);
#endif

void Unk_800B9300::func_80101C44() {
    script = new Unk_800EC440;
}

void Unk_800B9300::vfunc57() {
    state = 0;
    prevState = 0;
    action = 0;
    anim = 0;
    slowFrames = 0;
}

// Whether `to - from` is on the side of the plane through `dir` and `up` the cross product
// points to.
s32 func_80101C90(Vec3f dir, Vec3f up, Vec3f from, Vec3f to) {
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
s32 func_80101D58(Vec3f dir, Vec3f up, Vec3f from, Vec3f to) {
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

#ifdef NON_MATCHING
Unk_800B9300::~Unk_800B9300() {  // differs: matches; needs its atlas name (_._12Unk_800B9300), the base's (func_800FA684, _._12Unk_800B8BC8) and the vtable's (_vt.12Unk_800B9300)
}
#else
INCLUDE_ASM("src/seg2/tu_C2F00", func_80101DDC);
#endif

#ifdef NON_MATCHING
Unk_800B9300::Unk_800B9300() {  // differs: matches; needs the vtable's atlas name (_vt.12Unk_800B9300)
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
#else
INCLUDE_ASM("src/seg2/tu_C2F00", func_80101E00);
#endif

void Unk_800B9300::func_80101ECC(f32 speed) {
    animSpeed = speed;
}

f32 Unk_800B9300::func_80101ED4() {
    return animSpeed;
}

u8 Unk_800B9300::func_80101EE0() {
    return state;
}

s8 Unk_800B9300::func_80101EEC() {
    return unk10D;
}

s8 Unk_800B9300::func_80101EF8() {
    return unk10C;
}

u32 Unk_800B9300::func_80101F04() {
    return groupCount;
}

Unk_800F0CF8* Unk_800B9300::func_80101F10() {
    return groups;
}

Unk_800EC440* Unk_800B9300::func_80101F1C() {
    return script;
}

s32 Unk_800B9300::func_80101F28() {
    return (flags >> 2) & 1;
}

void Unk_800B9300::func_80101F38(Unk_800EC440* script) {
    this->script = script;
}

GolWorldEntity* Unk_800B9300::func_80101F40() {
    return target;
}

void Unk_800B9300::func_80101F4C(Unk_800F3CE8* odb) {
    this->odb = odb;
}
