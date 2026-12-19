#ifndef CINEMA_ELEMENT_H
#define CINEMA_ELEMENT_H

#include "common.h"
#include "types/vector.h"

struct GolFileParser;
class CinemaScene;
struct GolWorldEntity;
struct GolModelEntity;

// The base of seg3's scene elements (cinema_element): the cinema player
// (cinema_scene) creates them from its `.ceb` file and drives them through the movie's events.
// Each element is attached to up to three world objects, looked up by name while parsing
// (parseModel) or handed over by an event (attachEntity, attachModel, attachJointed).
class CinemaElement {
  public:
    /* 0x00 */ GolWorldEntity* entity;  // any model (attachEntity)
    /* 0x04 */ GolWorldEntity* model;    // a model or bsp model (attachModel)
    /* 0x08 */ GolModelEntity* jointed; // a jointed model (attachJointed)
    /* 0x0C */ s32 started;
    /* 0x10 */ // vtable

    CinemaElement();
    virtual ~CinemaElement();
    virtual void begin();                         // start
    virtual void startAt(Vec3f* pos, Vec3f* a, Vec3f* b);  // place
    virtual void attachEntity(GolWorldEntity* entity);
    virtual void attachModel(GolWorldEntity* entity);
    virtual void attachJointed(GolModelEntity* jointed);
    virtual void stop();                         // stop

    void parseModel(GolFileParser* parser, CinemaScene* player, u32 token);
    void getJointAxes(s32 joint, Vec3f* outX, Vec3f* outZ);
    void getJointPosition(s32 joint, Vec3f* out);
    void reset();
    void clearStarted();
    void setStarted();
};
SIZE_ASSERT(CinemaElement, 0x14);

#endif
