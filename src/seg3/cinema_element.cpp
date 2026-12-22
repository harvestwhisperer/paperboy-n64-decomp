#include "common.h"
#include "types/cinema_element.h"
#include "types/cinema_effect.h"
#include "types/gol_file_parser.h"
#include "types/gol_model_entity.h"
#include "types/gol_skeleton_base.h"
#include "types/cinema_scene.h"
#include "src/main/game_main.h"
#include "ids/tokens/ceb.h"

// Parses one of the element's common tokens: the jointed model (AttachJointed), model
// (AttachModel) or bsp model (AttachBsp) it is attached to, by name.
void CinemaElement::parseModel(GolFileParser* parser, CinemaScene* player, u32 token) {
    char name[8];
    char msg[64];

    parser->nextToken();
    strncpy(name, (char*)parser->stringValue, 8);
    switch (token) {
        case CEB_AttachJointed:
            entity = model = jointed = (GolModelEntity*)player->findJointedModel(name);
            if (jointed == NULL) {
                strncpy(msg, name, 8);
                msg[8] = '\0';
                strcat(msg, ": unable to find jointed model");
                __assert("", 0, 0, 0);
            }
            break;
        case CEB_AttachModel:
            entity = model = (GolWorldEntity*)player->findModel(name);
            if (model == NULL) {
                strncpy(msg, name, 8);
                msg[8] = '\0';
                strcat(msg, ": unable to find model");
                __assert("", 0, 0, 0);
            }
            break;
        case CEB_AttachBsp:
            entity = model = (GolWorldEntity*)player->findBspModel(name);
            if (model == NULL) {
                strncpy(msg, name, 8);
                msg[8] = '\0';
                strcat(msg, ": unable to find bsp model");
                __assert("", 0, 0, 0);
            }
            break;
        default:
            parser->parseError(PARSEERR_SYNTAX);
            break;
    }
}

static inline MovieEvent_Payload* payload(MovieEvent* event) {
    return (MovieEvent_Payload*)event;
}

static inline s32 eventKind(MovieEvent_Payload* ev) {
    return ev->attach.kind;
}

static inline void vec3_copy(Vec3f* dst, Vec3f* src) {
    *dst = *src;
}

CinemaEffect::CinemaEffect() {
    on = 0;
    target = NULL;
    next = NULL;
}

void CinemaEffect::bind(s32 on, CinemaElement* target) {
    this->on = on;
    this->target = target;
}

void CinemaEffect::onEvent() {
    if (on) {
        target->begin();
    } else {
        target->stop();
    }
}

void CinemaEffect::onCameraEvent(MovieEvent* event) {
    MovieEvent_Payload* ev = payload(event);
    GolModelEntity* jointed = (GolModelEntity*)ev->source->attach.entity;

    if (jointed != NULL) {
        if (on) {
            target->attachJointed(jointed);
            return;
        }
    } else {
        if (on) {
            target->begin();
            return;
        }
    }
    target->stop();
}

// A place event: the element's position and two axes.
void CinemaEffect::onPlaceEvent(MovieEvent* event) {
    MovieEvent_Payload* ev = payload(event);
    Vec3f pos;
    Vec3f a;
    Vec3f b;

    vec3_copy(&pos, &ev->place.pos);
    vec3_copy(&a, &ev->place.a);
    vec3_copy(&b, &ev->place.b);

    if (on) {
        target->startAt(&pos, &a, &b);
    } else {
        target->stop();
    }
}

void CinemaEffect::onAmbientEvent(MovieEvent* event) {
    if (on) {
        target->begin();
    } else {
        target->stop();
    }
}

void CinemaEffect::onLightEvent(MovieEvent* event) {
    if (on) {
        target->begin();
    } else {
        target->stop();
    }
}

// An attach event: hands the event's object to the element by kind.
void CinemaEffect::onModelEvent(MovieEvent* event) {
    MovieEvent_Payload* ev = payload(event);
    s32 kind = eventKind(ev);

    if (kind == 2) {
        if (on) {
            target->attachJointed((GolModelEntity*)ev->attach.entity);
            return;
        }
    } else if (kind == 3 || kind == 1) {
        if (on) {
            target->attachModel(ev->attach.entity);
            return;
        }
    } else {
        if (on) {
            target->attachEntity(ev->attach.entity);
            return;
        }
    }
    target->stop();
}

void CinemaElement::setStarted() {
    started = TRUE;
}

void CinemaElement::clearStarted() {
    started = FALSE;
}

CinemaElement::CinemaElement() {
    reset();
}

CinemaElement::~CinemaElement() {
}

void CinemaElement::reset() {
    entity = NULL;
    model = NULL;
    jointed = NULL;
    started = FALSE;
}

void CinemaElement::begin() {
}

void CinemaElement::startAt(Vec3f* pos, Vec3f* a, Vec3f* b) {
    if (!started) {
        begin();
    }
}

void CinemaElement::attachEntity(GolWorldEntity* entity) {
    if (!started) {
        begin();
    }
}

void CinemaElement::attachModel(GolWorldEntity* entity) {
    if (!started) {
        attachEntity(entity);
    }
}

void CinemaElement::attachJointed(GolModelEntity* jointed) {
    if (!started) {
        attachModel(jointed);
    }
}

void CinemaElement::stop() {
}

// The world position of the jointed model's joint `joint`.
void CinemaElement::getJointPosition(s32 joint, Vec3f* out) {
    Vec3f origin;
    Vec3f local;
    GolSkeletonBase* skeleton;

    jointed->poseSkeleton(0);
    skeleton = jointed->getSkeleton(0);
    origin.x = 0.0f;
    origin.y = 0.0f;
    origin.z = 0.0f;
    skeleton->pointToRoot(joint, &origin, &local);
    f32 extent = jointed->models[0]->scale;
    f32 scale = jointed->scale * extent;
    local.x *= scale;
    local.y *= scale;
    local.z *= scale;
    jointed->localToWorld(&local, out);
}

// The world positions of the jointed model's joint `joint` axes x and z.
void CinemaElement::getJointAxes(s32 joint, Vec3f* outX, Vec3f* outZ) {
    Vec3f axis;
    Vec3f local;
    GolSkeletonBase* skeleton;

    jointed->poseSkeleton(0);
    skeleton = jointed->getSkeleton(0);
    axis.x = 1.0f;
    axis.y = 0.0f;
    axis.z = 0.0f;
    skeleton->directionToRoot(joint, &axis, &local);
    jointed->localToWorldDir(&local, outX);
    axis.x = 0.0f;
    axis.y = 0.0f;
    axis.z = 1.0f;
    skeleton->directionToRoot(joint, &axis, &local);
    jointed->localToWorldDir(&local, outZ);
}
