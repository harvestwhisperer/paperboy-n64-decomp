#include "common.h"
#include "types/unk_80001820.h"
#include "ultra_gu.h"
#include "src/main/tu_1F7F0.h"
#include "src/main/tu_29ED0.h"
#include "src/main/tu_E2C0.h"

// Poses skeleton `index` from the current animation (blended with the second one when
// flags & 0x20000), once per skeleton frame.
#ifdef NON_MATCHING
void func_8001EBF0(Unk_80001820* self, s32 index) {  // differs: stack slots and registers of the locals in the blend set-up
    f32 rot[4];
    f32 blendRot[4];
    Vec3f pos;
    Vec3f blendPos;
    f32 tmp[4];  // the blended position, then the blended rotation
    Vec3f step;
    s32 frames;
    s32 base;
    s32 blendFrames = 0;
    s32 blendBase = 0;
    f32 t;
    f32 blendT = 0.0f;
    s32 skip = 0;

    if (!(self->flags & 0x10000) || self->animIndex >= self->animSet[index]->animCount) {
        skip = 1;
    }
    if (skip) {
        return;
    }
    Unk_8001EBF0* skel = self->skeleton[index];
    s32 frame = skel->frame;
    if (frame == self->posedFrame[index]) {
        return;
    }
    skel->frame = frame + 1;
    if (frame + 1 == -1) {
        skel->frame = 0;
    }
    self->posedFrame[index] = skel->frame;
    blendRot[0] = 0.0f;
    blendRot[1] = 0.0f;
    blendRot[2] = 0.0f;
    blendRot[3] = 1.0f;
    CmbModelPartTrackData* td = &self->animSet[index]->trackData;
    CmbModelPartData* a = &self->animSet[index]->anims[self->animIndex];
    base = a->field20;
    if (self->flags & 0x40000) {
        frames = a->field26;
        t = a->wrapValue(self->time);
    } else {
        frames = a->field24;
        t = self->time;
    }
    if (self->flags & 0x20000) {
        Unk_80000FA0* set = self->animSet[index];
        if (self->blendAnim < set->animCount) {
            CmbModelPartData* b = &set->anims[self->blendAnim];
            blendBase = b->field20;
            if (self->flags & 0x400000) {
                blendFrames = b->field26;
                blendT = b->wrapValue(self->blendTime);
            } else {
                blendFrames = b->field24;
                blendT = self->blendTime;
            }
        }
    }
    for (u32 p = 0; p < skel->partCount; p++) {
        s32 hasBlendPos = 0;
        s32 hasBlendRot = 0;
        blendPos.x = 0.0f;
        blendPos.y = 0.0f;
        blendPos.z = 0.0f;
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        GolTransformBase* part = skel->vfunc7(p);
        CmbModelPartTrack* track = &self->animSet[index]->tracks[base + p];
        s32 hasPos = td->func_80020860(&pos, track, t, frames);
        s32 hasRot = td->func_80020B00(rot, track, t, frames);
        if (self->flags & 0x20000) {
            CmbModelPartTrack* track2 = &self->animSet[index]->tracks[blendBase + p];
            hasBlendPos = td->func_80020860(&blendPos, track2, blendT, blendFrames);
            hasBlendRot = td->func_80020B00(blendRot, track2, blendT, blendFrames);
        }
        if (hasPos) {
            if (hasBlendPos) {
                tmp[0] = blendPos.x - pos.x;
                tmp[1] = blendPos.y - pos.y;
                tmp[2] = blendPos.z - pos.z;
                f32 s = self->blend;
                step.x = tmp[0] * s;
                step.y = tmp[1] * s;
                step.z = tmp[2] * s;
                tmp[0] = pos.x + step.x;
                tmp[1] = pos.y + step.y;
                tmp[2] = pos.z + step.z;
                part->vfunc18(tmp);
            } else {
                part->vfunc18((f32*)&pos);
            }
        } else if (hasBlendPos) {
            part->vfunc18((f32*)&blendPos);
        }
        if (hasRot) {
            if (hasBlendRot) {
                quat_nlerp(rot, blendRot, self->blend, tmp);
                part->vfunc12(tmp);
            } else {
                part->vfunc12(rot);
            }
        } else if (hasBlendRot) {
            part->vfunc12(blendRot);
        }
    }
}
#else
INCLUDE_ASM("src/main/tu_1F7F0", func_8001EBF0);
#endif

