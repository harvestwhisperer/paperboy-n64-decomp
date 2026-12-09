#include "common.h"
#include "types/game.h"
#include "src/seg2/object_name_table.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/route_map.h"
#include "types/level_table.h"
#include "types/level_slot_flags.h"
#include "types/route.h"
#include "types/round_clock.h"
#include "types/tutorial.h"
#include "types/game_settings.h"
#include "types/game_object.h"
#include "types/scripted_object.h"
#include "types/player.h"
#include "types/object_name_table.h"
#include "types/object_desc_db.h"
#include "types/object_table.h"
#include "types/game_object_manager.h"
#include "types/ui_manager.h"
#include "types/text_renderer.h"
#include "types/camera_rig.h"
#include "types/camera/n64_camera.h"
#include "types/gol_transform_base.h"
#include "types/gol_model_entity.h"
#include "types/world_object.h"
#include "types/track_obj.h"
#include "types/render/gol_render_device.h"
#include "types/unk_800F1B78_props.h"
#include "types/gol_bin_parser.h"
#include "types/gol_stream.h"
#include "types/app.h"
#include "src/main/math.h"
#include "src/main/game_context.h"
#include "src/main/name_utils.h"
#include "src/main/gol_stream.h"
#include "src/seg2/level_table.h"
#include "src/seg2/round_clock.h"
#include "src/seg2/tutorial.h"
#include "src/seg2/game_settings.h"
#include "src/seg2/player.h"
#include "src/seg2/camera_rig.h"
#include "src/seg2/text_renderer.h"

// The render device (N64App::unk78).
static inline GolRenderDevice* renderDevice() {
    return (GolRenderDevice*)gGameContextPtr->unk48->unk78;
}

// GameSubContext 0x188: the map's rotation (an angle about z).
static inline f32 mapAngle(GameSubContext* sub) {
    return *(f32*)&sub->unk188;
}

// The houses' offset on the map screen (RouteMap 0x648, 0x64C).
static inline f32* mapOffset(RouteMap* map) {
    return (f32*)&map->pad647[1];
}

// The house slots of the current level's progress record.
static inline LevelSlotFlags_Slot* houseSlots() {
    char name[8];
    Name8_Copy(name, gGameSubContext->unk17C);
    return gGameSubContext->unk98[gLevelTable->findIndex(name)].slots.slots;
}

INCLUDE_RODATA("src/seg2/route_map", D_800B6990);

#ifdef NON_MATCHING
// The houses' states from the level's progress record (slot flag 30): with `start`, into unk70
// and shown, then the route's subscriber counts; else into unkE8 and shown.
void RouteMap::loadHouseStates(s32 start) {  // differs: register allocation of the two loops
    LevelSlotFlags_Slot* slots = houseSlots();
    s32 n = count;
    s32 i;
    s32 v;
    if (start) {
        for (i = 0; i < n; i++) {
            v = slots[i].unkBit30;
            unk70[i] = v;
            shown[i] = v;
        }
        Route* route = gRoute;
        route->updateStats();
        Route* r = gRoute;
        shownCount = route->subscribers;
        r->updateStats();
        unk645 = 0;
        unk646 = 0;
        unk644 = r->deliveredSubs;
        return;
    }
    for (i = 0; i < n; i++) {
        v = slots[i].unkBit30;
        unkE8[i] = v;
        shown[i] = v;
    }
}
#else
INCLUDE_ASM("src/seg2/route_map", loadHouseStates__8RouteMapl);
#endif

