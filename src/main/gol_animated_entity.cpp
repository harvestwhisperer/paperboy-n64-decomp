#include "common.h"
#include "types/gol_animated_entity.h"
#include "ultra_gu.h"
#include "src/main/gol_animated_entity.h"
#include "src/main/gdb_vertex_array.h"
#include "src/main/math.h"

// Poses skeleton `index` from the current animation (blended with the second one when
// flags & 0x20000), once per skeleton frame.
#ifdef NON_MATCHING
void GolAnimatedEntity::poseSkeleton(s32 index) {  // differs: stack slots and registers of the locals in the blend set-up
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

    if (!(this->flags & 0x10000) || this->animIndex >= this->animSet[index]->numParts) {
        skip = 1;
    }
    if (skip) {
        return;
    }
    N64Skeleton* skel = this->skeleton[index];
    s32 frame = skel->frame;
    if (frame == this->posedFrame[index]) {
        return;
    }
    skel->frame = frame + 1;
    if (frame + 1 == -1) {
        skel->frame = 0;
    }
    this->posedFrame[index] = skel->frame;
    blendRot[0] = 0.0f;
    blendRot[1] = 0.0f;
    blendRot[2] = 0.0f;
    blendRot[3] = 1.0f;
    CmbModelPartTrackData* td = &this->animSet[index]->trackData;
    CmbModelPartData* a = &this->animSet[index]->parts[this->animIndex];
    base = a->trackBase;
    if (this->flags & 0x40000) {
        frames = a->loopFrames;
        t = a->wrapValue(this->time);
    } else {
        frames = a->frames;
        t = this->time;
    }
    if (this->flags & 0x20000) {
        GolAnimationTable* set = this->animSet[index];
        if (this->blendAnim < set->numParts) {
            CmbModelPartData* b = &set->parts[this->blendAnim];
            blendBase = b->trackBase;
            if (this->flags & 0x400000) {
                blendFrames = b->loopFrames;
                blendT = b->wrapValue(this->blendTime);
            } else {
                blendFrames = b->frames;
                blendT = this->blendTime;
            }
        }
    }
    for (u32 p = 0; p < skel->count; p++) {
        s32 hasBlendPos = 0;
        s32 hasBlendRot = 0;
        blendPos.x = 0.0f;
        blendPos.y = 0.0f;
        blendPos.z = 0.0f;
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        GolTransformBase* part = skel->getTransform(p);
        CmbModelPartTrack* track = &this->animSet[index]->tracks[base + p];
        s32 hasPos = td->sampleOffset(&pos, track, t, frames);
        s32 hasRot = td->sampleRotation(rot, track, t, frames);
        if (this->flags & 0x20000) {
            CmbModelPartTrack* track2 = &this->animSet[index]->tracks[blendBase + p];
            hasBlendPos = td->sampleOffset(&blendPos, track2, blendT, blendFrames);
            hasBlendRot = td->sampleRotation(blendRot, track2, blendT, blendFrames);
        }
        if (hasPos) {
            if (hasBlendPos) {
                tmp[0] = blendPos.x - pos.x;
                tmp[1] = blendPos.y - pos.y;
                tmp[2] = blendPos.z - pos.z;
                f32 s = this->blend;
                step.x = tmp[0] * s;
                step.y = tmp[1] * s;
                step.z = tmp[2] * s;
                tmp[0] = pos.x + step.x;
                tmp[1] = pos.y + step.y;
                tmp[2] = pos.z + step.z;
                part->setPosition(tmp);
            } else {
                part->setPosition((f32*)&pos);
            }
        } else if (hasBlendPos) {
            part->setPosition((f32*)&blendPos);
        }
        if (hasRot) {
            if (hasBlendRot) {
                quat_nlerp(rot, blendRot, this->blend, tmp);
                part->setRotation(tmp);
            } else {
                part->setRotation(rot);
            }
        } else if (hasBlendRot) {
            part->setRotation(blendRot);
        }
    }
}
#else
INCLUDE_ASM("src/main/gol_animated_entity", poseSkeleton__17GolAnimatedEntityl);
#endif

static inline void resetPosed(GolAnimatedEntity* e) {
    for (u32 i = 0; i < N_ANIM_SLOTS; i++) {
        e->posedFrame[i] = -1;
    }
}

