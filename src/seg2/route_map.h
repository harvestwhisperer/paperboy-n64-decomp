#ifndef SRC_SEG2_ROUTE_MAP_H
#define SRC_SEG2_ROUTE_MAP_H

#include "common.h"
#include "types/game.h"

#ifdef __cplusplus
extern "C" {
#endif
void RouteMap_Init(RouteMap*);
void RouteMap_Release(RouteMap*);
extern RouteMap* gRouteMap;
extern s32 sFastBlinkTime; // the 100 ms blink timer
extern s32 sSlowBlinkTime; // the 500 ms blink timer
// The map camera's up vector, and the screen camera's eye and target (map model view).
extern Vec3f sMapCameraUp;
extern Vec3f sMapCameraEye;
extern Vec3f sMapCameraTarget;
extern Vec3f D_800B69D0; // the arrow's screen corner
extern Vec3f D_800B6AD8; // the map screen's axis (0, 0, 1)
class LevelTable;
class N64Camera;
class GolRenderDevice;
void setMapCamera(void);
void updateNearest(RouteMap* map, Vec3f* pos);
void drawArrow(RouteMap* map, GolRenderDevice* device);
void drawHouses(RouteMap* map);
void drawPlayerIcon(RouteMap* map, LevelTable* table, N64Camera* camera);
void checkNearHouse(RouteMap* map, s32 dt);
void findHersHouse(RouteMap* map);
void readScbFloats(RouteMap* map);
void drawPointer(RouteMap* map);
void resetCamera(void);
void setScreenCamera(void);
void drawMapModel(RouteMap* map);
// The mini map's marker colours: blue, green, grey; the player arrow's white.
extern ColorRGBA D_800B6A00;
extern ColorRGBA D_800B6A04;
extern ColorRGBA D_800B6A08;
extern ColorRGBA D_800B6A44;
void drawMarkers(RouteMap* map, s32 running);
void drawMarkerText(RouteMap* map);
void drawMiniMap(RouteMap* map);
void drawLegend(void);
void readScb(RouteMap* map);
void updateMarkerKeys(RouteMap* map);
#ifdef __cplusplus
}
#endif

#endif
