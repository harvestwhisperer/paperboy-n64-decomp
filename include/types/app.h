#ifndef TYPES_APP_H
#define TYPES_APP_H

#include "common.h"
#include "types/gol_file_source.h"
#include "types/render/draw_state.h"
#include "types/n64_controller_system.h"
#include "types/heap.h"

class GameComponent;
class GameSessionBase;
class GolDirEntry;
class GolFileSource;
class Unk_8000C74C;
class GolApp;
class GolPlatform;
class N64Platform;
class N64TextureSet;
class N64MaterialSet;
class N64Model;
class BspTree;
class N64App;
class N64Camera;
class N64Skeleton;
struct N64Scene;
class N64TextureSet;
struct N64MaterialSet;
struct N64Model;
class BspTree;
class N64OffscreenDevice;
struct N64TiledSurface;
class N64Font;
struct N64Billboard;
class N64TiledSurfaceSet;
class N64FontSet;
class GolDrawState;
class GolRenderDevice;
class GolSurface;
class GolCommonDrawState;
class N64FrameBuffer;
class N64DrawState;
class MusSong_Base;
class MusSong;
class MusicBank;
class MusMusicBank;
class AudioDriver;
class MusAudioDriver;
class GameMusic;

class Unk_8000C74C {
  public:
    /* 0x00 */ // vtable

    virtual void vfunc1();
};

// GolApp::flags bits; APP_8 to APP_ANTI_ALIAS come from openDisplay's last argument.
#define APP_OPEN 0x1
#define APP_DISPLAY_OPEN 0x2
#define APP_8 0x8
#define APP_ZBUFFER 0x10
#define APP_20 0x20
#define APP_ANTI_ALIAS 0x40
#define APP_100 0x100
#define APP_4000 0x4000

class GolApp {
  public:
    /* 0x00 */ s32 flags;
    /* 0x04 */ GolFile io[1];
    /* 0x34 */ GolFileSource archives[1];
    /* 0x68 */ s32 archiveCount;
    /* 0x6C */ N64Platform* platform;
    /* 0x70 */ N64DrawState* drawState;
    /* 0x74 */ GolSurface* renderSurface;
    /* 0x78 */ GolRenderDevice* renderDevice;
    /* 0x7C */ s32 displayWidth;
    /* 0x80 */ s32 displayHeight;
    /* 0x84 */ s32 displayDepth;
    /* 0x88 */ Unk_8000C74C* unk88;
    /* 0x8C */ s32 timeStamp;
    /* 0x90 */ u32 frameTicks;
    /* 0x94 */ u32 maxFrameTicks;
    /* 0x98 */ s32 unk98;
    /* 0x9C */ // vtable

    GolApp();
    void closeArchives();
    void func_8000C74C() asm("func_8000C74C");
    void releaseDisplay();
    void reset();
    s32 getFlags();
    GolFileSource* getArchive(s32 idx);
    void func_8000CA24() asm("func_8000CA24");
    void func_8000CA38() asm("func_8000CA38");
    s32 func_8000CA48() asm("func_8000CA48");
    s32 getArchiveCount();
    s32 func_8000CA60() asm("func_8000CA60");
    s32 usesZBuffer();
    s32 func_8000CA78() asm("func_8000CA78");
    void setMaxFrameTicks(s32 v);
    s32 getMaxFrameTicks();
    s32 getFrameTicks();
    s32 getTimeStamp();
    GolRenderDevice* getRenderDevice();
    GolSurface* getRenderSurface();
    N64DrawState* getDrawState();
    N64Platform* getPlatform();
    s32 func_8000CAE0() asm("func_8000CAE0");
    s32 func_8000CAF0() asm("func_8000CAF0");
    s32 isDisplayOpen();
    s32 isOpen();
    virtual ~GolApp();
    virtual void swapBuffers();
    virtual void open(const char*, s32) = 0;
    virtual void close() = 0;
    virtual void createDrawState() = 0;
    virtual void releaseDrawState() = 0;
    virtual void startControllers() = 0;
    virtual void stopControllers() = 0;
    virtual void setDisplayMode(s32, s32, s32, s32);
    virtual s32 openDisplay(s32, s32, s32, s32) = 0;
    virtual void closeDisplay() = 0;
    virtual void vfunc11() = 0;
    virtual s32 updateFrame(void* session) = 0;
    virtual N64ControllerSystem* getControllerSystem() = 0;
    virtual s32 getVideoFlags(s32) = 0;
};

class GolPlatform {
  public:
    /* 0x00 */ // vtable

