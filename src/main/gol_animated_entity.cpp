#include "common.h"
#include "types/gol_animated_entity.h"
#include "ultra_gu.h"
#include "src/main/gol_animated_entity.h"
#include "src/main/frustum.h"
#include "src/main/math.h"

void GolAnimatedEntity::setTime(f32 t) {
    clearPosedFrames();
    time = t;
}

void GolAnimatedEntity::setFrameIndex(f32 frame) {
    clearPosedFrames();
    time = frame * speed;
}

void GolAnimatedEntity::setBlendTime(f32 t) {
    clearPosedFrames();
    blendTime = t;
}

void GolAnimatedEntity::setBlendFrame(f32 frame) {
    clearPosedFrames();
    blendTime = frame * blendSpeed;
}

s32 GolAnimatedEntity::isPlaying() {
    return flags & ENTITY_PLAYING;
}

s32 GolAnimatedEntity::isBlending() {
    return flags & ENTITY_BLENDING;
}

s32 GolAnimatedEntity::isLoopSet() {
    return flags & ENTITY_LOOPING;
}

s32 GolAnimatedEntity::isLooping() {
    return flags & ENTITY_LOOPING;
}

s32 GolAnimatedEntity::isNextLooping() {
    return flags & ENTITY_NEXT_LOOPING;
}

s32 GolAnimatedEntity::isCurrentLooping() {
    if (!(flags & ENTITY_BLENDING)) {
        return flags & ENTITY_LOOPING;
    }
    return flags & ENTITY_NEXT_LOOPING;
}

void GolAnimatedEntity::startPlaying() {
    flags |= ENTITY_PLAYING;
}

void GolAnimatedEntity::stopPlaying() {
    flags &= ~ENTITY_PLAYING;
}

void GolAnimatedEntity::setLoop() {
    flags |= ENTITY_LOOPING;
}

void GolAnimatedEntity::clearLoop() {
    flags &= ~ENTITY_LOOPING;
}

void GolAnimatedEntity::func_8002024C() {
    flags |= ENTITY_200000;
}

void GolAnimatedEntity::func_80020234() {
    flags &= ~ENTITY_200000;
}

// Queues animation `anim` to start when the current one ends.
void GolAnimatedEntity::queueAnim(u16 anim, s32 loop) {
    blendAnim = anim;
    flags = (flags & ~(ENTITY_BLENDING | ENTITY_LOOPING | ENTITY_FINISHED | ENTITY_NEXT_LOOPING)) | ENTITY_QUEUED;
    if (loop) {
        flags |= ENTITY_NEXT_LOOPING;
    }
}

u16 GolAnimatedEntity::getAnim() {
    return animIndex;
}

u16 GolAnimatedEntity::getCurrentAnim() {
    return (flags & ENTITY_BLENDING) ? blendAnim : animIndex;
}

s32 GolAnimatedEntity::getNextAnim() {
    s32 a = -1;
    if (flags & (ENTITY_BLENDING | ENTITY_QUEUED)) {
        a = blendAnim;
    }
    return a;
}

f32 GolAnimatedEntity::getBlend() {
    return blend;
}

f32 GolAnimatedEntity::getBlendRate() {
    return blendRate;
}

void GolAnimatedEntity::setBlendRate(f32 v) {
    blendRate = v;
}

f32 GolAnimatedEntity::getSpeed() {
    return speed;
}

f32 GolAnimatedEntity::getCurrentSpeed() {
    return (flags & ENTITY_BLENDING) ? blendSpeed : speed;
}

void GolAnimatedEntity::setSpeed(f32 v) {
    speed = v;
}

void GolAnimatedEntity::setBlendSpeed(f32 v) {
    blendSpeed = v;
}

f32 GolAnimatedEntity::getTime() {
    return time;
}

f32 GolAnimatedEntity::getCurrentTime() {
    return (flags & ENTITY_BLENDING) ? blendTime : time;
}

f32 GolAnimatedEntity::getFrame() {
    return time / speed;
}

f32 GolAnimatedEntity::getCurrentFrame() {
    return (flags & ENTITY_BLENDING) ? blendTime / blendSpeed : time / speed;
}

s32 GolAnimatedEntity::hasWrapped() {
    return flags & ENTITY_WRAPPED;
}

GolSkeletonBase* GolAnimatedEntity::getSkeleton(s32 index) {
    return skeleton[index];
}

