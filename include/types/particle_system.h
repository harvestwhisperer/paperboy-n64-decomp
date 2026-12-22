#ifndef PARTICLE_SYSTEM_H
#define PARTICLE_SYSTEM_H

#include "common.h"
#include "types/gol_model_entity.h"
#include "types/gol_material.h"
#include "types/gdb_model_index_array.h"
#include "types/util/particle.h"

class GolRenderDevice;
class N64Platform;
class MaterialAnimTrack;
class MaterialKey;

// ParticleSystem::flags bits.
#define PARTICLES_READY 0x1     // set up
#define PARTICLES_RUNNING 0x2
#define PARTICLES_GROW 0x4      // the sizes change with age
#define PARTICLES_DRAWN 0x8     // drawn this frame
#define PARTICLES_STOPPING 0x10 // resets once its last particle is gone

// A particle system: a pool of Particles (free and active lists linked through Particle::next)
// moved under an acceleration and drawn as
// camera-facing quads of a growing size into a model (vertices, indices and the model's
// command list), through an embedded GolModelEntity.
class ParticleSystem {
  public:
    /* 0x000 */ N64Platform* factory;
    /* 0x004 */ GolModelBase* model;
    /* 0x008 */ GdbVertexArray* verts;
    /* 0x00C */ GdbModelIndexArray::Indices* indices;
    /* 0x010 */ GolModelEntity entity;
    /* 0x094 */ u32 maxTris;      // triangles, two per particle
    /* 0x098 */ s32 maxMaterials;
    /* 0x09C */ u32 particleCount;
    /* 0x0A0 */ Particle* particles;
    /* 0x0A4 */ Particle* freeList;
    /* 0x0A8 */ Particle* active;
    /* 0x0AC */ u32 flags;         // PARTICLES_*
    /* 0x0B0 */ Vec3f accel;
    /* 0x0BC */ s32 animKeyCount;
    /* 0x0C0 */ MaterialKey* animKeys;
    /* 0x0C4 */ MaterialAnimTrack* animTrack; // set with its keys, never read
    /* 0x0C8 */ GolMaterial* material; // a new particle's
    /* 0x0CC */ f32 width;
    /* 0x0D0 */ f32 height;
    /* 0x0D4 */ f32 widthGrowth;
    /* 0x0D8 */ f32 heightGrowth;
    /* 0x0DC */ s32 spawnCount;
    /* 0x0E0 */ Vec3f up;          // the camera's
    /* 0x0EC */ Vec3f right;       // the camera's
    /* 0x0F8 */ Vec3f quadRight;
    /* 0x104 */ Vec3f quadUp;
    /* 0x110 */ Color4 color;
    /* 0x114 */ s32 materialIndex;
    /* 0x118 */ s32 batchVert;
    /* 0x11C */ s32 batchIndex;
    /* 0x120 */ s32 vertIndex;
    /* 0x124 */ s32 triIndex;
    /* 0x128 */ s32 cmdIndex;
    /* 0x12C */ s32 batchVerts;
    /* 0x130 */ s32 batchTris;
    /* 0x134 */ s32 firstVert;
    /* 0x138 */ s32 nextFirstVert;

    ParticleSystem();
    ~ParticleSystem();
    void init(N64Platform* factory, GolRenderDevice* device, s32 materials, u32 count);
    void update(s32 dt);
    void steerTowards(s32 dt, f32 maxSpeed, f32 strength, Vec3f* target);
    Particle* takeParticle();
    void draw(GolRenderDevice* dev);
    void buildQuad(Particle* p);
    void flushBatch();
    void emitMaterial(GolMaterial* material);
    void freeAll();
    void reset();
    void stop();
    Particle* spawn(Vec3f* pos, Vec3f* vel, u32 lifetime);
    void setShape(f32 w, f32 h, f32 wGrowth, f32 hGrowth, f32 radius, Vec3f* accel);
    void setShapeAndMaterial(GolMaterial* material, f32 w, f32 h, f32 wGrowth, f32 hGrowth, f32 radius, Vec3f* accel);
    void setShapeAndColors(MaterialAnimTrack* track, MaterialKey* keys, s32 keyCount, f32 w, f32 h, f32 wGrowth, f32 hGrowth, f32 radius, Vec3f* accel);
    void release();
    void clearFields();

    s32 isReady() { return flags & PARTICLES_READY; }
    s32 isRunning() { return flags & PARTICLES_RUNNING; }
    s32 isOff() { return !isReady() || !isRunning(); }
    // nothing to draw
    s32 isIdle() { return !isReady() || !isRunning() || active == NULL; }
    Particle* getFree() { return freeList; }
};
SIZE_ASSERT(ParticleSystem, 0x13C);

#endif
