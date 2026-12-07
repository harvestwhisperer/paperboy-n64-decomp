#ifndef SRC_SEG2_TU_BE2F0_H
#define SRC_SEG2_TU_BE2F0_H

#include "common.h"
#include "types/vector.h"

class ScriptedObject;
struct Route;
struct House;

#ifdef __cplusplus
extern "C" {
#endif
u8 Route_HouseIndex(House* house);
extern const char D_800B8B68[]; // ".scb"
#ifdef __cplusplus
}
#endif

#endif