#ifdef NON_MATCHING
// Draws the map model (unk8) with the map camera, turned by the map's angle about its up axis.
void RouteMap::drawMap() {  // differs: matches; parked with its 1.0f literal, which lies in the D_800B6990 stub
    Vec3f axis;
    Vec3f dir;
    Vec3f rotated;
    Vec3f up;
    WorldObject* obj = unk8->obj;
    setMapCamera();
    axis.x = 0.0f;
    axis.y = 0.0f;
    axis.z = 1.0f;
    f32 angle = mapAngle(gGameSubContext);
    obj->obj->entity->getAxes(&dir, &up);
    vec3_rotate_axis_angle(&dir, &rotated, &up, angle);
    obj->obj->entity->setOrientation(&rotated, &up);
    renderDevice()->drawModel(obj->obj->entity);
    obj->obj->entity->setOrientation(&dir, &up);
}
#else
INCLUDE_ASM("src/seg2/route_map", drawMap__8RouteMap);
#endif

INCLUDE_RODATA("src/seg2/route_map", sMapCameraUp);

#ifdef NON_MATCHING
// Points the screen camera straight down at the map (GameSubContext 0x18C), far clip 3000.
void setMapCamera(void) {  // differs: the two globals load in swapped registers
    Vec3f eye;
    Vec3f target;
    Vec3f up;
    GolRenderDevice* device;
    N64Camera* camera;
    camera = gCameraRig->unkC;
    device = renderDevice();
    memset(&target, 0, sizeof(target));
    up = sMapCameraUp;
    eye = *(Vec3f*)&gGameSubContext->unk18C;
    target.x = eye.x;
    target.y = eye.y;
    camera->lookAt((f32*)&eye, (f32*)&target, (f32*)&up);
    camera->farClip = 3000.0f;
    camera->flags |= 2;
    device->setCamera(camera);
    device->applyCamera();
}
#else
INCLUDE_ASM("src/seg2/route_map", setMapCamera);
#endif

INCLUDE_RODATA("src/seg2/route_map", sMapCameraEye);

INCLUDE_RODATA("src/seg2/route_map", sMapCameraTarget);

#ifdef NON_MATCHING
// Whether a house still waits for its paper: a subscriber not delivered to and not hit.
static inline s32 isWaiting(House* h) {
    s32 r = FALSE;
    if (h->subscriber != 0) {
        s32 done = FALSE;
        if (h->delivered != 0 || h->bonus != 0) {
            done = TRUE;
        }
        if (!done) {
            r = TRUE;
        }
    }
    return r;
}

// The nearest house to `pos` that still waits for its paper (map->nearest, -1 if none).
void updateNearest(RouteMap* map, Vec3f* pos) {  // differs: loop layout and registers, one instruction short
    s32 i = 0;
    u32 n = gUiManager->getHouseCount(gGameSubContext->unk17C);
    if (n == 0) {
        map->nearest = -1;
        return;
    }
    Route* route = gRoute;
    f32 best = 1000000.0f;
    House* h = route->getHouse(0);
    for (s32 k = 0; k < (s32)n; k++) {
        if (isWaiting(h)) {
            f32 dx = pos->x - map->houses[i].x;
            f32 dy = pos->y - map->houses[i].y;
            f32 dz = pos->z - map->houses[i].z;
            f32 d = dx * dx + dy * dy + dz * dz;
            if (d < best && isWaiting(h)) {
                best = d;
                map->nearest = i;
            }
        }
        i++;
        if (i < (s32)n) {
            h = route->getHouse(i);
        }
    }
}
#else
INCLUDE_ASM("src/seg2/route_map", updateNearest);
#endif

#ifdef NON_MATCHING
// The heading of a vector in the xy plane (atan of y/x, by quadrant).
static inline f32 heading(f32 x, f32 y) {
    if (x == 0.0f) {
        if (y > 0.0f) {
            return 1.5707964f;
        }
        return -1.5707964f;
    }
    if (x > 0.0f) {
        return atanf(y / x);
    }
    return 3.1415927f - atanf(y / -x);
}

