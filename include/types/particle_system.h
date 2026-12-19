#ifndef TYPES_UNK_8012480C_H
#define TYPES_UNK_8012480C_H

#include "common.h"
#include "types/gol_model_entity.h"
#include "types/gol_material.h"
#include "types/gdb_model_index_array.h"
#include "types/util/particle.h"

class GolRenderDevice;

// What a particle system gets its model from (ParticleSystem::init): known only through
// that pointer; slot 6 makes the model the system draws into.
class Unk_80123340 {
  public:
    virtual void vfunc1() = 0;
    virtual void vfunc2() = 0;
    virtual void vfunc3() = 0;
    virtual void vfunc4() = 0;
    virtual void vfunc5() = 0;
    virtual GolModelBase* vfunc6() = 0;            // a new model
    virtual void vfunc7() = 0;
    virtual void vfunc8() = 0;
    virtual void vfunc9() = 0;
    virtual void vfunc10() = 0;
    virtual void vfunc11() = 0;
    virtual void vfunc12() = 0;
    virtual void vfunc13() = 0;
    virtual void vfunc14() = 0;
    virtual void vfunc15() = 0;
    virtual void vfunc16() = 0;
    virtual void vfunc17() = 0;
    virtual void vfunc18() = 0;
    virtual void vfunc19(GolModelBase* model) = 0; // releases it
};

// A particle system: a pool of Particles (free and active lists linked through Particle::unk40,
// age/lifetime in unk34/unk38, material in unk3C) moved under an acceleration and drawn as
// camera-facing quads of a growing size into a model (vertices, indices and the model's
// command list), through an embedded GolModelEntity. No vtable: named after its constructor.
class ParticleSystem {
  public:
    /* 0x000 */ Unk_80123340* factory;
    /* 0x004 */ GolModelBase* model;
    /* 0x008 */ GdbVertexArray* verts;
    /* 0x00C */ GdbModelIndexArray::Indices* indices;
    /* 0x010 */ GolModelEntity entity;
    /* 0x094 */ u32 maxVerts;      // two per particle
    /* 0x098 */ s32 unk98;
    /* 0x09C */ u32 particleCount;
    /* 0x0A0 */ Particle* particles;
    /* 0x0A4 */ Particle* freeList;
    /* 0x0A8 */ Particle* active;
    /* 0x0AC */ u32 flags;         // 1 set up, 2 running, 4 sizes change with age, 8 drawn this frame, 0x10 stopping
    /* 0x0B0 */ Vec3f accel;
    /* 0x0BC */ s32 unkBC;
    /* 0x0C0 */ s32 unkC0;
    /* 0x0C4 */ s32 unkC4;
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
    /* 0x134 */ s32 unk134;
    /* 0x138 */ s32 unk138;

    ParticleSystem();
    ~ParticleSystem();
    void init(Unk_80123340* factory, s32 arg2, s32 arg3, u32 count);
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
    void setShapeAndColors(s32 c4, s32 c0, s32 bc, f32 w, f32 h, f32 wGrowth, f32 hGrowth, f32 radius, Vec3f* accel);
    void release();
    void clearFields();

    s32 isReady() { return flags & 1; }
    s32 isRunning() { return flags & 2; }
    s32 isOff() { return !isReady() || !isRunning(); }
    // nothing to draw
    s32 isIdle() { return !isReady() || !isRunning() || active == NULL; }
    Particle* getFree() { return freeList; }
};
SIZE_ASSERT(ParticleSystem, 0x13C);

#endif
