#include "common.h"
#include "types/anim_world_object.h"
#include "types/game_object_manager.h"
#include "types/odb_file.h"
#include "types/track_obj.h"
#include "types/track_obj_manager.h"
#include "types/gol_animated_entity.h"
#include "types/gol_stream.h"
#include "types/render/gol_render_device.h"
#include "types/game.h"
#include "types/app.h"
#include "src/main/pak_note_name.h"
#include "src/main/name_utils.h"
#include "src/seg2/track_obj_manager.h"
#include "src/seg2/game_object_manager.h"
#include "src/seg2/player.h"
#include "ids/objects.h"

// Loads the variant's two parts: an animated track object each (a part named like an earlier
// one is left out) and, when there is one, the part's object database.
s32 AnimWorldObject::load(ObjectDesc* desc, u8 variant, s32 binary) {
    char path[24];
    s32 part;
    TrackObjManager* mgr;
    GameObjectManager* odbMgr;
    s32 parts;

    WorldObject::load(desc, variant, binary);
    mgr = gTrackObjManager;
    parts = (desc->objectClass == OBJCLASS_PLAYER) << 13;
    this->variant = variant;
    cur = 0;
    odbMgr = gGameObjectManager;
    for (part = 0; part < 2; part++) {
        if (*(char*)((u32)desc->names[this->variant].name + part * 8) != 0) { // names[variant].name[part][0]
            s32 other = part - 1;
            s32 unique = TRUE;
            while (other > 0) {
                if (!unique) {
                    break;
                }
                if (Name8_ICompare(desc->names[this->variant].name[part], desc->names[this->variant].name[other]) == 0) {
                    unique = FALSE;
                }
                other--;
            }
            if (unique) {
                if (!(desc->flags & OBJDESC_NO_TEXTURES)) {
                    parts |= TRACKRES_MATERIALS | TRACKRES_TEXTURES;
                }
                parts |= TRACKRES_MODEL | TRACKRES_ENTITY | TRACKRES_SKELETON | TRACKRES_ANIMS;
                objs[part] = mgr->makeTrackObj(desc, this->variant, part, parts, binary);
                objs[part]->animEntity->flags |= ENTITY_PLAYING;
                objs[part]->animEntity->setAnim(0);
            } else {
                objs[part] = NULL;
            }
            Name8_MakeFileName(path, desc->names[this->variant].name[part], "ODB");
            if (GolStream::findFile(path) != IOERR_NOT_FOUND) {
                odbs[part] = odbMgr->getOdb(desc->names[this->variant].name[part]);
                datas[part] = odbs[part]->animStates;
            }
        }
    }
    obj = objs[cur];
    data = datas[cur];
    return 0;
}

TokenList* AnimWorldObject::getPartData() {
    return data;
}

s32 AnimWorldObject::isAnimated() {
    return 1;
}

s32 AnimWorldObject::isPlayer() {
    return 0;
}

AnimWorldObject::AnimWorldObject() {
    s32 i;

    data = NULL;
    i = 0;
    do {
        datas[i] = NULL;
        odbs[i] = NULL;
        i++;
    } while (i < 2);
}

AnimWorldObject::~AnimWorldObject() {
}

void AnimWorldObject::release() {
    TrackObjManager* mgr = gTrackObjManager;
    GameObjectManager* odbMgr = gGameObjectManager;
    s32 part = 0;

    do {
        if (objs[part] != NULL) {
            mgr->deleteTrackObj(objs[part], desc, variant, part);
            objs[part] = NULL;
        }
        datas[part] = NULL;
        if (odbs[part] != NULL) {
            odbMgr->releaseOdb(odbs[part]);
        }
        part++;
    } while (part < 2);
    obj = NULL;
    data = NULL;
    WorldObject::release();
}

s32 AnimWorldObject::update(s32 steps) {
    obj->update(steps);
    return obj->animEntity->isFinished() ? 1 : ((obj->animEntity->flags & ENTITY_WRAPPED) != 0) * 2;
}

s32 AnimWorldObject::draw() {
    gGameContextPtr->app->renderDevice->drawModel(obj->animEntity);
    return 0;
}

void AnimWorldObject::showPart(s32 index) {
    WorldObject::showPart(index);
    if (datas[index] != NULL) {
        data = datas[index];
    }
    if (obj->animEntity != NULL) {
        obj->animEntity->flags |= ENTITY_PLAYING;
        obj->animEntity->setAnim(0);
    }
}