static inline void resetPosed(Unk_80001820* e) {
    for (u32 i = 0; i < N_ANIM_SLOTS; i++) {
        e->posedFrame[i] = -1;
    }
}

static inline void setAnim(Unk_80001820* e, u16 anim, s32 startFrame) {
    resetPosed(e);
    e->animIndex = anim;
    e->halfExtent = -1.0f;
    e->animSet[0]->anims[anim].getPos((f32*)&e->target);
    e->flags = (e->flags & ~0x5E0000) | 0x40000;
    e->speed = e->animSet[0]->anims[e->animIndex].speed;
    if (startFrame != 0) {
        e->time = (f32)startFrame * e->speed;
    } else {
        e->time = 0.0f;
    }
    CmbModelPartData* a = (CmbModelPartData*)(e->animIndex * sizeof(CmbModelPartData) + (u32)e->animSet[0]->anims);
    e->animVel = *(Vec3f*)a->vec1;
    e->vel = e->animVel;
}

// Starts animation `anim`: at once (blendFrames 0, from startTime), or blended in over
// blendFrames frames.
#ifdef NON_MATCHING
void Unk_80001820::func_8001F038(u16 anim, s32 blendFrames, f32 startTime, s32 a4, s32 a5, s32 loop) {  // differs: the ROM loads stack arguments a4/a5 where used, not at entry
    resetPosed(this);
    if (blendFrames == 0) {
        setAnim(this, anim, startTime == 0.0f ? 0 : (s32)(startTime / animSet[0]->anims[animIndex].speed));
        if (!loop) {
            flags &= ~0x40000;
        }
    } else {
        u16 cur;
        if (flags & 0x20000) {
            cur = blendAnim;
        } else {
            cur = animIndex;
        }
        if (anim != cur) {
            if (flags & 0x20000) {
                speed = blendSpeed;
                time = blendTime;
                animIndex = blendAnim;
                halfExtent = -1.0f;
                animVel = blendVel;
                vel = blendVel;
                if (flags & 0x400000) {
                    flags |= 0x40000;
                } else {
                    flags &= ~0x40000;
                }
            }
            blendAnim = anim;
            flags = (flags & ~0x580000) | 0x20000;
            if (loop) {
                flags |= 0x400000;
            }
            blendTime = startTime;
            blend = 0.0f;
            blendRate = 1.0f / (f32)blendFrames;
            unkA8 = a4;
            blendSpeed = animSet[0]->anims[blendAnim].speed;
            unkC4 = a5;
            if (a4 == 0) {
                animVel.x = 0.0f;
                animVel.y = 0.0f;
                animVel.z = 0.0f;
            }
            blendVel = *(Vec3f*)animSet[0]->anims[blendAnim].vec1;
        }
    }
}
#else
INCLUDE_ASM("src/main/tu_1F7F0", func_8001F038);
#endif

// Advances the animation (and the blend) by dt frames.
void Unk_80001820::vfunc4(s32 dt) {
    flags &= ~0x2000000;
    if (flags & 0x10000) {
        resetPosed(this);
        if (flags & 0x20000) {
            f32 fdt = (f32)dt;
            f32 b = blend + fdt * blendRate;
            halfExtent = -1.0f;
            blend = b;
            if (b >= 1.0f) {
                flags &= ~0x160000;
                speed = blendSpeed;
                time = blendTime;
                animIndex = blendAnim;
                animVel = blendVel;
                vel = blendVel;
                dt -= (s32)((blend - 1.0f) / blendRate);
                if (flags & 0x400000) {
                    flags |= 0x40000;
                }
            } else {
                if (unkA8 != 0) {
                    f32 t = time + fdt * speed;
                    time = t;
                    CmbModelPartData* a = (CmbModelPartData*)(animIndex * sizeof(CmbModelPartData) + (u32)animSet[0]->anims);
                    f32 end = (f32)(a->field24 - 1);
                    if (end < t) {
                        if (flags & 0x40000) {
                            end = a->wrapValue(t);
                        }
                        time = end;
                    }
                }
                if (unkC4 != 0) {
                    f32 t = blendTime + (f32)dt * blendSpeed;
                    blendTime = t;
                    CmbModelPartData* a = (CmbModelPartData*)(blendAnim * sizeof(CmbModelPartData) + (u32)animSet[0]->anims);
                    f32 end = (f32)(a->field24 - 1);
                    if (end < t) {
                        if (flags & 0x400000) {
                            end = a->wrapValue(t);
                        }
                        blendTime = end;
                    }
                }
                Vec3f* to = &blendVel;
                Vec3f* from = &animVel;
                Vec3f* v = &vel;
                v->x = to->x - from->x;
                v->y = to->y - from->y;
                v->z = to->z - from->z;
                f32 s = blend;
                Vec3f d;
                d.x = v->x * s;
                d.y = v->y * s;
                d.z = v->z * s;
                v->x = from->x + d.x;
                v->y = from->y + d.y;
                v->z = from->z + d.z;
            }
        }
        if (!(flags & 0x20000)) {
            f32 t = time + (f32)dt * speed;
            time = t;
            CmbModelPartData* a = (CmbModelPartData*)(animIndex * sizeof(CmbModelPartData) + (u32)animSet[0]->anims);
            f32 end = (f32)(a->field24 - 1);
            if (end <= t) {
                if (flags & 0x40000) {
                    f32 w = a->wrapValue(t);
                    if (w < time) {
                        flags |= 0x2000000;
                    }
                    time = w;
                } else {
                    if (flags & 0x100000) {
                        func_8001FD7C(blendAnim, 0);
                    } else {
                        time = end;
                    }
                    flags |= 0x80000;
                }
            }
        }
    }
    GolModelEntity::vfunc4(dt);
}

