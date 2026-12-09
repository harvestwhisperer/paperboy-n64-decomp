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
void drawMiniMap(RouteMap* map);
#ifdef __cplusplus
}
#endif

#endif
