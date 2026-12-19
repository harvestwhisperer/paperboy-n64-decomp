#include "common.h"
#pragma implementation "track_obj.h"
#include "types/gol_bsp_model_entity.h"
#include "types/track_obj.h"
#include "types/track_obj_manager.h"
#include "types/gol_animated_entity.h"
#include "types/n64_model.h"
#include "types/gol_bounded_entity.h"
#include "types/render/gol_render_device.h"
#include "src/main/name_utils.h"
#include "src/main/math.h"
#include "src/seg2/track_obj_manager.h"

// Loads the resources `parts` asks for (bits 0-15, the same bits in flags), named by the
// description's names[variant].name[part] (else its own name), and makes the entity.
#ifdef NON_MATCHING
s32 TrackObj::load(ObjectDesc* desc, s32 variant, s32 part, s32 parts) {  // differs: saved registers assigned in another order
    TrackObjManager* mgr = gTrackObjManager;
    char name[8];
    Vec3f pos;
    Vec3f dir;
    Vec3f up;
    Vec3f up2;

    if (desc != NULL) {
        Name8_ToBaseName(name, desc->names[(u8)variant].name[(u8)part]);
        if (name[0] == '\0') {
            Name8_ToBaseName(name, desc);
        }
    }
    flags = parts;
    if (parts & 4) {
        setTextures(mgr->acquireTextures(name));
    }
    if (parts & 2) {
        setMaterials(mgr->acquireMaterials(name));
    }
    if (parts & 0x10) {
        if (desc->flags & 0x400) {
            setSkeleton(mgr->acquireSkeleton(name, &bbb));
        } else {
            bbb = NULL;
            setSkeleton(mgr->acquireSkeleton(name, NULL));
        }
    }
    if (parts & 0x20) {
        if (flags & 0x2000) {
            setAnims(mgr->acquireAnims(desc->names[0].name[(u8)part], desc->flags & 0x8000));
        } else {
            setAnims(mgr->acquireAnims(name, desc->flags & 0x8000));
        }
    }
    if (parts & 0x40) {
        setBdb(mgr->acquireBdb(name));
    }
    if (parts & 1) {
        setModel(mgr->acquireModel(name, desc->unk20));
    }
    if ((parts & 0x80) && model != NULL) {
        setMaterialTable(mgr->makeMaterialTable());
    }
    if (parts & 0x200) {
        setBoundingVolume(mgr->acquireBoundingVolume(name));
    }
    if (parts & 0x100) {
        setBillboard(mgr->makeBillboard(name));
    }
    if (parts & 0x800) {
        setParticles(mgr->makeParticles());
    }
    if (parts & 0x1000) {
        setTrail(mgr->makeTrail());
    }
    if (parts & 0x400) {
        setBounded(mgr->makeBounded());
        pos.x = 0;
        pos.y = 0;
        pos.z = 0;
        dir.x = 1.0f;
        dir.y = 0;
        dir.z = 0;
        up.x = 0;
        up.y = 0;
        up.z = 1.0f;
        bounded->setPosition(&pos);
        bounded->setOrientation(&dir, &up);
    }
    if ((parts & 8) && model != NULL) {
        if (skeleton != NULL && anims != NULL) {
            setAnimEntity(mgr->makeAnimEntity());
            entity = (GolModelEntity*)animEntity;
        } else if (unk30 != NULL) {
            setCulledEntity(mgr->makeCulledEntity());
            entity = unk24;
        } else {
            setEntity(mgr->makeEntity(desc->flags & 0x8000));
        }
        if (entity != NULL) {
            pos.x = 0;
            pos.y = 0;
            pos.z = 0;
            dir.x = 1.0f;
            dir.y = 0;
            dir.z = 0;
            up2.x = 0;
            up2.y = 0;
            up2.z = 1.0f;
            entity->setPosition(&pos);
            entity->setOrientation(&dir, &up2);
            entity->overrideAnim[0] = (GolModelBase*)materialTable;
        }
    }
    flags |= TRACKOBJ_RADIUS_STALE;
    return 0;
}
#else
INCLUDE_ASM("src/seg2/track_obj", load__8TrackObjP10ObjectDesclll);

INCLUDE_RODATA("src/seg2/track_obj", D_800B4614);

#endif

