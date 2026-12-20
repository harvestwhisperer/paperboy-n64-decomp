#include "common.h"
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

static inline s32 descFlag(ObjectDesc* desc, s32 bit) {
    return desc->flags & bit;
}

static inline void vec3_set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline s32 isEmptyName(const char* s) {
    return s[0] == '\0';
}

// Loads the resources `parts` asks for (bits 0-15, the same bits in flags), named by the
// description's names[variant].name[part] (else its own name), and makes the entity.
s32 TrackObj::load(ObjectDesc* desc, s32 variant, s32 part, s32 parts) {
    TrackObjManager* mgr = gTrackObjManager;
    char name[8];
    Vec3f pos;
    Vec3f dir;
    Vec3f up;
    Vec3f up2;

    if (desc != NULL) {
        Name8_ToBaseName(name, desc->names[(u8)variant].name[(u8)part]);
        if (isEmptyName(name)) {
            Name8_ToBaseName(name, desc);
        }
    }
    flags = parts;
    if (parts & TRACKRES_TEXTURES) {
        setTextures(mgr->acquireTextures(name));
    }
    if (parts & TRACKRES_MATERIALS) {
        setMaterials(mgr->acquireMaterials(name));
    }
    if (parts & TRACKRES_SKELETON) {
        if (desc->flags & OBJDESC_HAS_BBB) {
            setSkeleton(mgr->acquireSkeleton(name, &bbb));
        } else {
            bbb = NULL;
            setSkeleton(mgr->acquireSkeleton(name, NULL));
        }
    }
    if (parts & TRACKRES_ANIMS) {
        if (flags & TRACKRES_VARIANT0_ANIMS) {
            setAnims(mgr->acquireAnims(desc->names[0].name[(u8)part], descFlag(desc, OBJDESC_FULL_SIZE)));
        } else {
            setAnims(mgr->acquireAnims(name, desc->flags & OBJDESC_FULL_SIZE));
        }
    }
    if (parts & TRACKRES_BSP_TREE) {
        setBspTree(mgr->acquireBspTree(name));
    }
    if (parts & TRACKRES_MODEL) {
        setModel(mgr->acquireModel(name, desc->ownModel));
    }
    if ((parts & TRACKRES_MATERIAL_TABLE) && model != NULL) {
        setMaterialTable(mgr->makeMaterialTable());
    }
    if (parts & TRACKRES_BOUNDING_VOLUME) {
        setBoundingVolume(mgr->acquireBoundingVolume(name));
    }
    if (parts & TRACKRES_BILLBOARD) {
        setBillboard(mgr->makeBillboard(name));
    }
    if (parts & TRACKRES_PARTICLES) {
        setParticles(mgr->makeParticles());
    }
    if (parts & TRACKRES_TRAIL) {
        setTrail(mgr->makeTrail());
    }
    if (parts & TRACKRES_BOUNDED) {
        setBounded(mgr->makeBounded());
        pos.x = 0;
        pos.y = 0;
        pos.z = 0;
        dir.x = 1.0f;
        dir.y = 0;
        dir.z = 0;
        vec3_set(&up, 0.0f, 0.0f, 1.0f);
        bounded->setPosition(&pos);
        bounded->setOrientation(&dir, &up);
    }
    if ((parts & TRACKRES_ENTITY) && model != NULL) {
        if (skeleton != NULL && anims != NULL) {
            setAnimEntity(mgr->makeAnimEntity());
            entity = (GolModelEntity*)animEntity;
        } else if (bspTree != NULL) {
            setBspEntity(mgr->makeBspEntity());
            entity = bspEntity;
        } else {
            setEntity(mgr->makeEntity(desc->flags & OBJDESC_FULL_SIZE));
        }
        if (entity != NULL) {
            pos.x = 0;
            pos.y = 0;
            pos.z = 0;
            dir.x = 1.0f;
            dir.y = 0;
            dir.z = 0;
            vec3_set(&up2, 0.0f, 0.0f, 1.0f);
            entity->setPosition(&pos);
            entity->setOrientation(&dir, &up2);
            entity->overrideModels[0] = (GolModelBase*)materialTable;
        }
    }
    flags |= TRACKOBJ_RADIUS_STALE;
    return 0;
}

// Releases what load made.
void TrackObj::unload(ObjectDesc* desc, s32 variant, s32 part) {
    TrackObjManager* mgr = gTrackObjManager;
    char name[8];

    if (desc != NULL) {
        Name8_ToBaseName(name, desc->names[(u8)variant].name[(u8)part]);
    }
    if (flags & TRACKRES_TEXTURES) {
        mgr->releaseTextures(name, textures);
    }
    if (flags & TRACKRES_MATERIALS) {
        mgr->releaseMaterials(name, materials);
    }
    if (flags & TRACKRES_SKELETON) {
        mgr->releaseSkeleton(name, skeleton, &bbb);
    }
    if (flags & TRACKRES_ANIMS) {
        if (flags & TRACKRES_VARIANT0_ANIMS) {
            mgr->releaseAnims(desc->names[0].name[(u8)part], anims);
        } else {
            mgr->releaseAnims(name, anims);
        }
    }
    if (flags & TRACKRES_BSP_TREE) {
        mgr->releaseBspTree(name, bspTree);
    }
    if (flags & TRACKRES_MODEL) {
        mgr->releaseModel(name, desc->ownModel, model);
    }
    if (flags & TRACKRES_BILLBOARD) {
        mgr->deleteBillboard(billboard);
    }
    if (flags & TRACKRES_PARTICLES) {
        mgr->deleteParticles(particles);
    }
    if (flags & TRACKRES_TRAIL) {
        mgr->deleteTrail(trail);
    }
    if ((flags & TRACKRES_MATERIAL_TABLE) && model != NULL) {
        mgr->deleteMaterialTable(materialTable);
    }
    if (flags & TRACKRES_BOUNDING_VOLUME) {
        mgr->releaseBoundingVolume(name, boundingVolume);
    }
    if (flags & TRACKRES_BOUNDED) {
        mgr->deleteBounded(bounded);
    }
    if ((flags & TRACKRES_ENTITY) && model != NULL) {
        if (skeleton != NULL && anims != NULL) {
            mgr->deleteAnimEntity(animEntity);
        } else if (bspTree != NULL) {
            mgr->deleteBspEntity(bspEntity);
        } else {
            mgr->deleteEntity(entity);
        }
    }
    flags = 0;
}