// Draws the "RRAR" arrow at the screen's corner, pointing from the player to the nearest house
// relative to the camera's heading.
void drawArrow(RouteMap* map, GolRenderDevice* device) {  // differs: frame layout and scheduling, 3 instructions short
    Vec3f dir;
    Vec3f up;
    Vec3f pos;
    Vec3f target;
    Vec3f axes;
    Vec3f rotated;
    Vec3f axisUp;
    Vec3f corner;
    gPlayer->getOrientation(&dir, &up);
    pos = gPlayer->pos;
    if (dir.x != 0.0f) {
        f32 x = dir.x;
        if (!(x > 0.0f)) {
            x = -x;
        }
        atanf(dir.y / x);
    }
    gCameraRig->unk8->node->getForward((f32*)&dir);
    f32 camHeading = heading(dir.x, dir.y);
    target.x = 0.0f;
    target.y = 0.0f;
    target.z = 0.0f;
    if (map->nearest != -1) {
        target.x = map->houses[map->nearest].x;
        dir.x = target.x - pos.x;
        target.y = map->houses[map->nearest].y;
        dir.y = target.y - pos.y;
        target.z = map->houses[map->nearest].z;
        dir.z = target.z - pos.z;
        f32 houseHeading = heading(dir.x, dir.y);
        GameObject* arrow = gObjectNameTable->find("RRAR");
        corner = D_800B69D0;
        arrow->obj->obj->entity->getAxes(&axes, &axisUp);
        vec3_rotate_axis_angle(&axes, &rotated, &axisUp, (camHeading - houseHeading) - 1.5707964f);
        f32 scale = arrow->getScale();
        arrow->appear();
        arrow->moveTo(&corner, 1);
        arrow->obj->obj->entity->setOrientation(&rotated, &axisUp);
        arrow->setScale(scale * 0.5f);
        arrow->render();
        arrow->obj->obj->entity->setOrientation(&axes, &axisUp);
        arrow->setScale(scale);
        arrow->disappear();
    }
}
#else
INCLUDE_ASM("src/seg2/route_map", drawArrow);
#endif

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

#ifdef NON_MATCHING
// Draws the houses on the map screen ("SBHP" shown, "SBNO" not; shown ones blink while unk44 or
// unk48 is set), then the player's icon.
void drawHouses(RouteMap* map) {  // differs: frame layout and scheduling, 3 instructions longer
    Vec3f screen;
    Vec3f eye;
    Vec3f axis;
    char name[8];
    Vec3f target;
    Vec3f up;
    Vec3f fwd;
    Vec3f fup;
    Vec3f eye2;
    Vec3f world;
    GameSubContext* sub = gGameSubContext;
    Name8_Copy(name, sub->unk17C);
    gLevelTable->findIndex(name);
    gTextRenderer->scale = 0.5f;
    N64Camera* camera = gCameraRig->unk8;
    ObjectNameTable* names = gObjectNameTable;
    target.x = 0.0f;
    target.y = 0.0f;
    target.z = 0.0f;
    up.y = 0.0f;
    up.z = 0.0f;
    up.x = 1.0f;
    eye = *(Vec3f*)sub->pad198;
    camera->lookAt((f32*)&eye, (f32*)&target, (f32*)&up);
    camera->farClip = 3000.0f;
    camera->flags |= 2;
    camera->node->getForwardUp((f32*)&fwd, (f32*)&fup);
    camera->node->setForwardUp((f32*)&fwd, (f32*)&fup);
    camera->flags |= 1;
    eye2 = *(Vec3f*)sub->pad198;
    LevelTable* table = gLevelTable;
    s32 n = map->count;
    if (table->levels[sub->unkE4]->unk24 != 0) {
        n = 0;
    }
    gUiManager->getHouseCount(sub->unk17C);
    for (s32 i = 0; i < n; i++) {
        GameObject* icon = names->find(map->shown[i] ? "SBHP" : "SBNO");
        world.x = map->houses[i].x + mapOffset(map)[0];
        world.y = map->houses[i].y + mapOffset(map)[1];
        world.z = map->houses[i].z;
        camera->update();
        camera->worldToScreen((f32*)&world, (f32*)&screen);
        map->toMapFrame(&screen, &screen);
        axis.x = 0.0f;
        axis.y = 0.0f;
        axis.z = 1.0f;
        vec3_rotate_axis_angle(&screen, &screen, &axis, mapAngle(sub));
        icon->appear();
        icon->moveTo(&screen, 1);
        if (!map->shown[i]) {
            icon->render();
        } else if (map->unk44 != 0) {
            if (map->unk4C != 0) {
                icon->render();
            }
        } else if (map->unk48 != 0 && map->unk50 == 0) {
            if (map->unk70[i] != 0) {
                icon->render();
            }
        } else {
            icon->render();
        }
        icon->disappear();
    }
    drawPlayerIcon(map, table, camera);
}
#else
INCLUDE_ASM("src/seg2/route_map", drawHouses);
#endif