// Bounding sphere of slot `index`: the animation's (both animations' when blending) or the
// model's, scaled.
#ifdef NON_MATCHING
void Unk_80001820::vfunc20(s32 index) {  // differs: one multiply's register order
    GolModelBase* m = anim[index];
    if (m == NULL) {
        func_80022144(0.0f);
        return;
    }
    Vec3f c;
    Vec3f c2;
    f32 rad[2];  // an array: the ROM keeps both radii on the stack
    f32 s;
    if (flags & 0x10000) {
        CmbModelPartData* a = (CmbModelPartData*)(animIndex * sizeof(CmbModelPartData) + (u32)animSet[index]->anims);
        c = *(Vec3f*)a->vec2;
        rad[0] = a->vec2[3];
        if (flags & 0x20000) {
            CmbModelPartData* b = (CmbModelPartData*)(blendAnim * sizeof(CmbModelPartData) + (u32)animSet[index]->anims);
            c2 = *(Vec3f*)b->vec2;
            rad[1] = b->vec2[3];
            c.x = (c.x + c2.x) * 0.5f;
            c.y = (c.y + c2.y) * 0.5f;
            c.z = (c.z + c2.z) * 0.5f;
            if (rad[0] < rad[1]) {
                rad[0] = rad[1];
            }
            f32 dx = c.x - c2.x;
            f32 dy = c.y - c2.y;
            f32 dz = c.z - c2.z;
            rad[0] += sqrtf(dx * dx + dy * dy + dz * dz);
        }
        s = scale * anim[index]->unk40;
    } else {
        c = m->unk24;
        s = scale;
        rad[0] = m->unk30;
    }
    Vec3f* p = &c;
    p->x *= s;
    p->y *= s;
    p->z *= s;
    vfunc12(p, &c2);
    func_80022168(&c2);
    func_80022144(rad[0] * s);
}
#else
INCLUDE_ASM("src/main/tu_1F7F0", func_8001F790);
#endif

INCLUDE_RODATA("src/main/tu_1F7F0", _vt.12Unk_80001820);

#ifdef NON_MATCHING
void Unk_80001820::func_8001F9DC(s32 index, s32 part, s32 anim, f32* outRot) {  // differs: instruction order of the track address
    Unk_80000FA0* set = animSet[index];
    CmbModelPartData* a = &set->anims[anim];
    u16 n = a->field24;
    set->trackData.func_80020B00(outRot, &set->tracks[a->field20 + part], (f32)(n - 1), n);
}
#else
INCLUDE_ASM("src/main/tu_1F7F0", func_8001F9DC);
#endif

#ifdef NON_MATCHING
void Unk_80001820::func_8001FA58(s32 index, s32 part, s32 anim, Vec3f* outPos) {  // differs: instruction order of the track address
    Unk_80000FA0* set = animSet[index];
    CmbModelPartData* a = &set->anims[anim];
    u16 n = a->field24;
    set->trackData.func_80020860(outPos, &set->tracks[a->field20 + part], (f32)(n - 1), n);
}
#else
INCLUDE_ASM("src/main/tu_1F7F0", func_8001FA58);
#endif