// Releases what load made.
void TrackObj::unload(ObjectDesc* desc, s32 variant, s32 part) {
    TrackObjManager* mgr = gTrackObjManager;
    char name[8];

    if (desc != NULL) {
        Name8_ToBaseName(name, desc->names[(u8)variant].name[(u8)part]);
    }
    if (flags & 4) {
        mgr->releaseTextures(name, textures);
    }
    if (flags & 2) {
        mgr->releaseMaterials(name, materials);
    }
    if (flags & 0x10) {
        mgr->releaseSkeleton(name, skeleton, &bbb);
    }
    if (flags & 0x20) {
        if (flags & 0x2000) {
            mgr->releaseAnims(desc->names[0].name[(u8)part], anims);
        } else {
            mgr->releaseAnims(name, anims);
        }
    }
    if (flags & 0x40) {
        mgr->releaseBdb(name, unk30);
    }
    if (flags & 1) {
        mgr->releaseModel(name, desc->unk20, model);
    }
    if (flags & 0x100) {
        mgr->deleteBillboard(billboard);
    }
    if (flags & 0x800) {
        mgr->deleteParticles(unk3C);
    }
    if (flags & 0x1000) {
        mgr->deleteTrail(unk3C);
    }
    if ((flags & 0x80) && model != NULL) {
        mgr->deleteMaterialTable(materialTable);
    }
    if (flags & 0x200) {
        mgr->releaseBoundingVolume(name, boundingVolume);
    }
    if (flags & 0x400) {
        mgr->deleteBounded(bounded);
    }
    if ((flags & 8) && model != NULL) {
        if (skeleton != NULL && anims != NULL) {
            mgr->deleteAnimEntity(animEntity);
        } else if (unk30 != NULL) {
            mgr->deleteCulledEntity(unk24);
        } else {
            mgr->deleteEntity(entity);
        }
    }
    flags = 0;
}

// Advances the animated model by `steps` frames, keeping its place and orientation.
void TrackObj::update(s32 steps) {
    Vec3f pos;
    Vec3f dir;
    Vec3f up;

    if (animEntity != NULL) {
        animEntity->getPosition(&pos);
        animEntity->getAxes(&dir, &up);
        animEntity->update(steps);
        animEntity->setPosition(&pos);
        animEntity->setOrientation(&dir, &up);
        if (flags & TRACKOBJ_ANIM_CHANGED) {
            flags = (flags & ~TRACKOBJ_ANIM_CHANGED) | TRACKOBJ_RADIUS_STALE;
        }
    }
}

