#include "common.h"
#include "types/game.h"
#include "src/seg2/object_name_table.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/route_map.h"

INCLUDE_RODATA("src/seg2/route_map", D_800B6990);

INCLUDE_ASM("src/seg2/route_map", loadHouseStates__8RouteMapl);

INCLUDE_ASM("src/seg2/route_map", drawMap__8RouteMap);

INCLUDE_RODATA("src/seg2/route_map", sMapCameraUp);

INCLUDE_ASM("src/seg2/route_map", setMapCamera);

INCLUDE_RODATA("src/seg2/route_map", sMapCameraEye);

INCLUDE_RODATA("src/seg2/route_map", sMapCameraTarget);

INCLUDE_ASM("src/seg2/route_map", updateNearest);

INCLUDE_ASM("src/seg2/route_map", drawArrow);

INCLUDE_RODATA("src/seg2/route_map", D_800B69D0);

INCLUDE_RODATA("src/seg2/route_map", D_800B69DC);

INCLUDE_RODATA("src/seg2/route_map", D_800B69E0);

INCLUDE_RODATA("src/seg2/route_map", D_800B69E4);

INCLUDE_RODATA("src/seg2/route_map", D_800B69E8);

INCLUDE_RODATA("src/seg2/route_map", D_800B69EC);

INCLUDE_RODATA("src/seg2/route_map", D_800B69F0);

INCLUDE_RODATA("src/seg2/route_map", D_800B69F4);

INCLUDE_RODATA("src/seg2/route_map", D_800B69F8);

INCLUDE_RODATA("src/seg2/route_map", D_800B69FC);

INCLUDE_RODATA("src/seg2/route_map", D_800B6A00);

INCLUDE_RODATA("src/seg2/route_map", D_800B6A04);

INCLUDE_RODATA("src/seg2/route_map", D_800B6A08);

INCLUDE_RODATA("src/seg2/route_map", D_800B6A0C);

INCLUDE_ASM("src/seg2/route_map", drawMarkers);

INCLUDE_RODATA("src/seg2/route_map", D_800B6A30);

INCLUDE_ASM("src/seg2/route_map", drawMarkerText);

INCLUDE_RODATA("src/seg2/route_map", D_800B6A44);

INCLUDE_ASM("src/seg2/route_map", drawMiniMap);

INCLUDE_RODATA("src/seg2/route_map", D_800B6A60);

INCLUDE_ASM("src/seg2/route_map", drawLegend);

INCLUDE_RODATA("src/seg2/route_map", D_800B6A78);

INCLUDE_RODATA("src/seg2/route_map", D_800B6A80);

INCLUDE_RODATA("src/seg2/route_map", D_800B6A88);

INCLUDE_RODATA("src/seg2/route_map", D_800B6A90);

INCLUDE_RODATA("src/seg2/route_map", D_800B6A98);

INCLUDE_RODATA("src/seg2/route_map", D_800B6AA0);

INCLUDE_RODATA("src/seg2/route_map", D_800B6AAC);

INCLUDE_RODATA("src/seg2/route_map", D_800B6AB0);

INCLUDE_RODATA("src/seg2/route_map", D_800B6AB4);

INCLUDE_RODATA("src/seg2/route_map", D_800B6AB8);

INCLUDE_RODATA("src/seg2/route_map", D_800B6ABC);

INCLUDE_RODATA("src/seg2/route_map", D_800B6AC0);

INCLUDE_RODATA("src/seg2/route_map", D_800B6AC4);

INCLUDE_ASM("src/seg2/route_map", drawHouses);

INCLUDE_RODATA("src/seg2/route_map", D_800B6AD8);

INCLUDE_ASM("src/seg2/route_map", drawPlayerIcon);

INCLUDE_ASM("src/seg2/route_map", RouteMap_Init);

INCLUDE_ASM("src/seg2/route_map", loadLevelMap__8RouteMap);

INCLUDE_RODATA("src/seg2/route_map", D_800B6B10);

INCLUDE_RODATA("src/seg2/route_map", D_800B6B24);

INCLUDE_RODATA("src/seg2/route_map", D_800B6B2C);

INCLUDE_RODATA("src/seg2/route_map", D_800B6B34);

INCLUDE_RODATA("src/seg2/route_map", D_800B6B40);

INCLUDE_RODATA("src/seg2/route_map", D_800B6B48);

INCLUDE_RODATA("src/seg2/route_map", D_800B6B50);

INCLUDE_RODATA("src/seg2/route_map", D_800B6B58);

