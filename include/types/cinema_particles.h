#ifndef CINEMA_PARTICLES_H
#define CINEMA_PARTICLES_H

// The vtable stays asm (INCLUDE_RODATA in cinema_particles) while the destructor waits for its name:
// this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/cinema_element.h"

struct GolFileParser;
class CinemaScene;
class ParticleEffectSet;
struct EmitterSlot;

// A particle-effect scene element (cinema_particles): starting it starts the named effect of one of the
// scene's `.emb` sets (particle_effect_set) at a position and orientation: given in the file (flags 1, 2),
// taken from the attached object, or following a joint of the jointed model (flag 8).
class CinemaParticles : public CinemaElement {
  public:
    /* 0x14 */ ParticleEffectSet* emb;   // token 0x3D
    /* 0x18 */ EmitterSlot* slot;  // the running effect
    /* 0x1C */ char name[8];        // the effect's name (token 0x3D)
    /* 0x24 */ Vec3f pos;           // token 0x39
    /* 0x30 */ Vec3f forward;       // token 0x3E
    /* 0x3C */ Vec3f up;            // token 0x3E
    /* 0x48 */ u32 flags;           // 1: pos given; 2: axes given; 4: token 0x3A; 8: on a joint
    /* 0x4C */ s32 joint;           // token 0x3B

    CinemaParticles();
    virtual ~CinemaParticles();  // func_8013250C: the compiler's implicit body (only the base destructor)
    virtual void begin();
    virtual void startAt(Vec3f* pos, Vec3f* a, Vec3f* b);
    virtual void attachEntity(GolWorldEntity* entity);
    virtual void attachJointed(GolModelEntity* jointed);
    virtual void stop();

    void parseParticles(GolFileParser* parser, CinemaScene* scene);
    void update(s32 dt);
    void startEffect();
    void resetParticles();
    void initParticles();
};
SIZE_ASSERT(CinemaParticles, 0x50);

#endif