static inline void setAnim(GolAnimatedEntity* e, u16 anim, s32 startFrame) {
    resetPosed(e);
    e->animIndex = anim;
    e->halfExtent = -1.0f;
    e->animSet[0]->parts[anim].getPos((f32*)&e->target);
    e->flags = (e->flags & ~0x5E0000) | 0x40000;
    e->speed = e->animSet[0]->parts[e->animIndex].speed;
    if (startFrame != 0) {
        e->time = (f32)startFrame * e->speed;
    } else {
        e->time = 0.0f;
    }
    CmbModelPartData* a = (CmbModelPartData*)(e->animIndex * sizeof(CmbModelPartData) + (u32)e->animSet[0]->parts);
    e->animVel = a->vel;
    e->vel = e->animVel;
}

// Starts animation `anim`: at once (blendFrames 0, from startTime), or blended in over
// blendFrames frames.
#ifdef NON_MATCHING
void GolAnimatedEntity::playAnim(s32 anim, s32 blendFrames, f32 startTime, s32 a4, s32 a5, s32 loop) {  // differs: the ROM loads stack arguments a4/a5 where used, not at entry
    resetPosed(this);
    if (blendFrames == 0) {
        ::setAnim(this, anim, startTime == 0.0f ? 0 : (s32)(startTime / animSet[0]->parts[animIndex].speed));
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
            blendSpeed = animSet[0]->parts[blendAnim].speed;
            unkC4 = a5;
            if (a4 == 0) {
                animVel.x = 0.0f;
                animVel.y = 0.0f;
                animVel.z = 0.0f;
            }
            blendVel = animSet[0]->parts[blendAnim].vel;
        }
    }
}
#else
INCLUDE_ASM("src/main/gol_animated_entity", playAnim__17GolAnimatedEntityllflll);
#endif

// Advances the animation (and the blend) by dt frames.
void GolAnimatedEntity::update(s32 dt) {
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
                    CmbModelPartData* a = (CmbModelPartData*)(animIndex * sizeof(CmbModelPartData) + (u32)animSet[0]->parts);
                    f32 end = (f32)(a->frames - 1);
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
                    CmbModelPartData* a = (CmbModelPartData*)(blendAnim * sizeof(CmbModelPartData) + (u32)animSet[0]->parts);
                    f32 end = (f32)(a->frames - 1);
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
            CmbModelPartData* a = (CmbModelPartData*)(animIndex * sizeof(CmbModelPartData) + (u32)animSet[0]->parts);
            f32 end = (f32)(a->frames - 1);
            if (end <= t) {
                if (flags & 0x40000) {
                    f32 w = a->wrapValue(t);
                    if (w < time) {
                        flags |= 0x2000000;
                    }
                    time = w;
                } else {
                    if (flags & 0x100000) {
                        setAnimAt(blendAnim, 0);
                    } else {
                        time = end;
                    }
                    flags |= 0x80000;
                }
            }
        }
    }
    GolModelEntity::update(dt);
}