INCLUDE_RODATA("src/seg2/route_map", D_800B6AD8);

#ifdef NON_MATCHING
// Draws the player's face ("BFAC" boy, "GFAC" girl) on the map screen while unk58 blinks on,
// except in kind-7 levels.
void drawPlayerIcon(RouteMap* map, LevelTable* table, N64Camera* camera) {  // differs: frame layout and scheduling, 2 instructions short
    Vec3f screen;
    Vec3f world;
    Vec3f axis;
    Vec3f eye;
    GameSubContext* sub = gGameSubContext;
    if (table->levels[sub->unkE4]->unk24 != 7) {
        world.x = map->unk30 + mapOffset(map)[0];
        world.y = map->unk34 + mapOffset(map)[1];
        world.z = map->unk38;
        camera->worldToScreen((f32*)&world, (f32*)&screen);
        map->toMapFrame(&screen, &screen);
        axis = D_800B6AD8;
        eye = *(Vec3f*)sub->pad198;
        vec3_rotate_axis_angle(&screen, &screen, &axis, mapAngle(gGameSubContext));
        GameObject* face = gObjectNameTable->find(gGameSettings->unk18 == 0 ? "BFAC" : "GFAC");
        if (map->unk58 != 0) {
            screen.z += 1.375f;
            face->appear();
            face->moveTo(&screen, 1);
            face->render();
            face->disappear();
        }
    }
}
#else
INCLUDE_ASM("src/seg2/route_map", drawPlayerIcon);
#endif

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

#ifdef NON_MATCHING
// Takes the level's placement from the start object (GameSubContext::unk110's props): the map
// camera's eye (0x18C) and angle (0x188), 0x1A4, the houses' offset and the map screen eye
// (0x198).
void RouteMap::applyLevelPlacement() {  // differs: saved registers swapped, one instruction short
    Vec3f v;
    f32 offset[2];
    ObjectRecord_Props4* props =
        (ObjectRecord_Props4*)gObjectNameTable->find(gGameSubContext->unk110)->props;
    props->getStartPos(&v);
    *(Vec3f*)&gGameSubContext->unk18C = v;
    *(f32*)&gGameSubContext->unk188 = props->unk88.x;
    v = props->unk94;
    *(Vec3f*)&gGameSubContext->unk1A4 = v;
    offset[0] = props->unk88.y;
    offset[1] = props->unk88.z;
    mapOffset(this)[0] = offset[0];
    mapOffset(this)[1] = offset[1];
    v = *(Vec3f*)&props->unkA4;
    *(Vec3f*)gGameSubContext->pad198 = v;
}
#else
INCLUDE_ASM("src/seg2/route_map", applyLevelPlacement__8RouteMap);
#endif

INCLUDE_RODATA("src/seg2/route_map", D_800B6D28);

INCLUDE_RODATA("src/seg2/route_map", D_800B6D30);

INCLUDE_RODATA("src/seg2/route_map", D_800B6D3C);

INCLUDE_ASM("src/seg2/route_map", loadHouses__8RouteMap);

INCLUDE_ASM("src/seg2/route_map", updateMarkerKeys);

