#ifndef SRC_SEG2_ROUTE_H
#define SRC_SEG2_ROUTE_H

#include "common.h"
#include "types/vector.h"

class ScriptedObject;
struct Route;
struct House;

#ifdef __cplusplus
extern "C" {
#endif
u8 Route_HouseIndex(House* house);
#ifdef __cplusplus
}
#endif

#endif