GolAnimationTable* GolAnimatedEntity::getAnimTable(s32 index) {
    return animSet[index];
}

GolAnimatedEntity::GolAnimatedEntity() {
    resetAnim();
}

void GolAnimatedEntity::setupWithModel(GolModelBase* model, N64Skeleton* skel, GolAnimationTable* set, f32 radius) {
    GolModelEntity::setModel(model, radius);
    skeleton[0] = skel;
    animSet[0] = set;
}

void GolAnimatedEntity::setup(N64Skeleton* skel, GolAnimationTable* set, f32 radius) {
    lodDist2[0] = radius;
    halfExtent = 0.0f;
    scrollS = 0;
    scrollT = 0;
    scrollSpeedS = 0;
    scrollSpeedT = 0;
    skeleton[0] = skel;
    animSet[0] = set;
    scale = 1.0f;
    flags |= ENTITY_HAS_MODEL;
}

void GolAnimatedEntity::reset() {
    GolModelEntity::reset();
    resetAnim();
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

void GolAnimatedEntity::clearPosedFrames() {
    for (u32 i = 0; i < N_ANIM_SLOTS; i++) {
        posedFrame[i] = -1;
    }
}

void GolAnimatedEntity::attachModelSkeleton(GolModelBase* model, N64Skeleton* skel, GolAnimationTable* set, f32 radius) {
    s32 i;
    for (i = 0; i < N_ANIM_SLOTS - 1; i++) {
        if (skeleton[i] == NULL) {
            break;
        }
    }
    models[i] = model;
    skeleton[i] = skel;
    posedFrame[i] = -1;
    animSet[i] = set;
    lodDist2[i] = radius;
}

void GolAnimatedEntity::attachSkeleton(N64Skeleton* skel, GolAnimationTable* set, f32 radius) {
    s32 i;
    for (i = 0; i < N_ANIM_SLOTS - 1; i++) {
        if (skeleton[i] == NULL) {
            break;
        }
    }
    skeleton[i] = skel;
    posedFrame[i] = -1;
    animSet[i] = set;
    lodDist2[i] = radius;
}

void GolAnimatedEntity::setAnim(s32 anim) {
    setAnimAt(anim, 0);
}

void GolAnimatedEntity::setAnimAt(s32 anim, s32 startFrame) {
    clearPosedFrames();
    animIndex = anim;
    halfExtent = -1.0f;
    animSet[0]->parts[animIndex].getPos((f32*)&target);
    flags = (flags & ~(ENTITY_BLENDING | ENTITY_LOOPING | ENTITY_FINISHED | ENTITY_QUEUED |
                       ENTITY_NEXT_LOOPING)) | ENTITY_LOOPING;
    speed = animSet[0]->parts[animIndex].speed;
    if (startFrame != 0) {
        time = (f32)startFrame * speed;
    } else {
        time = 0.0f;
    }
    animVel = animSet[0]->parts[animIndex].vel;
    vel = animVel;
}

void GolAnimatedEntity::testFrustum(FrustumData* frustum, GolWorldEntity_FrustumResult* result) {
    Vec3f* point = &frustum->far.eye;
    Vec3f pos;

    getCenter(&pos);
    u32 i = 0;
    if (lodDist2[0] != 1e37f) {
        Vec3f* p = &pos;
        f32 dx = point->x - p->x;
        f32 dy = point->y - p->y;
        f32 dz = point->z - p->z;
        f32 distSq = dx * dx + dy * dy + dz * dz;
        while (lodDist2[0] < distSq) {
            i++;
            if (i >= N_ANIM_SLOTS) {
                result->result = FRUSTUM_OUTSIDE;
                return;
            }
        }
    }
    result->lod = i;
    if (models[i] == NULL) {
        result->result = FRUSTUM_OUTSIDE;
        return;
    }
    if (i != 0) {
        updateBounds(i);
        getCenter(&pos);
    }
    result->result = Frustum_TestSphere(frustum, &pos, getRadius());
}

// Whether a non-looping animation has reached its last frame.
s32 GolAnimatedEntity::isFinished() {
    s32 done = 0;
    if ((flags & ENTITY_FINISHED) ||
        (!(flags & ENTITY_LOOPING) && (f32)(animSet[0]->parts[animIndex].frames - 1) <= time)) {
        done = 1;
    }
    return done;
}

void GolAnimatedEntity::getOffsetAt(s32 index, s32 part, s32 anim, s32 frame, Vec3f* outPos) {
    GolAnimationTable* set = animSet[index];
    CmbModelPartData* a = &set->parts[anim];
    set->trackData.sampleOffset(outPos, &set->tracks[a->trackBase + part], (f32)frame * speed, a->frames);
}

void GolAnimatedEntity::getRotationAt(s32 index, s32 part, s32 anim, s32 frame, f32* outRot) {
    GolAnimationTable* set = animSet[index];
    CmbModelPartData* a = &set->parts[anim];
    set->trackData.sampleRotation(outRot, &set->tracks[a->trackBase + part], (f32)frame * speed, a->frames);
}

void GolAnimatedEntity::getEndOffset(s32 index, s32 part, s32 anim, Vec3f* outPos) {
    GolAnimationTable* set = animSet[index];
    set->trackData.sampleOffset(outPos, &set->tracks[set->parts[anim].trackBase + part], (f32)set->getLastFrame(anim), set->parts[anim].frames);
}

void GolAnimatedEntity::getEndRotation(s32 index, s32 part, s32 anim, f32* outRot) {
    GolAnimationTable* set = animSet[index];
    set->trackData.sampleRotation(outRot, &set->tracks[set->parts[anim].trackBase + part], (f32)set->getLastFrame(anim), set->parts[anim].frames);
}

// Poses skeleton `index` from the current animation (blended with the second one when
// flags & ENTITY_BLENDING), once per skeleton frame.
void GolAnimatedEntity::poseSkeleton(s32 index) {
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
    s32 hasRot;

    if (!(this->flags & ENTITY_PLAYING) || this->animIndex >= (u32)this->animSet[index]->numParts) {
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
    if (this->flags & ENTITY_LOOPING) {
        frames = a->loopFrames;
        t = a->wrapValue(this->time);
    } else {
        frames = a->frames;
        t = this->time;
    }
    if (this->flags & ENTITY_BLENDING) {
        GolAnimationTable* set = this->animSet[index];
        if (this->blendAnim < (u32)set->numParts) {
            CmbModelPartData* b = set->getAnim(this->blendAnim);
            blendBase = b->trackBase;
            if (this->flags & ENTITY_NEXT_LOOPING) {
                blendFrames = b->loopFrames;
                blendT = b->wrapValue(this->blendTime);
            } else {
                blendFrames = b->frames;
                blendT = this->blendTime;
            }
        }
    }
    for (u32 p = 0; p < skel->count; p++) {
        s32 hasBlendRot = 0;
        s32 hasBlendPos = 0;
        blendPos.x = 0.0f;
        blendPos.y = 0.0f;
        blendPos.z = 0.0f;
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        GolTransformBase* part = skel->getTransform(p);
        CmbModelPartTrack* track = &this->animSet[index]->tracks[base + p];
        s32 hasPos = td->sampleOffset(&pos, track, t, frames);
        hasRot = td->sampleRotation(rot, track, t, frames);
        if (this->flags & ENTITY_BLENDING) {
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

// Starts animation `anim`: at once (blendFrames 0, from startTime), or blended in over
// blendFrames frames.
void GolAnimatedEntity::playAnim(s32 anim, s32 blendFrames, f32 startTime, s32 a4, s32 a5, s32 loop) {
    clearPosedFrames();
    if (blendFrames == 0) {
        setAnimAt(anim, startTime == 0.0f ? 0 : (s32)(startTime / animSet[0]->parts[animIndex].speed));
        if (!loop) {
            flags &= ~ENTITY_LOOPING;
        }
    } else {
        u16 cur;
        if (flags & ENTITY_BLENDING) {
            cur = blendAnim;
        } else {
            cur = animIndex;
        }
        if (anim != cur) {
            if (flags & ENTITY_BLENDING) {
                speed = blendSpeed;
                time = blendTime;
                animIndex = blendAnim;
                halfExtent = -1.0f;
                animVel = blendVel;
                vel = blendVel;
                if (flags & ENTITY_NEXT_LOOPING) {
                    flags |= ENTITY_LOOPING;
                } else {
                    flags &= ~ENTITY_LOOPING;
                }
            }
            blendAnim = anim;
            flags = (flags & ~(ENTITY_FINISHED | ENTITY_QUEUED | ENTITY_NEXT_LOOPING)) | ENTITY_BLENDING;
            if (loop) {
                flags |= ENTITY_NEXT_LOOPING;
            }
            blendSpeed = animSet[0]->parts[blendAnim].speed;
            blendTime = startTime;
            blend = 0.0f;
            blendRate = 1.0f / (f32)blendFrames;
            animAdvances = a4;
            blendAdvances = a5;
            if (animAdvances == 0) {
                animVel.x = 0.0f;
                animVel.y = 0.0f;
                animVel.z = 0.0f;
            }
            blendVel = animSet[0]->parts[blendAnim].vel;
        }
    }
}

// Advances the animation (and the blend) by dt frames.
void GolAnimatedEntity::update(s32 dt) {
    flags &= ~ENTITY_WRAPPED;
    if (flags & ENTITY_PLAYING) {
        clearPosedFrames();
        if (flags & ENTITY_BLENDING) {
            f32 fdt = (f32)dt;
            f32 b = blend + fdt * blendRate;
            halfExtent = -1.0f;
            blend = b;
            if (b >= 1.0f) {
                flags &= ~(ENTITY_BLENDING | ENTITY_LOOPING | ENTITY_QUEUED);
                speed = blendSpeed;
                time = blendTime;
                animIndex = blendAnim;
                animVel = blendVel;
                vel = blendVel;
                dt -= (s32)((blend - 1.0f) / blendRate);
                if (flags & ENTITY_NEXT_LOOPING) {
                    flags |= ENTITY_LOOPING;
                }
            } else {
                if (animAdvances != 0) {
                    f32 t = time + fdt * speed;
                    time = t;
                    f32 end = (f32)(animSet[0]->parts[animIndex].frames - 1);
                    if (end < t) {
                        if (flags & ENTITY_LOOPING) {
                            end = animSet[0]->parts[animIndex].wrapValue(t);
                        }
                        time = end;
                    }
                }
                if (blendAdvances != 0) {
                    f32 t = blendTime + (f32)dt * blendSpeed;
                    blendTime = t;
                    f32 end = (f32)(animSet[0]->parts[blendAnim].frames - 1);
                    if (end < t) {
                        if (flags & ENTITY_NEXT_LOOPING) {
                            end = animSet[0]->parts[blendAnim].wrapValue(t);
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
        if (!(flags & ENTITY_BLENDING)) {
            f32 t = time + (f32)dt * speed;
            time = t;
            f32 end = (f32)(animSet[0]->parts[animIndex].frames - 1);
            if (end <= t) {
                if (flags & ENTITY_LOOPING) {
                    f32 w = animSet[0]->parts[animIndex].wrapValue(t);
                    if (w < time) {
                        flags |= ENTITY_WRAPPED;
                    }
                    time = w;
                } else {
                    if (flags & ENTITY_QUEUED) {
                        setAnim(blendAnim);
                    } else {
                        time = end;
                    }
                    flags |= ENTITY_FINISHED;
                }
            }
        }
    }
    GolModelEntity::update(dt);
}

// Bounding sphere of slot `index`: the animation's (both animations' when blending) or the
// model's, scaled.
void GolAnimatedEntity::updateBounds(s32 index) {
    GolModelBase* m = models[index];
    if (m == NULL) {
        setHalfExtent(0.0f);
        return;
    }
    Vec3f c;
    Vec3f c2;
    f32 radius;
    f32 radius2;
    f32 s;
    if (flags & ENTITY_PLAYING) {
        animSet[index]->getBounds(animIndex, &c, &radius);
        if (flags & ENTITY_BLENDING) {
            animSet[index]->getBounds(blendAnim, &c2, &radius2);
            c.x = (c.x + c2.x) * 0.5f;
            c.y = (c.y + c2.y) * 0.5f;
            c.z = (c.z + c2.z) * 0.5f;
            if (radius < radius2) {
                radius = radius2;
            }
            f32 dx = c.x - c2.x;
            f32 dy = c.y - c2.y;
            f32 dz = c.z - c2.z;
            radius += sqrtf(dx * dx + dy * dy + dz * dz);
        }
        s = scale * models[index]->getScale();
    } else {
        c = m->boundCenter;
        s = scale;
        radius = m->boundRadius;
    }
    Vec3f* p = &c;
    p->x *= s;
    p->y *= s;
    p->z *= s;
    localToWorld(p, &c2);
    setPos(&c2);
    setHalfExtent(radius * s);
}