INCLUDE_ASM("src/seg2/route_map", update__8RouteMapUl);

#ifdef NON_MATCHING
// Every 100 ms flips the fast blink (unk40); while the round runs, finds the house nearest the
// player and, in the tutorial, starts step 9 (or 7) within 40 units of it.
void checkNearHouse(RouteMap* map, s32 dt) {  // differs: 4 instructions short: the distance test and tutorial steps lay out differently
    Vec3f pos;
    sFastBlinkTime += dt;
    if (sFastBlinkTime >= 100) {
        sFastBlinkTime = 0;
        map->unk40 = map->unk40 == 0;
    }
    GameSettings* settings = gGameSettings;
    if (gUiManager->unk74 == 0 && gRoundClock->running != 0 && gUiManager->unkB4 == 0) {
        pos = gPlayer->pos;
        updateNearest(map, &pos);
        if (settings->unkA8 != 0 && map->nearest != -1) {
            f32 dx = pos.x - map->houses[map->nearest].x;
            f32 dy = pos.y - map->houses[map->nearest].y;
            f32 dz = pos.z - map->houses[map->nearest].z;
            if (!(dx * dx + dy * dy + dz * dz > 1600.0f)) {
                if (settings->unkB0 == 0) {
                    gTutorial->startStep(9);
                } else if (settings->unkAC == 0) {
                    gTutorial->startStep(7);
                }
            }
        }
    }
}
#else
INCLUDE_ASM("src/seg2/route_map", checkNearHouse);
#endif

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

// unk4F8: whether each house is a damaged subscriber.
void RouteMap::func_800E32B0() {
    Route* route = gRoute;
    for (u32 i = 0; i < count; i++) {
        House* h = route->getHouse(i);
        s32 lost = FALSE;
        if (h->damaged != 0) {
            lost = h->subscriber != 0;
        }
        if (lost) {
            unk4F8[i] = 1;
        } else {
            unk4F8[i] = 0;
        }
    }
}

// unk480: each house's delivery: 1 hit (bonus), 2 not delivered, 0 delivered.
void RouteMap::func_800E334C() {
    Route* route = gRoute;
    for (u32 i = 0; i < count; i++) {
        House* h = route->getHouse(i);
        if (h->bonus != 0) {
            unk480[i] = 1;
        } else if (h->delivered != 0) {
            unk480[i] = 0;
        } else {
            unk480[i] = 2;
        }
    }
}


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

#ifdef NON_MATCHING
// The house of the "HVhers3" object (its first), then the nearest shown one.
void findHersHouse(RouteMap* map) {  // differs: matches; parked: "HVhers3" is first emitted by loadHouses (asm)
    char name[8];
    GameObject* obj = (GameObject*)map->unk3C;
    if (obj != NULL) {
        map->houses[0] = obj->pos;
    } else {
        ObjectDescDb* db = gObjectDescDb;
        Name8_Copy(name, "HVhers3");
        obj = db->getObject(name, 0);
        map->unk3C = obj;
        if (obj != NULL) {
            map->houses[0] = obj->pos;
            map->shown[0] = 1;
            map->count = 1;
        }
    }
    if (map->unk60 != 0) {
        map->nearest = -1;
        if (map->shown[0] != 0) {
            map->nearest = 0;
        }
    }
}
#else
INCLUDE_ASM("src/seg2/route_map", findHersHouse);
#endif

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

#ifdef NON_MATCHING
// Reads three floats (section 0x2F) from `LEVELS\<level>.scb` into unk30..unk38.
void readScbFloats(RouteMap* map) {  // differs: matches; parked with its strings, which lie in stubs after loadHouses' literals
    char path[0x20];
    GolStream::setCurrentDir("GameData");
    GolBinParser parser;
    char* level = gGameSubContext->unk17C;
    sprintf(path, "LEVELS\\%s.scb", level);
    parser.selectDriver(path);
    if (parser.nextToken() == 0x2F) {
        map->unk30 = parser.readFloat();
        map->unk34 = parser.readFloat();
        map->unk38 = parser.readFloat();
    }
    parser.close();
}
#else
INCLUDE_ASM("src/seg2/route_map", readScbFloats);
#endif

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