// Whether `bits` of the object's flags are set.
static inline s32 TrackObj_is(TrackObj* obj, s32 bits) {
    return obj->flags & bits;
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
        if (TrackObj_is(this, TRACKOBJ_ANIM_CHANGED)) {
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

    if (TrackObj_is(this, TRACKOBJ_RADIUS_STALE)) {
        getExtents(&v);
        radius = vec3_length(&v);
        if (radius == 0.0f) {
            switch (flags & TRACKOBJ_KIND) {
                case TRACKOBJ_MODEL:
                case TRACKOBJ_ANIMATED:
                    radius = entity->getRadius();
                    break;
                case TRACKOBJ_BSP: {
                    Vec3f center;
                    model->getBounds(&center, &radius);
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

TrackObj::TrackObj() {
    flags = 0;
    textures = NULL;
    materials = NULL;
    model = NULL;
    materialTable = NULL;
    entity = NULL;
    animEntity = NULL;
    skeleton = NULL;
    anims = NULL;
    bspEntity = NULL;
    boundingVolume = NULL;
    bounded = NULL;
    bspTree = NULL;
    billboard = NULL;
    world = NULL;
    bbb = NULL;
    radius = 0;
    particles = NULL;
}

TrackObj::~TrackObj() {
}

void TrackObj::setTextures(N64TextureSet* p) {
    textures = p;
}

void TrackObj::setMaterials(N64MaterialSet* m) {
    materials = m;
}

void TrackObj::setModel(N64Model* m) {
    model = m;
}

void TrackObj::setMaterialTable(GolModelMaterialTable* t) {
    materialTable = t;
}

void TrackObj::setEntity(GolModelEntity* e) {
    entity = e;
    world = e;
    flags |= TRACKOBJ_MODEL;
}

void TrackObj::setAnimEntity(GolAnimatedEntity* e) {
    flags |= TRACKOBJ_ANIMATED;
    if (flags & TRACKOBJ_SKELETON) {
        flags ^= TRACKOBJ_SKELETON;
    }
    animEntity = e;
    world = e;
}

void TrackObj::setSkeleton(GolSkeletonBase* s) {
    if (!(flags & TRACKOBJ_ANIMATED)) {
        flags |= TRACKOBJ_SKELETON;
    }
    skeleton = s;
}

void TrackObj::setAnims(GolAnimationTable* a) {
    anims = a;
}

void TrackObj::setBspEntity(GolBspModelEntity* e) {
    bspEntity = e;
    world = e;
    flags |= TRACKOBJ_BSP;
}

void TrackObj::setBspTree(BspTree* p) {
    bspTree = p;
}

void TrackObj::setBillboard(GolBillboard* b) {
    billboard = b;
    flags |= TRACKOBJ_BILLBOARD;
}

void TrackObj::setParticles(ParticleSystem* p) {
    particles = p;
    flags |= TRACKOBJ_PARTICLES;
}

void TrackObj::setTrail(Trail* t) {
    trail = t;
    flags |= TRACKOBJ_TRAIL;
}

void TrackObj::setBoundingVolume(GolBoundingVolume* v) {
    boundingVolume = v;
}

void TrackObj::setBounded(GolBoundedEntity* e) {
    bounded = e;
    world = e;
    flags |= TRACKOBJ_BOUNDED;
}

s32 TrackObj::getKind() {
    return flags & TRACKOBJ_KIND;
}

// Plays animation `anim` (blending over 30 frames), or restarts it once it has ended.
void TrackObj::playAnim(s32 anim, s32 loop) {
    u16 cur;

    if (animEntity->flags & ENTITY_BLENDING) {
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

void TrackObj::setAnim(s32 anim) {
    animEntity->setAnim(anim);
}

void TrackObj::setAnimFrom(s32 anim, s32 startFrame) {
    animEntity->setAnimAt(anim, startFrame);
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

void TrackObj::getPos(Vec3f* out) {
    switch (getKind()) {
        case TRACKOBJ_ANIMATED:
            animEntity->getCenter(out);
            break;
        case TRACKOBJ_MODEL:
            entity->getCenter(out);
            break;
        case TRACKOBJ_BSP:
        case 0x200000:
        case TRACKOBJ_BOUNDED:
            world->getCenter(out);
            break;
    }
}

// The half extents of the box: the animation part's for an animated model, else the entity's, scaled.
void TrackObj::getExtents(Vec3f* out) {
    switch (getKind()) {
        case TRACKOBJ_ANIMATED: {
            anims->parts[animEntity->animIndex].getPos((f32*)out);
            vec3_scale(out, animEntity->scale * animEntity->models[0]->getScale());
            break;
        }
        case TRACKOBJ_MODEL:
        case TRACKOBJ_BSP: {
            entity->getTarget(out);
            vec3_scale(out, model->getScale());
            break;
        }
        default:
            out->z = 0.0f;
            out->y = 0.0f;
            out->x = 0.0f;
            break;
    }
}