INCLUDE_RODATA("src/seg2/route_map", D_800B6B60);

INCLUDE_RODATA("src/seg2/route_map", D_800B6B68);

INCLUDE_RODATA("src/seg2/route_map", D_800B6B70);

INCLUDE_RODATA("src/seg2/route_map", D_800B6B78);

INCLUDE_RODATA("src/seg2/route_map", D_800B6B84);

INCLUDE_RODATA("src/seg2/route_map", D_800B6B8C);

INCLUDE_RODATA("src/seg2/route_map", D_800B6B94);

INCLUDE_RODATA("src/seg2/route_map", D_800B6B9C);

INCLUDE_RODATA("src/seg2/route_map", D_800B6BA4);

INCLUDE_RODATA("src/seg2/route_map", D_800B6BB0);

INCLUDE_RODATA("src/seg2/route_map", D_800B6BB8);

INCLUDE_RODATA("src/seg2/route_map", D_800B6BC0);

INCLUDE_RODATA("src/seg2/route_map", D_800B6BC8);

INCLUDE_RODATA("src/seg2/route_map", D_800B6BD0);

INCLUDE_RODATA("src/seg2/route_map", D_800B6BD8);

INCLUDE_RODATA("src/seg2/route_map", D_800B6BE0);

INCLUDE_RODATA("src/seg2/route_map", D_800B6BE8);

INCLUDE_RODATA("src/seg2/route_map", D_800B6BF0);

INCLUDE_RODATA("src/seg2/route_map", D_800B6BFC);

INCLUDE_RODATA("src/seg2/route_map", D_800B6C08);

INCLUDE_RODATA("src/seg2/route_map", D_800B6C0C);

INCLUDE_RODATA("src/seg2/route_map", D_800B6C14);

INCLUDE_ASM("src/seg2/route_map", loadNeighborhoodMap__8RouteMap);

INCLUDE_RODATA("src/seg2/route_map", D_800B6C48);

INCLUDE_RODATA("src/seg2/route_map", D_800B6C60);

INCLUDE_RODATA("src/seg2/route_map", D_800B6C7C);

INCLUDE_RODATA("src/seg2/route_map", D_800B6C94);

INCLUDE_RODATA("src/seg2/route_map", D_800B6CAC);

INCLUDE_RODATA("src/seg2/route_map", D_800B6CC4);

INCLUDE_RODATA("src/seg2/route_map", D_800B6CDC);

INCLUDE_RODATA("src/seg2/route_map", D_800B6CF4);

INCLUDE_RODATA("src/seg2/route_map", D_800B6D0C);

INCLUDE_RODATA("src/seg2/route_map", D_800B6D24);

INCLUDE_ASM("src/seg2/route_map", readScb);

INCLUDE_ASM("src/seg2/route_map", applyLevelPlacement__8RouteMap);

INCLUDE_RODATA("src/seg2/route_map", D_800B6D28);

INCLUDE_RODATA("src/seg2/route_map", D_800B6D30);

INCLUDE_RODATA("src/seg2/route_map", D_800B6D3C);

INCLUDE_ASM("src/seg2/route_map", loadHouses__8RouteMap);

INCLUDE_ASM("src/seg2/route_map", updateMarkerKeys);

INCLUDE_ASM("src/seg2/route_map", update__8RouteMapUl);

INCLUDE_ASM("src/seg2/route_map", checkNearHouse);

// Counts the houses shown.
void RouteMap::countShownHouses() {
    u8 i;
    shownCount = 0;
    for (i = 0; i < count; i++) {
        if (shown[i] != 0) {
            shownCount++;
        }
    }
}

INCLUDE_ASM("src/seg2/route_map", func_800E32B0);

INCLUDE_ASM("src/seg2/route_map", func_800E334C);


// Every 500 ms: the blinking markers; each blink on plays the "NEIG" object's sound 0xEA.
void RouteMap::updateBlinks(s32 dt) {
    sSlowBlinkTime += dt;
    if (sSlowBlinkTime >= 500) {
        if (unk44 != 0) {
            unk4C = unk4C == 0;
            if (unk4C != 0) {
                gObjectNameTable->find("NEIG")->playSound(0xEA);
            }
        }
        if (unk48 != 0) {
            unk50 = unk50 == 0;
            if (unk50 != 0) {
                gObjectNameTable->find("NEIG")->playSound(0xEA);
            }
        }
        if (unk54 != 0) {
            unk58 = unk58 == 0;
        }
        sSlowBlinkTime = 0;
    }
}

