#include "common.h"
#include "types/movie_model_event.h"
#include "types/gol_movie_set.h"
#include "types/material_anim.h"
#include "types/material_anim_track.h"
#include "types/gol_file_parser.h"
#include "types/gol_model_entity.h"
#include "types/gol_model_base.h"
#include "types/gol_animated_entity.h"
#include "src/main/operator_new.h"
#include "src/main/game_main.h"
#include "src/seg3/movie_model_event.h"

// Reads the event: `0x2E name { 0x2B start 0x2C duration 0x2D animation 0x2F model
// 0x30 jointed-model 0x31 bsp-model 0x32 world billboard 0x33 x y z 0x34 ax ay az bx by bz
// 0x36 [world maf track material slot ...] }`.
void MovieModelEvent::read(GolMovieSet* set, GolFileParser* p) {
    u32 duration;
    u32 token;
    u32 i;

    this->set = set;
    p->expectToken(0x2E);
    duration = 0;
    p->nextToken();
    strncpy(name, (char*)p->stringValue, 8);
    p->expectToken(5);
    while ((token = p->nextToken()) != 6) {
        switch (token) {
            case 0x2F:
                p->nextToken();
                strncpy(modelName, (char*)p->stringValue, 8);
                kind = 1;
                break;
            case 0x30:
                p->nextToken();
                strncpy(modelName, (char*)p->stringValue, 8);
                kind = 2;
                break;
            case 0x31:
                p->nextToken();
                strncpy(modelName, (char*)p->stringValue, 8);
                kind = 3;
                break;
            case 0x32:
                billboard[0] = p->readInt();
                billboard[1] = p->readInt();
                kind = 4;
                break;
            case 0x2B:
                start = p->readInt();
                break;
            case 0x2C:
                duration = p->readInt();
                break;
            case 0x2D:
                anim = p->readInt();
                break;
            case 0x36:
                trackCount = p->beginArray();
                Heap_PushId(gMovieModelEventHeapId);
                tracks = new MovieModelEvent_Track[trackCount];
                Heap_PopId();
                if (tracks == NULL) {
                    __assert("", 0, 0, 0);
                }
                for (i = 0; i < trackCount; i++) {
                    tracks[i].world = p->readInt();
                    tracks[i].mafIndex = p->readInt();
                    tracks[i].trackIndex = p->readInt();
                    tracks[i].material = p->readInt();
                    tracks[i].slot = p->readInt();
                }
                p->expectToken(6);
                break;
            case 0x33:
                pos.x = p->readFloat();
                pos.y = p->readFloat();
                pos.z = p->readFloat();
                break;
            case 0x34:
                vecA.x = p->readFloat();
                vecA.y = p->readFloat();
                vecA.z = p->readFloat();
                vecB.x = p->readFloat();
                vecB.y = p->readFloat();
                vecB.z = p->readFloat();
                break;
        }
    }
    end = start + duration;
}

// Finds the model in the set's worlds (by name or index), and the tracks' `.maf` resources.
void MovieModelEvent::findModel() {
    char msg[0x40];

    if (model == NULL) {
        switch (kind) {
            case 1:
                if ((model = (GolModelEntity*)set->findModel(modelName)) == NULL) {
                    strncpy(msg, modelName, 8);
                    msg[8] = '\0';
                    strcat(msg, ": Unable to find model");
                    __assert("", 0, 0, 0);
                }
                break;
            case 2:
                if ((model = (GolModelEntity*)set->findJointedModel(modelName)) == NULL) {
                    strncpy(msg, modelName, 8);
                    msg[8] = '\0';
                    strcat(msg, ": Unable to find jointed model");
                    __assert("", 0, 0, 0);
                }
                break;
            case 3:
                if ((model = (GolModelEntity*)set->findBspModel(modelName)) == NULL) {
                    strncpy(msg, modelName, 8);
                    msg[8] = '\0';
                    strcat(msg, ": Unable to find bsp model");
                    __assert("", 0, 0, 0);
                }
                break;
            case 4:
                model = (GolModelEntity*)set->getBillboard(billboard[0], billboard[1]);
                break;
            default:
                return;
        }
    }
    if (trackCount != 0 && (u32)(kind - 1) < 3) {
        MovieModelEvent_Track* t = tracks;
        MovieModelEvent_Track* end = &tracks[trackCount];
        for (; t < end; t++) {
            t->maf = set->getMaf(t->world, t->mafIndex);
            t->track = set->getMafTrack(t->world, t->mafIndex, t->trackIndex);
        }
    }
}