// Bounding sphere of slot `index`: the animation's (both animations' when blending) or the
// model's, scaled.
#ifdef NON_MATCHING
void GolAnimatedEntity::updateBounds(s32 index) {  // differs: one multiply's register order
    GolModelBase* m = anim[index];
    if (m == NULL) {
        setHalfExtent(0.0f);
        return;
    }
    Vec3f c;
    Vec3f c2;
    f32 rad[2];  // an array: the ROM keeps both radii on the stack
    f32 s;
    if (flags & 0x10000) {
        CmbModelPartData* a = (CmbModelPartData*)(animIndex * sizeof(CmbModelPartData) + (u32)animSet[index]->parts);
        c = a->bounds.center;
        rad[0] = a->bounds.radius;
        if (flags & 0x20000) {
            CmbModelPartData* b = (CmbModelPartData*)(blendAnim * sizeof(CmbModelPartData) + (u32)animSet[index]->parts);
            c2 = b->bounds.center;
            rad[1] = b->bounds.radius;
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
        s = scale * anim[index]->scale;
    } else {
        c = m->boundCenter;
        s = scale;
        rad[0] = m->boundRadius;
    }
    Vec3f* p = &c;
    p->x *= s;
    p->y *= s;
    p->z *= s;
    localToWorld(p, &c2);
    setPos(&c2);
    setHalfExtent(rad[0] * s);
}
#else
INCLUDE_ASM("src/main/gol_animated_entity", updateBounds__17GolAnimatedEntityl);
#endif

INCLUDE_RODATA("src/main/gol_animated_entity", _vt.17GolAnimatedEntity);

#ifdef NON_MATCHING
void GolAnimatedEntity::getEndRotation(s32 index, s32 part, s32 anim, f32* outRot) {  // differs: instruction order of the track address
    GolAnimationTable* set = animSet[index];
    CmbModelPartData* a = &set->parts[anim];
    u16 n = a->frames;
    set->trackData.sampleRotation(outRot, &set->tracks[a->trackBase + part], (f32)(n - 1), n);
}
#else
INCLUDE_ASM("src/main/gol_animated_entity", getEndRotation__17GolAnimatedEntitylllPf);
#endif

#ifdef NON_MATCHING
void GolAnimatedEntity::getEndOffset(s32 index, s32 part, s32 anim, Vec3f* outPos) {  // differs: instruction order of the track address
    GolAnimationTable* set = animSet[index];
    CmbModelPartData* a = &set->parts[anim];
    u16 n = a->frames;
    set->trackData.sampleOffset(outPos, &set->tracks[a->trackBase + part], (f32)(n - 1), n);
}
#else
INCLUDE_ASM("src/main/gol_animated_entity", getEndOffset__17GolAnimatedEntitylllP5Vec3f);
#endif

void GolAnimatedEntity::getRotationAt(s32 index, s32 part, s32 anim, s32 frame, f32* outRot) {
    GolAnimationTable* set = animSet[index];
    CmbModelPartData* a = &set->parts[anim];
    set->trackData.sampleRotation(outRot, &set->tracks[a->trackBase + part], (f32)frame * speed, a->frames);
}

void GolAnimatedEntity::getOffsetAt(s32 index, s32 part, s32 anim, s32 frame, Vec3f* outPos) {
    GolAnimationTable* set = animSet[index];
    CmbModelPartData* a = &set->parts[anim];
    set->trackData.sampleOffset(outPos, &set->tracks[a->trackBase + part], (f32)frame * speed, a->frames);
}

// Whether a non-looping animation has reached its last frame.
s32 GolAnimatedEntity::isFinished() {
    s32 done = 0;
    if ((flags & 0x80000) ||
        (!(flags & 0x40000) && (f32)(animSet[0]->parts[animIndex].frames - 1) <= time)) {
        done = 1;
    }
    return done;
}

#ifdef NON_MATCHING
void GolAnimatedEntity::testFrustum(FrustumData* frustum, GolWorldEntity_FrustumResult* result) {  // differs: the radius copy is scheduled differently
    Vec3f* point = (Vec3f*)frustum->near.header;
    Vec3f pos;

    getCenter(&pos);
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
        updateBounds(i);
        getCenter(&pos);
    }
    result->result = Frustum_TestSphere(frustum, &pos, getRadius());
}
#else
INCLUDE_ASM("src/main/gol_animated_entity", testFrustum__17GolAnimatedEntityP11FrustumDataP28GolWorldEntity_FrustumResult);
#endif

#ifdef NON_MATCHING
void GolAnimatedEntity::setAnimAt(s32 anim, s32 startFrame) {  // differs: loop registers and the animIndex store order
    ::setAnim(this, anim, startFrame);
}
#else
INCLUDE_ASM("src/main/gol_animated_entity", setAnimAt__17GolAnimatedEntityll);
#endif

void GolAnimatedEntity::setAnim(s32 anim) {
    setAnimAt(anim, 0);
}

#ifdef NON_MATCHING
void GolAnimatedEntity::attachSkeleton(N64Skeleton* skel, GolAnimationTable* set, f32 radius) {  // differs: the ROM has the single-slot loop folded away (index 0 kept)
    for (s32 i = 0; i < N_ANIM_SLOTS; i++) {
        skeleton[i] = skel;
        posedFrame[i] = -1;
        animSet[i] = set;
        animRadius[i] = radius;
    }
}
#else
INCLUDE_ASM("src/main/gol_animated_entity", attachSkeleton__17GolAnimatedEntityP11N64SkeletonP17GolAnimationTablef);
#endif

#ifdef NON_MATCHING
void GolAnimatedEntity::attachModelSkeleton(GolModelBase* model, N64Skeleton* skel, GolAnimationTable* set, f32 radius) {  // differs: the ROM has the single-slot loop folded away (index 0 kept)
    for (s32 i = 0; i < N_ANIM_SLOTS; i++) {
        anim[i] = model;
        skeleton[i] = skel;
        posedFrame[i] = -1;
        animSet[i] = set;
        animRadius[i] = radius;
    }
}
#else
INCLUDE_ASM("src/main/gol_animated_entity", attachModelSkeleton__17GolAnimatedEntityP12GolModelBaseP11N64SkeletonP17GolAnimationTablef);
#endif