void Unk_80001820::func_8001FAD4(s32 index, s32 part, s32 anim, s32 frame, f32* outRot) {
    Unk_80000FA0* set = animSet[index];
    CmbModelPartData* a = &set->anims[anim];
    set->trackData.func_80020B00(outRot, &set->tracks[a->field20 + part], (f32)frame * speed, a->field24);
}

void Unk_80001820::func_8001FB54(s32 index, s32 part, s32 anim, s32 frame, Vec3f* outPos) {
    Unk_80000FA0* set = animSet[index];
    CmbModelPartData* a = &set->anims[anim];
    set->trackData.func_80020860(outPos, &set->tracks[a->field20 + part], (f32)frame * speed, a->field24);
}

// Whether a non-looping animation has reached its last frame.
s32 Unk_80001820::func_8001FBD4() {
    s32 done = 0;
    if ((flags & 0x80000) ||
        (!(flags & 0x40000) && (f32)(animSet[0]->anims[animIndex].field24 - 1) <= time)) {
        done = 1;
    }
    return done;
}

#ifdef NON_MATCHING
void Unk_80001820::vfunc6(Vec3f* point, GolWorldEntity_FrustumResult* result) {  // differs: the radius copy is scheduled differently
    Vec3f pos;

    func_80122414(&pos);
    u32 i = 0;
    if (animRadius[0] != 1e37f) {
        Vec3f* p = &pos;
        f32 dx = point->x - p->x;
        f32 dy = point->y - p->y;
        f32 dz = point->z - p->z;
        f32 distSq = dx * dx + dy * dy + dz * dz;
        f32 r = animRadius[0];
        while (r < distSq) {
            i++;
            if (i >= N_ANIM_SLOTS) {
                result->result = 0;
                return;
            }
        }
    }
    result->pad = i;
    if (anim[i] == NULL) {
        result->result = 0;
        return;
    }
    if (i != 0) {
        vfunc20(i);
        func_80122414(&pos);
    }
    result->result = func_80029480((FrustumData*)point, &pos, func_801223AC());
}
#else
INCLUDE_ASM("src/main/tu_1F7F0", func_8001FC50);
#endif

#ifdef NON_MATCHING
void Unk_80001820::func_8001FD7C(s32 anim, s32 startFrame) {  // differs: loop registers and the animIndex store order
    setAnim(this, anim, startFrame);
}
#else
INCLUDE_ASM("src/main/tu_1F7F0", func_8001FD7C);
#endif

void Unk_80001820::func_8001FEB8(s32 anim) {
    func_8001FD7C(anim, 0);
}

#ifdef NON_MATCHING
void Unk_80001820::func_8001FED4(Unk_8001EBF0* skel, Unk_80000FA0* set, f32 radius) {  // differs: the ROM has the single-slot loop folded away (index 0 kept)
    for (s32 i = 0; i < N_ANIM_SLOTS; i++) {
        skeleton[i] = skel;
        posedFrame[i] = -1;
        animSet[i] = set;
        animRadius[i] = radius;
    }
}
#else
INCLUDE_ASM("src/main/tu_1F7F0", func_8001FED4);
#endif

#ifdef NON_MATCHING
void Unk_80001820::func_8001FEFC(GolModelBase* model, Unk_8001EBF0* skel, Unk_80000FA0* set, f32 radius) {  // differs: the ROM has the single-slot loop folded away (index 0 kept)
    for (s32 i = 0; i < N_ANIM_SLOTS; i++) {
        anim[i] = model;
        skeleton[i] = skel;
        posedFrame[i] = -1;
        animSet[i] = set;
        animRadius[i] = radius;
    }
}
#else
INCLUDE_ASM("src/main/tu_1F7F0", func_8001FEFC);
#endif

void Unk_80001820::func_8001FF28() {
    resetPosed(this);
}

void Unk_80001820::func_8001FF48() {
    for (u32 i = 0; i < N_ANIM_SLOTS; i++) {
        skeleton[i] = NULL;
        animSet[i] = NULL;
        posedFrame[i] = -1;
    }
    animIndex = 0;
    time = 0.0f;
    speed = 0.0f;
    blendAnim = 0;
    blendTime = 0.0f;
    blendSpeed = 0.0f;
    blend = 0.0f;
    blendRate = 0.0f;
    halfExtent = -1.0f;
}