void MovieModelEvent::begin(Movie* movie, MovieListener* listener) {
    if (model != NULL) {
        translucent = model->isTranslucent();
        model->setPosition(&pos);
        model->setOrientation(&vecA, &vecB);
        if (trackCount != 0 && (u32)(kind - 1) < 3) {
            MovieModelEvent_Track* t = tracks;
            MovieModelEvent_Track* end = &tracks[trackCount];
            for (; t < end; t++) {
                GolModelBase* m = model->overrideAnim[t->slot];
                if (m == NULL) {
                    m = model->anim[t->slot];
                }
                t->track->start(&m->materialTable, t->material, 1);
            }
        }
        if (kind == 2 && anim >= 0) {
            ((GolAnimatedEntity*)model)->setAnim(anim);
            model->flags |= 0x10000;
        }
        MovieEvent::begin(movie, listener);
        if (listener != NULL) {
            listener->onModelStart(movie, this, this);
        }
    }
}

void MovieModelEvent::stop(Movie* movie, MovieListener* listener) {
    if (model != NULL) {
        if (kind == 2 && anim >= 0) {
            model->flags &= ~0x10000;
        }
        MovieEvent::stop(movie, listener);
        if (listener != NULL) {
            listener->onModelStop(movie, this, this);
        }
    }
}

void MovieModelEvent::drawTranslucent(GolRenderDevice* dev) {
    if (active && translucent) {
        model->draw(dev);
    }
}

void MovieModelEvent::draw(GolRenderDevice* dev) {
    if (active && !translucent) {
        model->draw(dev);
    }
}

void MovieModelEvent::update(s32 dt) {
    if (active) {
        u32 i;
        model->update(dt);
        for (i = 0; i < trackCount; i++) {
            MovieModelEvent_Track* t = (MovieModelEvent_Track*)(i * sizeof(MovieModelEvent_Track) + (u32)tracks);
            t->track->update(dt, t->maf->keys, t->maf->keyCount);
        }
    }
}

#ifndef NON_MATCHING
__asm__(".pushsection .rodata\n    .align 3\n.popsection\n");
INCLUDE_RODATA("src/seg3/movie_model_event", _vt.15MovieModelEvent);
#endif

void MovieModelEvent::freeTracks() {
    if (tracks != NULL) {
        delete[] tracks;
    }
    kind = 0;
    modelName[0] = '\0';
    billboard[0] = 0;
    billboard[1] = 0;
    set = NULL;
    model = NULL;
    pos.x = 0;
    pos.y = 0;
    pos.z = 0;
    vecA.y = 0;
    vecA.z = 0;
    vecB.x = 0;
    vecB.y = 0;
    anim = -1;
    trackCount = 0;
    tracks = NULL;
    translucent = FALSE;
    vecA.x = 1.0f;
    vecB.z = 1.0f;
}

void MovieModelEvent::clearModel() {
    kind = 0;
    modelName[0] = '\0';
    billboard[0] = 0;
    billboard[1] = 0;
    set = NULL;
    model = NULL;
    pos.x = 0;
    pos.y = 0;
    pos.z = 0;
    vecA.y = 0;
    vecA.z = 0;
    vecB.x = 0;
    vecB.y = 0;
    anim = -1;
    trackCount = 0;
    tracks = NULL;
    translucent = FALSE;
    vecA.x = 1.0f;
    vecB.z = 1.0f;
}

MovieModelEvent::~MovieModelEvent() {
    freeTracks();
}

MovieModelEvent::MovieModelEvent() {
    clearModel();
}

MovieModelEvent_Track* MovieModelEvent::getTrack(s32 i) {
    return &tracks[i];
}

u32 MovieModelEvent::getTrackCount() {
    return trackCount;
}

void MovieModelEvent::setModel(GolModelEntity* m) {
    model = m;
}

GolModelEntity* MovieModelEvent::getModel() {
    return model;
}

GolModelEntity* MovieModelEvent::getJointedModel() {
    return model;
}

GolModelEntity* MovieModelEvent::getBspModel() {
    return model;
}

s32 MovieModelEvent::getKind() {
    return kind;
}

void MovieModelEvent_SetHeapId(s32 heap) {
    gMovieModelEventHeapId = heap;
}
