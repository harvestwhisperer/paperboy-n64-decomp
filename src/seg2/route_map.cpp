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
#include "src/seg2/object_record_list.h"
#include "types/object_record_list.h"
#include "ids/tokens/scb.h"
#include "ids/tokens/obb.h"

RouteMap* gRouteMap = NULL;
s32 sFastBlinkTime = 0;
s32 sSlowBlinkTime = 0;

// The squared distance between two points.
static inline f32 vec3_distSq(Vec3f* a, Vec3f* b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;
    return dx * dx + dy * dy + dz * dz;
}

static inline ObjectNameTable* itemNames() {
    return gObjectNameTable;
}

static inline GameSubContext* subContext() {
    return gGameSubContext;
}

// The camera node's forward and up vectors.
static inline void getForwardUp(N64Camera* camera, Vec3f* fwd, Vec3f* up) {
    camera->node->getForwardUp((f32*)fwd, (f32*)up);
}

static inline void setForwardUp(N64Camera* camera, Vec3f* fwd, Vec3f* up) {
    camera->node->setForwardUp((f32*)fwd, (f32*)up);
}

static inline void expectCloseBrace(GolFileParser* parser) {
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

static inline s32 levelOf(GameSubContext* sub) {
    return sub->levelIndex;
}

// A level's name without its extension.
static inline void levelName(LevelInfo* level, char* out) {
    Name8_ToBaseName(out, level->name);
}

static inline N64Camera* screenCamera() {
    return gCameraRig->unkC;
}

// The render device (N64App::unk78).
static inline GolRenderDevice* renderDevice() {
    return (GolRenderDevice*)gGameContextPtr->unk48->unk78;
}

// GameSubContext 0x188: the map's rotation (an angle about z).
static inline f32 mapAngle(GameSubContext* sub) {
    return *(f32*)&sub->unk188;
}

// The houses' offset on the map screen (RouteMap 0x648, 0x64C).
#define MAP_OFFSET(map) ((Vec2f*)&(map)->pad647[1])

// The current level's progress record.
static inline LevelRecord* levelRecord() {
    char name[8];
    Name8_Copy(name, gGameSubContext->unk17C);
    return &gGameSubContext->unk98[gLevelTable->findIndex(name)];
}

// An unused "NULL" of a header's inline function.
static inline const char* nullName() {
    return "NULL";
}

RouteMap::RouteMap() {
    gRouteMap = this;
    unk54 = 1;
    unk58 = 1;
    unk4C = 1;
    unk50 = 1;
    unk4 = NULL;
    unk8 = NULL;
    playerMarkX = 0.0f;
    playerMarkY = 0.0f;
    playerMarkZ = 0.0f;
    unk3C = NULL;
    unk44 = 0;
    unk48 = 0;
    nearest = -1;
}

RouteMap::~RouteMap() {
    gRouteMap = NULL;
}

// The level's placement in the sub-context: the map camera's eye, the houses' place, the map screen's eye.
static inline Vec3f* mapEye(GameSubContext* sub) {
    return (Vec3f*)&sub->unk18C;
}

static inline Vec3f* mapPlace(GameSubContext* sub) {
    return (Vec3f*)&sub->unk1A4;
}

static inline Vec3f* screenEye(GameSubContext* sub) {
    return (Vec3f*)sub->pad198;
}

// The houses' states from the level's progress record (slot flag 30): with `start`, into unk70
// and shown, then the route's subscriber counts; else into unkE8 and shown.
void RouteMap::loadHouseStates(s32 start) {
    char name[8];
    Name8_Copy(name, gGameSubContext->unk17C);
    LevelRecord* rec = &gGameSubContext->unk98[gLevelTable->findIndex(name)];
    s32 n = count;
    s32 i;
    LevelSlotFlags_Slot* slots;
    if (start) {
        slots = rec->slots.slots;
        s32 k;
        for (k = 0; k < n; k++) {
            shown[k] = unk70[k] = slots[k].unkBit30;
        }
        Route* route = gRoute;
        route->updateStats();
        Route* r = gRoute;
        shownCount = route->subscribers;
        r->updateStats();
        unk644 = r->deliveredSubs;
        unk645 = 0;
        unk646 = 0;
        return;
    }
    slots = rec->slots.slots;
    for (i = 0; i < n; i++) {
        shown[i] = unkE8[i] = slots[i].unkBit30;
    }
}

// Draws the map model (unk8) with the map camera, turned by the map's angle about its up axis.
void RouteMap::drawMap() {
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

// Points the screen camera straight down at the map (GameSubContext 0x18C), far clip 3000.
void setMapCamera(void) {
    Vec3f eye;
    Vec3f target;
    GolRenderDevice* device = renderDevice();
    N64Camera* camera = screenCamera();
    memset(&target, 0, sizeof(target));
    Vec3f up = { 1.0f, 0.0f, 0.0f };
    eye = *mapEye(subContext());
    target.x = eye.x;
    target.y = eye.y;
    camera->lookAt((f32*)&eye, (f32*)&target, (f32*)&up);
    camera->farClip = 3000.0f;
    camera->flags |= 2;
    device->setCamera(camera);
    device->applyCamera();
}

// Points the screen camera at the map model from its fixed place, far clip 3000.
static inline void aimScreenCamera() {
    Vec3f eye = { 500.0f, -600.0f, 2300.0f };
    Vec3f target = { 500.0f, -600.0f, 0.0f };
    Vec3f up = { 1.0f, 0.0f, 0.0f };
    GolRenderDevice* device = renderDevice();
    N64Camera* camera = gCameraRig->unkC;
    camera->lookAt((f32*)&eye, (f32*)&target, (f32*)&up);
    camera->farClip = 3000.0f;
    camera->flags |= 2;
    device->setCamera(camera);
    device->applyCamera();
}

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
void updateNearest(RouteMap* map, Vec3f* pos) {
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
            f32 d = vec3_distSq(pos, &map->houses[i]);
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
void drawArrow(RouteMap* map, GolRenderDevice* device) {
    Vec3f axis;
    Vec3f dir;
    Vec3f up;
    Vec3f pos;
    Vec3f target;
    Vec3f axes;
    Vec3f rotated;
    Vec3f axisUp;
    gPlayer->getOrientation(&dir, &up);
    pos = gPlayer->pos;
    heading(dir.x, dir.y); // the player's; not used
    gCameraRig->unk8->node->getForward((f32*)&dir);
    f32 angle = heading(dir.x, dir.y);
    target.x = 0.0f;
    target.y = 0.0f;
    target.z = 0.0f;
    if (map->nearest != -1) {
        target.x = map->houses[map->nearest].x;
        target.y = map->houses[map->nearest].y;
        target.z = map->houses[map->nearest].z;
        dir.x = target.x - pos.x;
        dir.y = target.y - pos.y;
        dir.z = target.z - pos.z;
        f32 houseHeading = heading(dir.x, dir.y);
        angle = angle - houseHeading - 1.5707964f;
        axis.x = 0.0f;
        axis.y = 0.0f;
        axis.z = 1.0f;
        GameObject* arrow = gObjectNameTable->find("RRAR");
        Vec3f corner = { -10.0f, -8.0f, 0.0f };
        arrow->obj->obj->entity->getAxes(&axes, &axisUp);
        vec3_rotate_axis_angle(&axes, &rotated, &axisUp, angle);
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

// Draws each house's marker on the mini map as a quad of two screen triangles: grey for a house
// not on the route (bonus levels), green for a subscriber still waiting, blue for one served;
// subscribers and served houses only while GameSubContext 0x5E4 / 0x5E8 allow.
void drawMarkers(RouteMap* map, s32 running) {
    Vec3f screen;
    Vec2f st;
    ScreenVertex v[4];
    House* house = NULL;
    s32 debug = FALSE; // marks the houses with an "x"
    ColorRGBA blue = { 0, 0, 0xFF, 0xFF };
    ColorRGBA green = { 0, 0xFF, 0, 0xFF };
    ColorRGBA grey = { 0x5A, 0x5A, 0x5A, 0xFF };
    Vec3f offset;
    s32 onRoute;
    Route* route;
    TextRenderer* text;
    GolRenderDevice* device = renderDevice();
    text = gTextRenderer;
    onRoute = TRUE;
    gTextRenderer->unkC = 1;
    GameSubContext* sub = gGameSubContext;
    text->scale = 0.6f;
    s32 kind = gLevelTable->levels[sub->levelIndex]->kind;
    route = gRoute;
    if (kind == 2 || kind == 4 || sub->levelIndex == 0x18) {
        onRoute = FALSE;
    }
    st.x = 0.0f;
    st.y = 0.0f;
    *(Vec2f*)&v[0].s = st;
    *(Vec2f*)&v[1].s = st;
    *(Vec2f*)&v[2].s = st;
    *(Vec2f*)&v[3].s = st;
    aimScreenCamera();
    offset = *(Vec3f*)&sub->unk1A4;
    for (s32 i = 0; i < map->count; i++) {
        Vec3f world;
        Vec3f axis;
        memset(&world, 0, sizeof(world));
        s32 show = TRUE;
        if (onRoute) {
            house = route->getHouse(i);
        }
        N64Camera* cam = gCameraRig->unkC;
        screen.x = map->houses[i].x;
        screen.y = map->houses[i].y;
        screen.z = map->houses[i].z;
        axis.x = 0.0f;
        axis.y = 0.0f;
        axis.z = 1.0f;
        vec3_rotate_axis_angle(&screen, &screen, &axis, mapAngle(sub));
        world.z = screen.z;
        world.x = screen.x + offset.x;
        world.y = screen.y + offset.y;
        cam->worldToScreen((f32*)&world, (f32*)&screen);
        v[0].x = screen.x - (f32)map->unk24 * 0.5f;
        v[0].y = screen.y - (f32)map->unk28 * 0.5f;
        v[0].z = 1.0f;
        v[1].x = screen.x + (f32)map->unk24 * 0.5f;
        v[1].y = screen.y - (f32)map->unk28 * 0.5f;
        v[1].z = 1.0f;
        v[2].x = screen.x - (f32)map->unk24 * 0.5f;
        v[2].y = screen.y + (f32)map->unk28 * 0.5f;
        v[2].z = 1.0f;
        v[3].x = screen.x + (f32)map->unk24 * 0.5f;
        v[3].y = screen.y + (f32)map->unk28 * 0.5f;
        v[3].z = 1.0f;
        ColorRGBA* color = &grey;
        s32 blink = FALSE;
        if (onRoute) {
            if (house->subscriber != 0) {
                s32 served = blink;
                if (house->delivered != 0 || house->bonus != 0) {
                    served = TRUE;
                }
                if (served) {
                    color = &grey;
                    show = sub->unk5E8;
                } else {
                    color = &green;
                }
            } else {
                show = sub->unk5E4;
            }
        } else {
            color = &blue;
        }
        v[0].color = *color;
        v[1].color = *color;
        v[2].color = *color;
        v[3].color = *color;
        if ((onRoute || map->shown[i] != 0) && show) {
            if (!blink || map->unk40 != 0) {
                // Two nested macros in the original: their loops decide which variables get registers.
                do {
                    do {
                        device->drawScreenTriangle(&v[0], &v[1], &v[2], NULL);
                        device->drawScreenTriangle(&v[1], &v[3], &v[2], NULL);
                    } while (0);
                } while (0);
            }
            if (debug) {
                map->toMapFrame(&screen, &screen);
                gUiManager->setHudCamera();
                text->draw("x", gObjectNameTable->find("DUMY"), screen.x, screen.y, 0.0f);
            }
        }
    }
}

// Draws "TEXT" over the map screen, then again for each damaged subscriber.
void drawMarkerText(RouteMap* map) {
    Vec3f screen;
    memset(&screen, 0, sizeof(screen));
    Vec3f eye = { 500.0f, -600.0f, 2300.0f };
    Vec3f target = { 500.0f, -600.0f, 0.0f };
    Vec3f up = { 1.0f, 0.0f, 0.0f };
    Vec3f offset;
    Vec3f world;
    N64Camera* camera = gCameraRig->unkC;
    TextRenderer* text = gTextRenderer;
    Route* route = gRoute;
    GameSubContext* sub = gGameSubContext;
    camera->lookAt((f32*)&eye, (f32*)&target, (f32*)&up);
    camera->farClip = 3000.0f;
    camera->flags |= 2;
    gUiManager->setHudCamera();
    GameObject* dummy = gObjectNameTable->find("DUMY");
    text->unkC = 1;
    text->unk14 = 5;
    text->scale = 1.5f;
    text->draw("TEXT", dummy, 0.0f, 0.0f, 1.5f);
    offset = *(Vec3f*)&sub->unk1A4;
    for (s32 i = 0; i < map->count; i++) {
        memset(&world, 0, sizeof(world));
        House* h = route->getHouse(i);
        world.x = map->houses[i].x + offset.x;
        world.y = map->houses[i].y + offset.y;
        world.z = map->houses[i].z;
        camera->worldToScreen((f32*)&world, (f32*)&screen);
        map->toMapFrame(&screen, &screen);
        s32 damaged = FALSE;
        if (h->subscriber != 0) {
            damaged = h->damaged != 0;
        }
        if (damaged) {
            text->draw("TEXT", dummy, 0.0f, 0.0f, 1.5f);
        }
    }
}

// Draws the mini map: the map model with the screen camera, the player's arrow (a screen triangle
// turned by the player's heading, a quarter turn more in levels 0x15 and 0x16) and, in levels
// with a route or bonus houses, the markers.
void drawMiniMap(RouteMap* map) {
    Vec3f screen;
    ColorRGBA blue = { 0, 0, 0xFF, 0xFF };
    ColorRGBA white = { 0xFF, 0xFF, 0xFF, 0xFF };
    Vec2f st;
    ScreenVertex v[4];
    Vec3f dir;
    Vec3f up;
    Vec3f pos;
    Vec3f axis;
    Vec3f offset;
    memset(&st, 0, sizeof(st));
    memset(&offset, 0, sizeof(offset));
    GolRenderDevice* device = renderDevice();
    N64Camera* camera = gCameraRig->unkC;
    GameSubContext* sub = gGameSubContext;
    Player* player = gPlayer;
    WorldObject* obj = map->unk4->obj;
    setScreenCamera(map);
    renderDevice()->drawModel(obj->obj->entity);
    *(Vec2f*)&v[0].s = st;
    *(Vec2f*)&v[1].s = st;
    *(Vec2f*)&v[2].s = st;
    *(Vec2f*)&v[3].s = st;
    player->getOrientation(&dir, &up);
    pos = player->pos;
    axis.x = 0.0f;
    axis.y = 0.0f;
    axis.z = 1.0f;
    f32 turn = mapAngle(sub);
    offset = *(Vec3f*)&sub->unk1A4;
    pos.x += offset.x;
    pos.y += offset.y;
    vec3_rotate_axis_angle(&pos, &pos, &axis, turn);
    camera->worldToScreen((f32*)&pos, (f32*)&screen);
    map->func_800E38A8(&screen, &screen);
    v[0].color = white;
    v[1].color = white;
    v[2].color = white;
    v[3].color = blue;
    v[0].x = -map->unk1C;
    v[0].y = map->unk20;
    v[0].z = 0.0f;
    v[1].x = 0.0f;
    v[1].y = -map->unk20;
    v[1].z = 0.0f;
    v[2].x = map->unk1C;
    v[2].y = map->unk20;
    v[2].z = 0.0f;
    f32 angle = heading(dir.x, dir.y);
    s32 turned = levelOf(sub) == 0x15 || levelOf(sub) == 0x16;
    if (turned) {
        angle -= 1.5707964f;
    }
    axis.x = 0.0f;
    axis.y = 0.0f;
    axis.z = 1.0f;
    vec3_rotate_axis_angle((Vec3f*)&v[0], (Vec3f*)&v[0], &axis, angle);
    vec3_rotate_axis_angle((Vec3f*)&v[1], (Vec3f*)&v[1], &axis, angle);
    vec3_rotate_axis_angle((Vec3f*)&v[2], (Vec3f*)&v[2], &axis, angle);
    v[0].x += screen.x;
    v[0].y += screen.y;
    v[1].x += screen.x;
    v[1].y += screen.y;
    v[2].x += screen.x;
    v[2].y += screen.y;
    device->drawScreenTriangle(&v[0], &v[1], &v[2], NULL);
    s32 kind = gLevelTable->levels[sub->levelIndex]->kind;
    if (kind == 2 || kind == 4 || kind == 0 || sub->levelIndex == 0x18) {
        drawMarkers(map, gRoundClock->running);
    }
}

// Draws the map's legend: the "SBNO", "SBHP", "SBAN" and "PAPR" icons with "NON SUBSCRIBER",
// "HAPPY", "ANGRY" and "DELIVERED".
void drawLegend(void) {
    Vec3f pos;
    ObjectNameTable* names = gObjectNameTable;
    TextRenderer* text = gTextRenderer;
    text->scale = 0.9f;
    text->unk14 = 1;
    text->unkC = 0;
    pos.x = -12.0f;
    pos.y = 5.0f;
    pos.z = 0.0f;
    GameObject* icon = names->find("SBNO");
    icon->appear();
    icon->moveTo(&pos, 1);
    icon->render();
    icon->disappear();
    text->drawShadowed("NON SUBSCRIBER", icon, 8.0f, 0.0f, 0.5f);
    pos.y = 3.5f;
    icon = names->find("SBHP");
    icon->appear();
    icon->moveTo(&pos, 1);
    icon->render();
    icon->disappear();
    text->drawShadowed("HAPPY", icon, 4.0f, 0.0f, 0.5f);
    pos.y = 2.0f;
    icon = names->find("SBAN");
    icon->appear();
    icon->moveTo(&pos, 1);
    icon->render();
    icon->disappear();
    text->drawShadowed("ANGRY", icon, 4.0f, 0.0f, 0.5f);
    pos.y = 0.0f;
    icon = names->find("PAPR");
    icon->appear();
    icon->moveTo(&pos, 1);
    icon->render();
    icon->disappear();
    text->drawShadowed("DELIVERED", icon, 6.0f, 0.0f, 0.5f);
    text->unkC = 1;
}

// Draws the houses on the map screen ("SBHP" shown, "SBNO" not; shown ones blink while unk44 or
// unk48 is set), then the player's icon.
void drawHouses(RouteMap* map) {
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
    getForwardUp(camera, &fwd, &fup);
    setForwardUp(camera, &fwd, &fup);
    camera->flags |= 1;
    eye2 = *(Vec3f*)sub->pad198;
    LevelTable* table = gLevelTable;
    s32 n = map->count;
    if (table->levels[sub->levelIndex]->kind != 0) {
        n = 0;
    }
    gUiManager->getHouseCount(sub->unk17C);
    for (s32 i = 0; i < n; i++) {
        GameObject* icon;
        if (map->shown[i]) {
            icon = names->find("SBHP");
        } else {
            icon = names->find("SBNO");
        }
        world.x = map->houses[i].x + MAP_OFFSET(map)->x;
        world.y = map->houses[i].y + MAP_OFFSET(map)->y;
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

// Draws the player's face ("BFAC" boy, "GFAC" girl) on the map screen while unk58 blinks on,
// except in kind-7 levels.
void drawPlayerIcon(RouteMap* map, LevelTable* table, N64Camera* camera) {
    Vec3f screen;
    Vec3f world;
    GameSubContext* sub = gGameSubContext;
    if (table->levels[sub->levelIndex]->kind != 7) {
        world.x = map->playerMarkX + MAP_OFFSET(map)->x;
        world.y = map->playerMarkY + MAP_OFFSET(map)->y;
        world.z = map->playerMarkZ;
        camera->worldToScreen((f32*)&world, (f32*)&screen);
        map->toMapFrame(&screen, &screen);
        Vec3f axis = { 0.0f, 0.0f, 1.0f };
        f32 angle = mapAngle(gGameSubContext);
        Vec3f eye = *(Vec3f*)sub->pad198;
        vec3_rotate_axis_angle(&screen, &screen, &axis, angle);
        GameObject* face;
        ObjectNameTable* names = itemNames();
        if (gGameSettings->unk18 == 0) {
            face = names->find("BFAC");
        } else {
            face = names->find("GFAC");
        }
        if (map->unk58 != 0) {
            screen.z += 1.375f;
            face->appear();
            face->moveTo(&screen, 1);
            face->render();
            face->disappear();
        }
    }
}

// unkE8: each house's subscriber flag (slot flag 30) from the level's progress record.
void RouteMap::loadSubscriberStates() {
    LevelRecord* rec = levelRecord();
    u8 n = count;
    LevelSlotFlags_Slot* slots = rec->slots.slots;
    for (s32 i = 0; i < n; i++) {
        unkE8[i] = slots[i].unkBit30;
    }
}

// Draws the map's model (unk4) with the screen camera.
void drawMapModel(RouteMap* map) {
    WorldObject* obj = map->unk4->obj;
    setScreenCamera(map);
    GolRenderDevice* device = renderDevice();
    GolModelEntity* e = obj->obj->entity;
    device->drawModel(e);
}

// Points the screen camera at the map model from its fixed place, far clip 3000.
void setScreenCamera(RouteMap* map) {
    aimScreenCamera();
}

// Gives the render device the screen camera back.
void resetCamera(void) {
    GolRenderDevice* device = renderDevice();
    device->setCamera(gCameraRig->unkC);
    device->applyCamera();
}

void RouteMap::drawModel() {
    unk8->render();
}

// Collects the game objects that mark houses (flag bit 5 and variable 0x41).
void RouteMap::collectMarkers(s32 arg) {
    GameObjectManager* mgr = gGameObjectManager;
    s32 n = 0;
    markerCount = 0;
    for (s32 i = 0; i < (s32)mgr->getCount(); i++) {
        GameObject* obj = mgr->getItem(i);
        if (((u32)obj->flags >> 5) & 1) {
            if (((ScriptedObject*)obj)->hasVar(OBB_VAR_BONUS)) {
                markers[n] = (ScriptedObject*)obj;
                n++;
            }
        }
    }
    markerCount = n;
    count = markerCount;
}

// Sets `nearest` to the marker nearest `pos` whose variable 0x41 is set, `var` (-1) if none.
static inline void findNearestMarker(RouteMap* map, s32 var, Vec3f* pos) {
    s32 n = map->markerCount;
    DEBUG_ASSERT(pos != NULL);
    map->nearest = var;
    if (n != 0) {
        f32 best = 1000000.0f;
        for (s32 i = 0; i < map->markerCount; i++) {
            var = map->markers[i]->getVar(OBB_VAR_BONUS);
            if ((s8)var != 0) {
                f32 d = vec3_distSq(pos, &map->houses[i]);
                if (d < best) {
                    best = d;
                    map->nearest = i;
                }
            }
        }
    }
}

// The shown house nearest `pos`.
void RouteMap::findNearestShown(Vec3f* pos) {
    findNearestMarker(this, -1, pos);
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

// Draws the arrow to the nearest house.
void drawPointer(RouteMap* map) {
    drawArrow(map, renderDevice());
}

// Draws the map, the player's place on it and the houses.
void RouteMap::drawScreen() {
    Vec3f screen;
    drawMap();
    gCameraRig->unkC->worldToScreen(&playerMarkX, (f32*)&screen);
    toMapFrame(&screen, &screen);
    gUiManager->setHudCamera();
    drawHouses(this);
    gUiManager->setHudCamera();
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

void RouteMap::func_800E38A8(Vec3f* in, Vec3f* out) {
}

void RouteMap_Release(RouteMap* map) {
}

// Clears the map for a level: the houses and their states, the markers, the screen layout
// (origin at the screen's centre; marker sizes by the screen width).
void RouteMap_Init(RouteMap* map) {
    s32 i;
    *(s32*)map->pad0 = 0;
    map->unk68 = 0;
    map->unk6C = 0;
    map->count = 0;
    map->unk40 = 0;
    map->nearest = -1;
    for (i = 0; i < 30; i++) {
        map->houses[i].x = 0.0f;
        map->houses[i].y = 0.0f;
        map->houses[i].z = 0.0f;
        map->shown[i] = 0;
        map->unk70[i] = 0;
        map->unkE8[i] = 0;
    }
    GolRenderDevice* device = renderDevice();
    map->originX = device->getSurface()->unk26 >> 1;
    u32 height = device->getSurface()->unk28;
    *(s32*)map->pad64 = 1;
    map->unk60 = 1;
    map->shownCount = 0;
    map->unk640 = 0;
    map->unk644 = 0;
    map->unk645 = 0;
    map->unk646 = 0;
    map->unk2D = 0;
    map->originY = height >> 1;
    if (map->originX * 2 <= 320) {
        map->unkC = 40;
        map->unkE = 100;
        map->unk10 = 100;
        map->unk12 = 160;
        map->unk14 = 80;
        map->unk16 = 200;
        map->unk18 = 7;
        map->unk1A = 20;
        map->unk24 = 3;
        map->unk28 = 3;
        map->unk1C = 2.0f;
        map->unk20 = 5.0f;
    } else {
        map->unkC = 80;
        map->unkE = 200;
        map->unk10 = 220;
        map->unk12 = 320;
        map->unk14 = 80;
        map->unk16 = 400;
        map->unk18 = 7;
        map->unk1A = 20;
        map->unk24 = 7;
        map->unk28 = 7;
        map->unk1C = 2.0f;
        map->unk20 = 5.0f;
    }
    MAP_OFFSET(map)->x = 0.0f;
    MAP_OFFSET(map)->y = 0.0f;
    map->markerCount = 0;
    for (i = 49; i >= 0; i--) {
        map->markers[i] = NULL;
    }
}

// Makes the level map object ("igmap", kind 8) from the level's track directory
// (`GAMEDATA\TRACKS\<track>`), hidden, never culled.
void RouteMap::loadLevelMap() {
    char name[8];
    char base[8];
    char level[0x10];
    char dir[0x50];
    char objName[0x20];
    levelName(gLevelTable->levels[gGameSubContext->levelIndex], base);
    Name8_ToString(level, base);
    ObjectDesc* desc = gObjectDescDb->add();
    Name8_Copy(name, "igmap");
    Name8_Copy(desc->name, name);
    Name8_ToBaseName(desc->names[0].name[0], desc);
    desc->unk60 = 8;
    ObjectRecord* rec = gObjectRecordList->add(desc);
    desc->objectClass = 9;
    desc->passThrough = 1;
    char* upper = strupr(level);
    strcpy(dir, "GAMEDATA\\TRACKS\\");
    if (strcmp(upper, "STBASIC") == 0 || strcmp(upper, "DTBASIC") == 0 || strcmp(upper, "HTMADSCI") == 0 ||
        strcmp(upper, "STCONS") == 0 || strcmp(upper, "TTBASIC") == 0 || strcmp(upper, "WTRIVER") == 0 ||
        strcmp(upper, "STALIEN") == 0 || strcmp(upper, "TTJUNK") == 0 || strcmp(upper, "STZOO") == 0 ||
        strcmp(upper, "WTRIVER") == 0 || strcmp(upper, "HTGRAVE") == 0 || strcmp(upper, "DTISLAND") == 0 ||
        strcmp(upper, "SBBASIC") == 0 || strcmp(upper, "STTUTOR") == 0 || strcmp(upper, "WTPARK") == 0) {
        strcat(dir, level);
    } else if (strcmp(upper, "DBBASIC") == 0) {
        strcat(dir, "DTBASIC");
    } else if (strcmp(upper, "HBMADSCI") == 0) {
        strcat(dir, "HTMADSCI");
    } else if (strcmp(upper, "SBCONS") == 0) {
        strcat(dir, "STCONS");
    } else if (strcmp(upper, "TBBASIC") == 0) {
        strcat(dir, "TTBASIC");
    } else if (strcmp(upper, "WBPARK") == 0) {
        strcat(dir, "WTPARK");
    } else if (strcmp(upper, "SBALIEN") == 0) {
        strcat(dir, "STALIEN");
    } else if (strcmp(upper, "TBJUNK") == 0) {
        strcat(dir, "TTJUNK");
    } else if (strcmp(upper, "SBZOO") == 0) {
        strcat(dir, "STBASIC");
    } else if (strcmp(upper, "WBRIVER") == 0) {
        strcat(dir, "WTRIVER");
    } else if (strcmp(upper, "HBGRAVE") == 0) {
        strcat(dir, "HTGRAVE");
    } else if (strcmp(upper, "DBISLAND") == 0) {
        strcat(dir, "DTISLAND");
    } else if (strcmp(upper, "WBPARK") == 0) {
        strcat(dir, "WTPARK");
    } else {
        strcat(dir, "STBASIC");
    }
    Name8_ToString(objName, name);
    GolStream::setCurrentDir(dir);
    unk4 = gGameObjectManager->makeObject(rec, 0);
    unk4->disappear();
    GolStream::setCurrentDir("GAMEDATA");
    unk4->obj->obj->entity->animRadius[0] = 1e37f;
}

// In a level of kind 0: makes the neighbourhood map object ("nhmap", kind 8) from the level's
// track directory, hidden, never culled.
void RouteMap::loadNeighborhoodMap() {
    char name[8];
    char base[8];
    char dir[0x50];
    char level[0x10];
    char objName[0x20];
    LevelInfo* info = gLevelTable->levels[gGameSubContext->levelIndex];
    levelName(info, base);
    Name8_ToString(level, base);
    if (info->kind == 0) {
        ObjectDesc* desc = gObjectDescDb->add();
        desc->unk60 = 8;
        strcpy(dir, "GAMEDATA\\TRACKS\\");
        strcat(dir, level);
        Name8_Copy(name, "nhmap");
        char* upper = strupr(level);
        s32 known = strcmp(upper, "DTBASIC") == 0 || strcmp(upper, "HTMADSCI") == 0 || strcmp(upper, "TTBASIC") == 0 ||
            strcmp(upper, "STBASIC") == 0 || strcmp(upper, "STCONS") == 0 || strcmp(upper, "TTJUNK") == 0 ||
            strcmp(upper, "STZOO") == 0 || strcmp(upper, "STALIEN") == 0 || strcmp(upper, "WTRIVER") == 0 ||
            strcmp(upper, "HTGRAVE") == 0 || strcmp(upper, "DTISLAND") == 0 || strcmp(upper, "SBBASIC") == 0 ||
            strcmp(upper, "STTUTOR") == 0 || strcmp(upper, "WTPARK") == 0;
        if (!known) {
            Name8_Copy(name, "nhmap");
            if (strcmp(upper, "DBBASIC") == 0) {
                strcpy(dir, "GAMEDATA\\TRACKS\\DTBASIC");
            } else if (strcmp(upper, "HBMADSCI") == 0) {
                strcpy(dir, "GAMEDATA\\TRACKS\\HTMADSCI");
            } else if (strcmp(upper, "TBBASIC") == 0) {
                strcpy(dir, "GAMEDATA\\TRACKS\\TTBASIC");
            } else if (strcmp(upper, "DBISLAND") == 0) {
                strcpy(dir, "GAMEDATA\\TRACKS\\DTISLAND");
            } else if (strcmp(upper, "SBBASIC") == 0) {
                strcpy(dir, "GAMEDATA\\TRACKS\\STBASIC");
            } else if (strcmp(upper, "SBCONS") == 0) {
                strcpy(dir, "GAMEDATA\\TRACKS\\STCONS");
            } else if (strcmp(upper, "TBJUNK") == 0) {
                strcpy(dir, "GAMEDATA\\TRACKS\\TTJUNK");
            } else if (strcmp(upper, "SBZOO") == 0) {
                strcpy(dir, "GAMEDATA\\TRACKS\\STBASIC");
            } else if (strcmp(upper, "SBALIEN") == 0) {
                strcpy(dir, "GAMEDATA\\TRACKS\\STALIEN");
            } else if (strcmp(upper, "WBRIVER") == 0) {
                strcpy(dir, "GAMEDATA\\TRACKS\\WTRIVER");
            } else if (strcmp(upper, "HBGRAVE") == 0) {
                strcpy(dir, "GAMEDATA\\TRACKS\\HTGRAVE");
            } else if (strcmp(upper, "WBPARK") == 0) {
                strcpy(dir, "GAMEDATA\\TRACKS\\WTPARK");
            } else {
                strcpy(dir, "GAMEDATA\\TRACKS\\STBASIC");
            }
        }
        Name8_Copy(desc->name, name);
        Name8_ToBaseName(desc->names[0].name[0], desc);
        ObjectRecord* rec = gObjectRecordList->add(desc);
        desc->objectClass = 9;
        desc->passThrough = 1;
        Name8_ToString(objName, name);
        GolStream::setCurrentDir(dir);
        unk8 = gGameObjectManager->makeObject(rec, 0);
        unk8->disappear();
        unk8->obj->obj->entity->animRadius[0] = 1e37f;
        GolStream::setCurrentDir("GAMEDATA");
    }
}

// Places the one house of the "HVhers3" object.
void RouteMap::placeHersHouse(s32 arg) {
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

// Takes the markers' positions and shows the houses whose marker has key 0x41 set to 1.
void RouteMap::updateMarkers() {
    s32 i;
    for (i = 0; i < markerCount; i++) {
        ScriptedObject* marker = markers[i];
        marker->getPosition(&houses[i]);
        s8 on = marker->getVar(OBB_VAR_BONUS);
        if (on == 1) {
            shown[i] = on;
        } else {
            shown[i] = 0;
        }
    }
}

// Reads the PlayerMark vector of `LEVELS\<level>.scb` into unk30..unk38.
void readScbFloats(RouteMap* map) {
    char path[0x20];
    GolStream::setCurrentDir("GameData");
    GolBinParser parser;
    char* level = gGameSubContext->unk17C;
    sprintf(path, "LEVELS\\%s.scb", level);
    parser.selectDriver(path);
    if (parser.nextToken() == SCB_PlayerMark) {
        map->playerMarkX = parser.readFloat();
        map->playerMarkY = parser.readFloat();
        map->playerMarkZ = parser.readFloat();
    }
    parser.close();
}

// Reads the next token as a string (a virtual call: the parser is reached through a pointer).
static inline u8* nextString(GolFileParser* parser) {
    parser->nextToken();
    return parser->stringValue;
}

// Reads the level's `.scb` (GameData `LEVELS\<level>.scb`): the PlayerMark vector, then the
// houses: per house a name, `[n]` n ints and its Position.
void readScb(RouteMap* map) {
    Vec3f mark;
    char path[0x20];
    map->count = gUiManager->getHouseCount(gGameSubContext->unk17C);
    GolStream::setCurrentDir("GameData");
    GolBinParser parser;
    char* p = path;
    char* level = gGameSubContext->unk17C;
    sprintf(p, "LEVELS\\%s.scb", level);
    mark.x = 0.0f;
    mark.y = 0.0f;
    mark.z = 0.0f;
    parser.selectDriver(p);
    if (parser.nextToken() == SCB_PlayerMark) {
        map->playerMarkX = parser.readFloat();
        map->playerMarkY = parser.readFloat();
        map->playerMarkZ = parser.readFloat();
        parser.nextToken();
    }
    parser.expectToken(TOKEN_OPEN_BRACKET);
    u32 count = parser.readInt();
    parser.expectToken(TOKEN_CLOSE_BRACKET);
    parser.expectToken(TOKEN_OPEN_BRACE);
    for (u32 i = 0; i < count; i++) {
        parser.nextToken();
        parser.nextToken();
        parser.expectToken(TOKEN_OPEN_BRACKET);
        u32 n = parser.readInt();
        parser.expectToken(TOKEN_CLOSE_BRACKET);
        nextString(&parser);
        parser.expectToken(TOKEN_OPEN_BRACE);
        for (u32 j = 0; j < n; j++) {
            nextString(&parser);
            parser.readInt();
        }
        if (parser.nextToken() == SCB_Position) {
            map->houses[i].x = parser.readFloat();
            map->houses[i].y = parser.readFloat();
            map->houses[i].z = parser.readFloat();
            parser.expectToken(TOKEN_CLOSE_BRACE);
        }
    }
    expectCloseBrace(&parser);
    parser.close();
    map->count = count;
}

// Takes the level's placement from the start object (GameSubContext::unk110's props): the map
// camera's eye (0x18C) and angle (0x188), 0x1A4, the houses' offset and the map screen eye
// (0x198).
void RouteMap::applyLevelPlacement() {
    Vec3f v;
    Vec2f offset;
    ObjectRecord_Props4* props = (ObjectRecord_Props4*)itemNames()->find(subContext()->unk110)->props;
    props->getStartPos(&v);
    *mapEye(subContext()) = v;
    ((Vec2f*)&subContext()->unk188)->x = props->unk88.x;
    v = props->unk94;
    *mapPlace(subContext()) = v;
    offset = *(Vec2f*)&props->unk88.y;
    *MAP_OFFSET(this) = offset;
    v = *(Vec3f*)&props->unkA4;
    *screenEye(subContext()) = v;
}

// Loads the level's houses: in levels of kind 2 and 4 the markers' positions, in level 0x18
// "HVhers3"'s, else the `.scb`; then the route from the save and the house states.
void RouteMap::loadHouses() {
    GameSubContext* sub = gGameSubContext;
    u32 level = sub->levelIndex;
    s32 kind = gLevelTable->levels[level]->kind;
    if (kind == 2 || kind == 4) {
        readScbFloats(this);
        updateMarkers();
    } else if (level == 0x18) {
        readScbFloats(this);
        placeHersHouse(0);
    } else {
        readScb(this);
    }
    gRoute->initFromSave(&sub->unk98[level].slots, level);
    loadHouseStates(1);
    unk68 = 0;
    unk6C = 0;
    *(s32*)pad0 = 1;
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

// The house of the "HVhers3" object (its first), then the nearest shown one.
void findHersHouse(RouteMap* map) {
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

// Takes the markers' positions and states (variable 0x41), then the nearest shown marker to the
// player.
void updateMarkerKeys(RouteMap* map) {
    Vec3f pos;
    map->updateMarkers();
    pos = gPlayer->pos;
    findNearestMarker(map, -1, &pos);
}

// Per frame: in a level (state 5) the markers (kinds 2 and 4), "HVhers3" (level 0x18) or the
// nearest house (kind 0); in the front end and the level map (states 1, 4) the blinks.
void RouteMap::update(u32 dt) {
    GameSubContext* sub = gGameSubContext;
    u32 level = sub->levelIndex;
    LevelInfo* info = gLevelTable->levels[level];
    if (sub->getState() == 5) {
        if (info->kind == 2 || info->kind == 4) {
            updateMarkerKeys(this);
        } else if (level == 0x18) {
            findHersHouse(this);
        } else if (info->kind == 0) {
            checkNearHouse(this, dt);
        }
    } else {
        if ((sub->getState() == 1 || sub->getState() == 4) && info->kind == 0) {
            updateBlinks(dt);
        }
    }
}

// Every 100 ms flips the fast blink (unk40); while the round runs, finds the house nearest the
// player and, in the tutorial, starts step 9 (or 7) within 40 units of it.
void checkNearHouse(RouteMap* map, s32 dt) {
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
            if (!(vec3_distSq(&pos, &map->houses[map->nearest]) > 1600.0f)) {
                if (settings->unkB0 == 0) {
                    gTutorial->startStep(9);
                } else if (settings->unkAC == 0) {
                    gTutorial->startStep(7);
                }
            }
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

// unk480: each house's delivery: 1 hit (bonus), 2 not delivered, 0 delivered.
void RouteMap::markDeliveries() {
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

// unk4F8: whether each house is a damaged subscriber.
void RouteMap::markLostSubscribers() {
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