void Unk_80001820::vfunc22() {
    GolModelEntity::vfunc22();
    func_8001FF48();
}

void Unk_80001820::func_8001FFC8(Unk_8001EBF0* skel, Unk_80000FA0* set, f32 radius) {
    animRadius[0] = radius;
    halfExtent = 0.0f;
    yawRate = 0;
    pitchRate = 0;
    yawVel = 0;
    pitchVel = 0;
    skeleton[0] = skel;
    animSet[0] = set;
    scale = 1.0f;
    flags |= 1;
}

void Unk_80001820::func_80020004(GolModelBase* model, Unk_8001EBF0* skel, Unk_80000FA0* set, f32 radius) {
    GolModelEntity::vfunc21(model, radius);
    skeleton[0] = skel;
    animSet[0] = set;
}

Unk_80001820::Unk_80001820() {
    func_8001FF48();
}

Unk_80000FA0* Unk_80001820::func_80020088(s32 index) {
    return animSet[index];
}

WorldNode* func_8002009C(Unk_80001820* self, s32 index) {
    return self->skeleton[index];
}

s32 Unk_80001820::func_800200B0() {
    return flags & 0x2000000;
}

f32 Unk_80001820::func_800200C0() {
    return (flags & 0x20000) ? blendTime / blendSpeed : time / speed;
}

f32 Unk_80001820::func_800200F4() {
    return time / speed;
}

f32 Unk_80001820::func_80020104() {
    return (flags & 0x20000) ? blendTime : time;
}

f32 Unk_80001820::func_80020130() {
    return time;
}

void Unk_80001820::func_8002013C(f32 v) {
    blendSpeed = v;
}

void Unk_80001820::func_80020144(f32 v) {
    speed = v;
}

f32 Unk_80001820::func_8002014C() {
    return (flags & 0x20000) ? blendSpeed : speed;
}

f32 Unk_80001820::func_80020178() {
    return speed;
}

void Unk_80001820::func_80020184(f32 v) {
    blendRate = v;
}

f32 Unk_80001820::func_8002018C() {
    return blendRate;
}

f32 Unk_80001820::func_80020198() {
    return blend;
}

s32 Unk_80001820::func_800201A4() {
    s32 a = -1;
    if (flags & 0x120000) {
        a = blendAnim;
    }
    return a;
}

u16 Unk_80001820::func_800201C4() {
    return (flags & 0x20000) ? blendAnim : animIndex;
}

u16 Unk_80001820::func_800201F0() {
    return animIndex;
}

// Queues animation `anim` to start when the current one ends.
void Unk_80001820::func_800201FC(u16 anim, s32 loop) {
    blendAnim = anim;
    flags = (flags & ~0x4E0000) | 0x100000;
    if (loop) {
        flags |= 0x400000;
    }
}

void Unk_80001820::func_80020234() {
    flags &= ~0x200000;
}

void Unk_80001820::func_8002024C() {
    flags |= 0x200000;
}

void Unk_80001820::func_80020260() {
    flags &= ~0x40000;
}

void Unk_80001820::func_80020278() {
    flags |= 0x40000;
}

void Unk_80001820::func_8002028C() {
    flags &= ~0x10000;
}

void Unk_80001820::func_800202A4() {
    flags |= 0x10000;
}

s32 Unk_80001820::func_800202B8() {
    if (!(flags & 0x20000)) {
        return flags & 0x40000;
    }
    return flags & 0x400000;
}

s32 Unk_80001820::func_800202E0() {
    return flags & 0x400000;
}

s32 Unk_80001820::func_800202F0() {
    return flags & 0x40000;
}

s32 Unk_80001820::func_80020300() {
    return flags & 0x40000;
}

s32 Unk_80001820::func_80020310() {
    return flags & 0x20000;
}

s32 Unk_80001820::func_80020320() {
    return flags & 0x10000;
}

void Unk_80001820::func_80020330(f32 frame) {
    func_8001FF28();
    blendTime = frame * blendSpeed;
}

void Unk_80001820::func_8002036C(f32 t) {
    func_8001FF28();
    blendTime = t;
}

void Unk_80001820::func_800203A0(f32 frame) {
    func_8001FF28();
    time = frame * speed;
}

void Unk_80001820::func_800203DC(f32 t) {
    func_8001FF28();
    time = t;
}
