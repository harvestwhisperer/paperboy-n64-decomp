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
void setScreenCamera(RouteMap* map);
void drawMapModel(RouteMap* map);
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