static inline f32 vec3_length(Vec3f* v) {
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

// The bounding radius (the half extents' length), recomputed when stale.
f32 TrackObj::getRadius() {
    Vec3f v;

    if (flags & TRACKOBJ_RADIUS_STALE) {
        getExtents(&v);
        radius = vec3_length(&v);
        if (radius == 0.0f) {
            switch (flags & TRACKOBJ_KIND) {
                case TRACKOBJ_MODEL:
                case TRACKOBJ_ANIMATED:
                    radius = entity->getRadius();
                    break;
                case TRACKOBJ_UNK24: {
                    GolModelBase* m = model;
                    Vec3f center = m->boundCenter;
                    radius = m->boundRadius;
                }
                default:
                    radius = 0.0f;
                    break;
            }
        }
        flags &= ~TRACKOBJ_RADIUS_STALE;
    }
    return radius;
}

static inline void vec3_scale(Vec3f* v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

inline TrackObj::TrackObj() {
    flags = 0;
    textures = NULL;
    materials = NULL;
    model = NULL;
    materialTable = NULL;
    entity = NULL;
    animEntity = NULL;
    skeleton = NULL;
    anims = NULL;
    unk24 = NULL;
    boundingVolume = NULL;
    bounded = NULL;
    unk30 = NULL;
    billboard = NULL;
    world = NULL;
    bbb = NULL;
    radius = 0;
    unk3C = NULL;
}

inline TrackObj::~TrackObj() {
}

inline void TrackObj::setTextures(N64TextureSet* p) {
    textures = p;
}

inline void TrackObj::setMaterials(N64MaterialSet* m) {
    materials = m;
}

inline void TrackObj::setModel(N64Model* m) {
    model = m;
}

inline void TrackObj::setMaterialTable(GolModelMaterialTable* t) {
    materialTable = t;
}

inline void TrackObj::setEntity(GolModelEntity* e) {
    entity = e;
    world = e;
    flags |= TRACKOBJ_MODEL;
}

inline void TrackObj::setAnimEntity(GolAnimatedEntity* e) {
    flags |= TRACKOBJ_ANIMATED;
    if (flags & TRACKOBJ_SKELETON) {
        flags ^= TRACKOBJ_SKELETON;
    }
    animEntity = e;
    world = e;
}

inline void TrackObj::setSkeleton(GolSkeletonBase* s) {
    if (!(flags & TRACKOBJ_ANIMATED)) {
        flags |= TRACKOBJ_SKELETON;
    }
    skeleton = s;
}

inline void TrackObj::setAnims(GolAnimationTable* a) {
    anims = a;
}

inline void TrackObj::setCulledEntity(GolBspModelEntity* e) {
    unk24 = e;
    world = e;
    flags |= TRACKOBJ_UNK24;
}

inline void TrackObj::setBdb(BspTree* p) {
    unk30 = p;
}

inline void TrackObj::setBillboard(GolBillboard* b) {
    billboard = b;
    flags |= 0x80000;
}

inline void TrackObj::setParticles(void* p) {
    unk3C = p;
    flags |= 0x800000;
}

inline void TrackObj::setTrail(void* p) {
    unk3C = p;
    flags |= 0x1000000;
}

inline void TrackObj::setBoundingVolume(GolBoundingVolume* v) {
    boundingVolume = v;
}

inline void TrackObj::setBounded(GolBoundedEntity* e) {
    bounded = e;
    world = e;
    flags |= TRACKOBJ_BOUNDED;
}

inline s32 TrackObj::getKind() {
    return flags & TRACKOBJ_KIND;
}

// The half extents of the box: the animation part's for an animated model, else the entity's, scaled.
#ifdef NON_MATCHING
void TrackObj::getExtents(Vec3f* out) {  // differs: the two scaling tails are cross-jumped into one
    switch (getKind()) {
        case TRACKOBJ_ANIMATED: {
            anims->parts[animEntity->animIndex].getPos((f32*)out);
            vec3_scale(out, animEntity->scale * animEntity->anim[0]->scale);
            break;
        }
        case TRACKOBJ_MODEL:
        case TRACKOBJ_UNK24: {
            entity->getTarget(out);
            f32 s = model->scale;
            out->x *= s;
            out->y *= s;
            out->z *= s;
            break;
        }
        default:
            out->z = 0.0f;
            out->y = 0.0f;
            out->x = 0.0f;
            break;
    }
}
#else
INCLUDE_ASM("src/seg2/track_obj", getExtents__8TrackObjP5Vec3f);
#endif

void TrackObj::getPos(Vec3f* out) {
    switch (getKind()) {
        case TRACKOBJ_ANIMATED:
            animEntity->getCenter(out);
            break;
        case TRACKOBJ_MODEL:
            entity->getCenter(out);
            break;
        case TRACKOBJ_UNK24:
        case 0x200000:
        case TRACKOBJ_BOUNDED:
            world->getCenter(out);
            break;
    }
}

void TrackObj::getSkeletonPos(Vec3f* out) {
    switch (getKind()) {
        case TRACKOBJ_SKELETON:
        case TRACKOBJ_ANIMATED:
            skeleton->getTransform(0)->getPosition((f32*)out);
            break;
        case TRACKOBJ_MODEL:
            out->x = 0;
            out->y = 0;
            out->z = 0;
            break;
    }
}

void TrackObj::getRotation(Mat3f* out) {
    f32 quat[4];

    switch (getKind()) {
        case TRACKOBJ_SKELETON:
        case TRACKOBJ_ANIMATED:
            skeleton->getTransform(0)->getRotation(quat);
            quat_to_mat3(quat, (f32*)out);
            break;
        case TRACKOBJ_MODEL:
            entity->getRotation(out);
            break;
    }
}

void TrackObj::setAnimFrom(s32 anim, s32 startFrame) {
    animEntity->setAnimAt(anim, startFrame);
}

void TrackObj::setAnim(s32 anim) {
    animEntity->setAnim(anim);
}

// Plays animation `anim` (blending over 30 frames), or restarts it once it has ended.
void TrackObj::playAnim(s32 anim, s32 loop) {
    u16 cur;

    if (animEntity->flags & 0x20000) {
        cur = animEntity->blendAnim;
    } else {
        cur = animEntity->animIndex;
    }
    if (anim == cur) {
        if (animEntity->isFinished()) {
            animEntity->setAnim(anim);
        }
    } else {
        animEntity->playAnim(anim, 30, 0.0f, 1, 0, loop);
        flags |= TRACKOBJ_ANIM_CHANGED;
    }
}