INCLUDE_ASM("src/seg2/route_map", findHersHouse);

// Counts the houses with unk70 0 and unkE8 1 (in unk6C).
void RouteMap::countNewSubscribers() {
    u32 n = gUiManager->getHouseCount(gGameSubContext->unk17C);
    u32 i;
    for (i = 0; i < n; i++) {
        if (unk70[i] == 0 && unkE8[i] == 1) {
            unk6C++;
        }
    }
}

// Counts the houses with unk70 1 and unkE8 0 (in unk68).
void RouteMap::countLostSubscribers() {
    u32 n = gUiManager->getHouseCount(gGameSubContext->unk17C);
    u32 i;
    for (i = 0; i < n; i++) {
        if (unk70[i] == 1 && unkE8[i] == 0) {
            unk68++;
        }
    }
}

INCLUDE_ASM("src/seg2/route_map", readScbFloats);

// Takes the markers' positions and shows the houses whose marker has key 0x41 set to 1.
void RouteMap::updateMarkers() {
    s32 i;
    for (i = 0; i < markerCount; i++) {
        ScriptedObject* marker = markers[i];
        marker->getPosition(&houses[i]);
        s8 on = marker->getVar(0x41);
        if (on == 1) {
            shown[i] = on;
        } else {
            shown[i] = 0;
        }
    }
}

INCLUDE_ASM("src/seg2/route_map", placeHersHouse__8RouteMapl);

void RouteMap_Release(RouteMap* map) {
}

void RouteMap::func_800E38A8() {
}

// A point of the map screen (relative to the origin) in the map's frame.
void RouteMap::toMapFrame(Vec3f* in, Vec3f* out) {
    out->x = (in->x - (f32)originX) / (f32)originX;
    out->y = -((in->y - (f32)originY) / (f32)originY);
    out->x *= 16.0f;
    out->y *= 12.0f;
    out->z = 0.0f;
    out->x *= 0.64f;
    out->y *= 0.66f;
}

INCLUDE_ASM("src/seg2/route_map", drawScreen__8RouteMap);

INCLUDE_ASM("src/seg2/route_map", drawPointer);

// The nearest house's position (zero if none) and index.
s32 RouteMap::getNearestHouse(Vec3f* out) {
    if (nearest != -1) {
        out->x = houses[nearest].x;
        out->y = houses[nearest].y;
        out->z = houses[nearest].z;
    } else {
        out->z = 0.0f;
        out->y = 0.0f;
        out->x = 0.0f;
    }
    return nearest;
}

#ifdef NON_MATCHING
// differs: registers: the loop's index, offset and pointer in other saved registers
// The shown house nearest `pos`.
void RouteMap::findNearestShown(Vec3f* pos) {
    s32 i;
    f32 best;
    nearest = -1;
    if (markerCount != 0) {
        best = 1000000.0f;
        for (i = 0; i < markerCount; i++) {
            if (markers[i]->getVar(0x41) != 0) {
                f32 dx = pos->x - houses[i].x;
                f32 dy = pos->y - houses[i].y;
                f32 dz = pos->z - houses[i].z;
                f32 d = dx * dx + dy * dy + dz * dz;
                if (d < best) {
                    best = d;
                    nearest = i;
                }
            }
        }
    }
}
#else
INCLUDE_ASM("src/seg2/route_map", findNearestShown__8RouteMapP5Vec3f);
#endif

INCLUDE_ASM("src/seg2/route_map", collectMarkers__8RouteMapl);

void RouteMap::drawModel() {
    unk8->render();
}

INCLUDE_ASM("src/seg2/route_map", resetCamera);

INCLUDE_RODATA("src/seg2/route_map", D_800B6D94);

INCLUDE_ASM("src/seg2/route_map", setScreenCamera);

INCLUDE_ASM("src/seg2/route_map", drawMapModel);

INCLUDE_ASM("src/seg2/route_map", loadSubscriberStates__8RouteMap);

#ifdef NON_MATCHING
RouteMap::~RouteMap() {
    gRouteMap = NULL;
}
#else
INCLUDE_ASM("src/seg2/route_map", _._8RouteMap);
#endif

RouteMap::RouteMap() {
    gRouteMap = this;
    unk54 = 1;
    unk58 = 1;
    unk4C = 1;
    unk50 = 1;
    unk4 = NULL;
    unk8 = NULL;
    unk30 = 0.0f;
    unk34 = 0.0f;
    unk38 = 0.0f;
    unk3C = NULL;
    unk44 = 0;
    unk48 = 0;
    nearest = -1;
}