    virtual ~GolPlatform() {}
    // slot 1: the platform's draw state; slots 2-14 create platform objects, 15-27 delete them
    virtual N64DrawState* getDrawState() = 0;
    virtual N64Scene* createScene() = 0;
    virtual N64TextureSet* createTextureSet() = 0;
    virtual N64MaterialSet* createMaterialSet() = 0;
    virtual N64Model* createModel() = 0;
    virtual N64Skeleton* createSkeleton() = 0;
    virtual BspTree* createBspTree() = 0;
    virtual N64Camera* createCamera() = 0;
    virtual N64OffscreenDevice* createOffscreenDevice() = 0;
    virtual N64TiledSurface* createTiledSurface() = 0;
    virtual N64Font* createFont() = 0;
    virtual N64Billboard* createBillboard() = 0;
    virtual N64TiledSurfaceSet* createTiledSurfaceSet() = 0;
    virtual N64FontSet* createFontSet() = 0;
    virtual void destroyScene(N64Scene* obj) = 0;
    virtual void destroyTextureSet(N64TextureSet* obj) = 0;
    virtual void destroyMaterialSet(N64MaterialSet* obj) = 0;
    virtual void destroyModel(N64Model* obj) = 0;
    virtual void destroySkeleton(N64Skeleton* obj) = 0;
    virtual void destroyBspTree(BspTree* obj) = 0;
    virtual void destroyCamera(N64Camera* camera) = 0;
    virtual void destroyOffscreenDevice(N64OffscreenDevice* obj) = 0;
    virtual void destroyTiledSurface(N64TiledSurface* obj) = 0;
    virtual void destroyFont(N64Font* obj) = 0;
    virtual void destroyBillboard(N64Billboard* obj) = 0;
    virtual void destroyTiledSurfaceSet(N64TiledSurfaceSet* obj) = 0;
    virtual void destroyFontSet(N64FontSet* obj) = 0;
};

// The N64 platform: its draw state and a factory for the platform's objects (camera, render
// device, textures, transform hierarchies, ...), each made with the heap gPlatformHeapId.
class N64Platform : public GolPlatform {
  public:
    /* 0x0004 */ s32 unk4;
    /* 0x0008 */ N64DrawState drawState;

    virtual N64DrawState* getDrawState();
    virtual N64Scene* createScene();
    virtual N64TextureSet* createTextureSet();
    virtual N64MaterialSet* createMaterialSet();
    virtual N64Model* createModel();
    virtual N64Skeleton* createSkeleton();
    virtual BspTree* createBspTree();
    virtual N64Camera* createCamera();
    virtual N64OffscreenDevice* createOffscreenDevice();
    virtual N64TiledSurface* createTiledSurface();
    virtual N64Font* createFont();
    virtual N64Billboard* createBillboard();
    virtual N64TiledSurfaceSet* createTiledSurfaceSet();
    virtual N64FontSet* createFontSet();
    virtual void destroyScene(N64Scene* obj);
    virtual void destroyTextureSet(N64TextureSet* obj);
    virtual void destroyMaterialSet(N64MaterialSet* obj);
    virtual void destroyModel(N64Model* obj);
    virtual void destroySkeleton(N64Skeleton* obj);
    virtual void destroyBspTree(BspTree* obj);
    virtual void destroyCamera(N64Camera* camera);
    virtual void destroyOffscreenDevice(N64OffscreenDevice* obj);
    virtual void destroyTiledSurface(N64TiledSurface* obj);
    virtual void destroyFont(N64Font* obj);
    virtual void destroyBillboard(N64Billboard* obj);
    virtual void destroyTiledSurfaceSet(N64TiledSurfaceSet* obj);
    virtual void destroyFontSet(N64FontSet* obj);
};
SIZE_ASSERT(N64Platform, 0xD048);

class N64App : public GolApp {
  public:
    /* 0x00A0 */ N64Platform n64Platform;
    /* 0x0D0E8 */ N64ControllerSystem controllers;
    /* 0x11898 */ HeapPool sub11898;
    /* 0x11AA8 */ s32 lastFrameTime;
    /* 0x11AAC */ s32 unk11AAC;

    N64App();
    virtual ~N64App();
    virtual void open(const char*, s32);
    virtual void close();
    virtual void createDrawState();
    virtual void releaseDrawState();
    virtual void startControllers();
    virtual void stopControllers();
    virtual s32 openDisplay(s32, s32, s32, s32);
    virtual void closeDisplay();
    virtual void vfunc11() asm("func_8000CCA8");
    virtual s32 updateFrame(void* session);
    virtual N64ControllerSystem* getControllerSystem();
    virtual s32 getVideoFlags(s32);

    void openRomArchive();
};

#endif