void GolAnimatedEntity::clearPosedFrames() {
    resetPosed(this);
}

void GolAnimatedEntity::resetAnim() {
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

void GolAnimatedEntity::reset() {
    GolModelEntity::reset();
    resetAnim();
}

void GolAnimatedEntity::setup(N64Skeleton* skel, GolAnimationTable* set, f32 radius) {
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

void GolAnimatedEntity::setupWithModel(GolModelBase* model, N64Skeleton* skel, GolAnimationTable* set, f32 radius) {
    GolModelEntity::setModel(model, radius);
    skeleton[0] = skel;
    animSet[0] = set;
}

GolAnimatedEntity::GolAnimatedEntity() {
    resetAnim();
}

GolAnimationTable* GolAnimatedEntity::getAnimTable(s32 index) {
    return animSet[index];
}

GolSkeletonBase* GolAnimatedEntity::getSkeleton(s32 index) {
    return skeleton[index];
}

s32 GolAnimatedEntity::hasWrapped() {
    return flags & 0x2000000;
}

f32 GolAnimatedEntity::getCurrentFrame() {
    return (flags & 0x20000) ? blendTime / blendSpeed : time / speed;
}

f32 GolAnimatedEntity::getFrame() {
    return time / speed;
}

f32 GolAnimatedEntity::getCurrentTime() {
    return (flags & 0x20000) ? blendTime : time;
}

f32 GolAnimatedEntity::getTime() {
    return time;
}

void GolAnimatedEntity::setBlendSpeed(f32 v) {
    blendSpeed = v;
}

void GolAnimatedEntity::setSpeed(f32 v) {
    speed = v;
}

f32 GolAnimatedEntity::getCurrentSpeed() {
    return (flags & 0x20000) ? blendSpeed : speed;
}

f32 GolAnimatedEntity::getSpeed() {
    return speed;
}

void GolAnimatedEntity::setBlendRate(f32 v) {
    blendRate = v;
}

f32 GolAnimatedEntity::getBlendRate() {
    return blendRate;
}

f32 GolAnimatedEntity::getBlend() {
    return blend;
}

s32 GolAnimatedEntity::getNextAnim() {
    s32 a = -1;
    if (flags & 0x120000) {
        a = blendAnim;
    }
    return a;
}

u16 GolAnimatedEntity::getCurrentAnim() {
    return (flags & 0x20000) ? blendAnim : animIndex;
}

u16 GolAnimatedEntity::getAnim() {
    return animIndex;
}

// Queues animation `anim` to start when the current one ends.
void GolAnimatedEntity::queueAnim(u16 anim, s32 loop) {
    blendAnim = anim;
    flags = (flags & ~0x4E0000) | 0x100000;
    if (loop) {
        flags |= 0x400000;
    }
}

void GolAnimatedEntity::func_80020234() {
    flags &= ~0x200000;
}

void GolAnimatedEntity::func_8002024C() {
    flags |= 0x200000;
}

void GolAnimatedEntity::clearLoop() {
    flags &= ~0x40000;
}

void GolAnimatedEntity::setLoop() {
    flags |= 0x40000;
}

void GolAnimatedEntity::stopPlaying() {
    flags &= ~0x10000;
}

void GolAnimatedEntity::startPlaying() {
    flags |= 0x10000;
}

s32 GolAnimatedEntity::isCurrentLooping() {
    if (!(flags & 0x20000)) {
        return flags & 0x40000;
    }
    return flags & 0x400000;
}

s32 GolAnimatedEntity::isNextLooping() {
    return flags & 0x400000;
}

s32 GolAnimatedEntity::isLooping() {
    return flags & 0x40000;
}

s32 GolAnimatedEntity::isLoopSet() {
    return flags & 0x40000;
}

s32 GolAnimatedEntity::isBlending() {
    return flags & 0x20000;
}

s32 GolAnimatedEntity::isPlaying() {
    return flags & 0x10000;
}

void GolAnimatedEntity::setBlendFrame(f32 frame) {
    clearPosedFrames();
    blendTime = frame * blendSpeed;
}

void GolAnimatedEntity::setBlendTime(f32 t) {
    clearPosedFrames();
    blendTime = t;
}

void GolAnimatedEntity::setFrameIndex(f32 frame) {
    clearPosedFrames();
    time = frame * speed;
}

void GolAnimatedEntity::setTime(f32 t) {
    clearPosedFrames();
    time = t;
}
