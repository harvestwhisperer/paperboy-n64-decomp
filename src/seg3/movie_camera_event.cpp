#include "common.h"
#include "types/movie_camera_event.h"
#include "types/gol_movie_set.h"
#include "types/gol_file_parser.h"
#include "types/gol_camera_base.h"
#include "types/gol_animated_entity.h"
#include "src/main/game_main.h"
#include "ids/tokens/cdb.h"

// Reads the event: `Camera name { CameraName camera Start start Duration duration Anim
// animation }`.
void MovieCameraEvent::read(GolMovieSet* set, GolFileParser* p) {
    u32 duration = 0;
    u32 token;

    this->set = set;
    p->expectToken(CDB_Camera);
    p->nextToken();
    strncpy(name, (char*)p->stringValue, 8);
    p->expectToken(TOKEN_OPEN_BRACE);
    while ((token = p->nextToken()) != TOKEN_CLOSE_BRACE) {
        switch (token) {
            case CDB_CameraName:
                p->nextToken();
                strncpy(cameraName, (char*)p->stringValue, 8);
                break;
            case CDB_Start:
                start = p->readInt();
                break;
            case CDB_Duration:
                duration = p->readInt();
                break;
            case CDB_Anim:
                anim = p->readInt();
                break;
        }
    }
    end = start + duration;
}

void MovieCameraEvent::update(s32) {
    camera->snapToTarget();
}

void MovieCameraEvent::stop(Movie* movie, MovieListener* listener) {
    if (camera != NULL) {
        movie->removeCamera(camera);
        MovieEvent::stop(movie, listener);
        if (listener != NULL) {
            listener->onCameraStop(movie, this, this);
        }
    }
}

void MovieCameraEvent::begin(Movie* movie, MovieListener* listener) {
    char msg[0x40];

    if (set != NULL) {
        if (camera == NULL) {
            if ((camera = set->findCamera(cameraName)) == NULL) {
                strncpy(msg, cameraName, 8);
                msg[8] = '\0';
                strcat(msg, ": Unable to find named camera");
                __assert("", 0, 0, 0);
            }
        }
        movie->pushCamera(camera);
        if (anim >= 0 && camera->sceneTarget != NULL) {
            ((GolAnimatedEntity*)camera->sceneTarget)->setAnim(anim);
        }
        MovieEvent::begin(movie, listener);
        if (listener != NULL) {
            listener->onCameraStart(movie, this, this);
        }
    }
}

#ifndef NON_MATCHING
__asm__(".pushsection .rodata\n    .align 3\n.popsection\n");
INCLUDE_RODATA("src/seg3/movie_camera_event", _vt.16MovieCameraEvent);
#endif

MovieCameraEvent::MovieCameraEvent() {
    camera = NULL;
    cameraName[0] = '\0';
    set = NULL;
    anim = -1;
}

GolCameraBase* MovieCameraEvent::getCamera() {
    return camera;
}

#ifdef NON_MATCHING
// differs: the ROM's is the implicit destructor (no vptr store); needs its atlas name (_._16MovieCameraEvent)
MovieCameraEvent::~MovieCameraEvent() {
}
#else
INCLUDE_ASM("src/seg3/movie_camera_event", _._16MovieCameraEvent);
#endif
