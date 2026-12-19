#ifndef SRC_SEG2_ROUTE_MAP_H
#define SRC_SEG2_ROUTE_MAP_H

#include "common.h"
#include "types/game.h"

#ifdef __cplusplus
extern "C" {
#endif
extern RouteMap* gRouteMap;
extern s32 sFastBlinkTime; // the 100 ms blink timer
extern s32 sSlowBlinkTime; // the 500 ms blink timer
class LevelTable;
class N64Camera;
class GolRenderDevice;
void setMapCamera(void);
void resetCamera(void);
void drawLegend(void);
#ifdef __cplusplus
}
#endif

#endif
