#ifndef CINEMA_ELEMENT_H
#define CINEMA_ELEMENT_H

// The vtable stays asm (INCLUDE_RODATA in cinema_element) while the destructor waits for its name:
// this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/vector.h"

struct GolFileParser;
class CinemaScene;
struct GolWorldEntity;
struct GolModelEntity;

// The base of seg3's scene elements (cinema_element, vtable D_801296E8): the cinema player
// (cinema_scene) creates them from its `.ceb` file and drives them through the movie's events.
// Each element is attached to up to three world objects, looked up by name while parsing
// (parseModel) or handed over by an event (vfunc4..vfunc6).
class CinemaElement {
  public:
    /* 0x00 */ GolWorldEntity* entity;  // any model (vfunc4)
    /* 0x04 */ GolWorldEntity* unk4;    // a model or bsp model (vfunc5)
    /* 0x08 */ GolModelEntity* jointed; // a jointed model (vfunc6)
    /* 0x0C */ s32 started;
    /* 0x10 */ // vtable

    CinemaElement();
    virtual ~CinemaElement();                                            // func_8012D5B8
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