#ifdef NON_MATCHING
// Places the one house of the "HVhers3" object.
void RouteMap::placeHersHouse(s32 arg) {  // differs: matches; parked: "HVhers3" is first emitted by loadHouses (asm)
    char name[8];
    ObjectDescDb* db = gObjectDescDb;
    Name8_Copy(name, "HVhers3");
    GameObject* obj = db->getObject(name, 0);
    unk3C = obj;
    if (obj != NULL) {
        houses[0] = obj->pos;
        shown[0] = 1;
        count = 1;
    }
}
#else
INCLUDE_ASM("src/seg2/route_map", placeHersHouse__8RouteMapl);
#endif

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

// Draws the map, the player's place on it and the houses.
void RouteMap::drawScreen() {
    Vec3f screen;
    drawMap();
    gCameraRig->unkC->worldToScreen(&unk30, (f32*)&screen);
    toMapFrame(&screen, &screen);
    gUiManager->setHudCamera();
    drawHouses(this);
    gUiManager->setHudCamera();
}

// Draws the arrow to the nearest house.
void drawPointer(RouteMap* map) {
    drawArrow(map, renderDevice());
}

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

// Collects the game objects that mark houses (flag bit 5 and variable 0x41).
void RouteMap::collectMarkers(s32 arg) {
    GameObjectManager* mgr = gGameObjectManager;
    s32 n = 0;
    markerCount = 0;
    for (s32 i = 0; i < (s32)mgr->getCount(); i++) {
        GameObject* obj = mgr->getItem(i);
        if (((u32)obj->flags >> 5) & 1) {
            if (((ScriptedObject*)obj)->hasVar(0x41)) {
                markers[n] = (ScriptedObject*)obj;
                n++;
            }
        }
    }
    markerCount = n;
    count = markerCount;
}

void RouteMap::drawModel() {
    unk8->render();
}

// Gives the render device the screen camera back.
void resetCamera(void) {
    GolRenderDevice* device = renderDevice();
    device->setCamera(gCameraRig->unkC);
    device->applyCamera();
}

INCLUDE_RODATA("src/seg2/route_map", D_800B6D94);

#ifdef NON_MATCHING
// Points the screen camera at the map model from its fixed place, far clip 3000.
void setScreenCamera(void) {  // differs: not compared in detail
    Vec3f eye = sMapCameraEye;
    Vec3f target = sMapCameraTarget;
    Vec3f up = sMapCameraUp;
    N64Camera* camera = gCameraRig->unkC;
    GolRenderDevice* device = renderDevice();
    camera->lookAt((f32*)&eye, (f32*)&target, (f32*)&up);
    camera->farClip = 3000.0f;
    camera->flags |= 2;
    device->setCamera(camera);
    device->applyCamera();
}
#else
INCLUDE_ASM("src/seg2/route_map", setScreenCamera);
#endif

#ifdef NON_MATCHING
// Draws the map's model (unk4) with the screen camera.
void drawMapModel(RouteMap* map) {  // differs: the device is loaded into $a0, not $a2
    WorldObject* obj = map->unk4->obj;
    setScreenCamera();
    GolRenderDevice* device = renderDevice();
    device->drawModel(obj->obj->entity);
}
#else
INCLUDE_ASM("src/seg2/route_map", drawMapModel);
#endif

// unkE8: each house's subscriber flag (slot flag 30) from the level's progress record.
void RouteMap::loadSubscriberStates() {
    LevelSlotFlags_Slot* slots = houseSlots();
    u8 n = count;
    for (s32 i = 0; i < n; i++) {
        unkE8[i] = slots[i].unkBit30;
    }
}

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
