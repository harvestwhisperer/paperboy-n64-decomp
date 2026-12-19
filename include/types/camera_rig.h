#ifndef CAMERA_RIG_H
#define CAMERA_RIG_H

#include "common.h"
#include "types/vector.h"

class N64Platform;
class GolRenderDevice;
class N64Camera;
class CameraDriver;

// camera_rig's camera rig (0x40 bytes, one instance gCameraRig, built
// by game_session): two cameras made by the platform's factory and registered with the render
// device (gameCamera the game view, set up from the game's view angle and clip distances; uiCamera a
// fixed one), the start position and orientation of gameCamera, and the round objects
// (CameraDriver) that drive them, one of them selected (selectedDriver).
class CameraRig {
  public:
    /* 0x00 */ N64Platform* factory;
    /* 0x04 */ GolRenderDevice* device;
    /* 0x08 */ N64Camera* gameCamera;
    /* 0x0C */ N64Camera* uiCamera;
    /* 0x10 */ CameraDriver* drivers[2];
    /* 0x18 */ Vec3f startPos;
    /* 0x24 */ Vec3f startDir;
    /* 0x30 */ Vec3f startUp;
    /* 0x3C */ s32 selectedDriver;

    CameraRig();
    ~CameraRig();
    void setup();
    void project(Vec3f* point, Vec3f* out);
    void getOrientation(Mat3f* out);
    void getUp(Vec3f* out);
    void getForward(Vec3f* out);
    void setDriver(s32 i, CameraDriver* obj);
    void selectDriver(s32 i);
    void releaseCameras();
    void update(s32 dt);
};
SIZE_ASSERT(CameraRig, 0x40);

#endif
