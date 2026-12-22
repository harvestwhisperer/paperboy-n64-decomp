#include "common.h"
#include "types/game.h"
#include "types/ui_manager.h"
#include "types/ui_element.h"
#include "types/level_table.h"
#include "types/object_name_table.h"
#include "types/input_router.h"
#include "types/round_hud.h"
#include "types/screen_table.h"
#include "types/route.h"
#include "types/world_object_factory.h"
#include "types/track_obj.h"
#include "types/ui_round_results.h"
#include "types/ui_scroll_list.h"
#include "types/ui_level_intro.h"
#include "types/ui_title_screen.h"
#include "src/main/game_context.h"
#include "src/seg2/object_name_table.h"
#include "src/seg2/level_table.h"
#include "src/seg2/game_settings.h"
#include "src/seg2/input_router.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/round_hud.h"
#include "src/seg2/route_map.h"
#include "src/seg2/screen_table.h"
#include "src/seg2/object_desc.h"
#include "src/seg2/player.h"
#include "src/seg3/ui_scroll_list.h"
#include "types/menu_name_entry.h"
#include "types/menu_text_scroller.h"
#include "types/world_object_factory.h"
#include "types/object_record.h"
#include "types/odb_file.h"
#include "types/sound_menu_slider.h"
#include "types/ui_vertical_slider.h"
#include "types/level_sign.h"
#include "types/ui_model_item.h"
#include "types/ui_option_item.h"
#include "types/ui_background_item.h"
#include "types/controller_pak_menu.h"
#include "types/ui_caption.h"
#include "types/ui_command_item.h"
#include "types/camera_rig.h"
#include "types/world_object.h"
#include "types/app.h"
#include "types/camera/n64_camera.h"
#include "types/gol_transform_base.h"
#include "types/n64_material_set.h"
#include "types/game_session.h"
#include "types/text_renderer.h"
#include "types/render/gol_render_device.h"
#include "src/seg2/camera_rig.h"
#include "src/seg2/game_session.h"
#include "src/seg2/text_renderer.h"
#include "src/seg2/round_clock.h"
#include "src/seg2/tutorial.h"
#include "src/seg2/session_runner.h"
#include "src/seg2/game_state.h"
#include "src/seg2/chase_camera.h"
#include "src/seg2/object_record_list.h"
#include "src/seg2/directory_stack.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/obb_loader.h"
#include "src/main/music_player.h"
#include "src/main/name_utils.h"
#include "types/round_clock.h"
#include "types/tutorial.h"
#include "types/session_runner.h"
#include "types/game_state.h"
#include "types/chase_camera.h"
#include "types/object_record_list.h"
#include "types/object_desc_db.h"
#include "types/gol_stream.h"
#include "types/gol_texture.h"
#include "types/gol_material.h"
#include "types/player.h"
#include "types/scripted_object.h"
#include "types/sound_front_end.h"
#include "types/gol_animated_entity.h"
#include "types/gol_model_entity.h"
#include "types/n64_model.h"
#include "ultra_gu.h"
#include "ids/objects.h"
#include "ids/tokens/obb.h"

// An unused "NULL" of a header's inline function.
static inline const char* nullName() {
    return "NULL";
}

// The action tables: a result code, the element that gives it.
static UiManager_Action gPakCheckActionTable[] = {
    { 2, "MCB0", NULL },
    { UI_ACTIONS_END, NULL, NULL },
};

static UiManager_Action gCinemaActionTable[] = {
    { 63, "ECIN", NULL },
    { UI_ACTIONS_END, NULL, NULL },
};

static UiManager_Action gPaperActionTable[] = {
    { 35, "SPNP", NULL },
    { UI_ACTIONS_END, NULL, NULL },
};

static UiManager_Action gLevelActionTable[] = {
    { 34, "PARD", NULL },
    { 33, "PARG", NULL },
    { 48, "PAEL", NULL },
    { 36, "PAGM", NULL },
    { 37, "PAGA", NULL },
    { 52, "TUDY", NULL },
    { UI_ACTIONS_END, NULL, NULL },
};

static UiManager_Action gPreGameActionTable[] = {
    { 32, "NEIG", NULL },
    { UI_ACTIONS_END, NULL, NULL },
};

static UiManager_Action gFrontEndActionTable[] = {
    { 2, "TOP", NULL },
    { 4, "TT1", NULL },
    { 5, "LV1", NULL },
    { 6, "LV2", NULL },
    { 7, "LV3", NULL },
    { 8, "LV4", NULL },
    { 9, "LV5", NULL },
    { 12, "LV6", NULL },
    { 10, "LV7", NULL },
    { 11, "LV8", NULL },
    { 14, "LV9", NULL },
    { 13, "LV10", NULL },
    { 15, "LV11", NULL },
    { 16, "LV12", NULL },
    { 17, "FI1", NULL },
    { 18, "FI2", NULL },
    { 19, "FI3", NULL },
    { 20, "BN1", NULL },
    { 21, "BN2", NULL },
    { 22, "BN3", NULL },
    { 23, "BN4", NULL },
    { 24, "BN5", NULL },
    { 27, "BN6", NULL },
    { 25, "BN7", NULL },
    { 26, "BN8", NULL },
    { 29, "BN9", NULL },
    { 28, "BN10", NULL },
    { 30, "BN11", NULL },
    { 31, "BN12", NULL },
    { 32, "NEIG", NULL },
    { 41, "LV4", NULL },
    { 2, "LV5", NULL },
    { 43, "OPSC", NULL },
    { 38, "SBTY", NULL },
    { 40, "SND", NULL },
    { 44, "OPMM", NULL },
    { 45, "CCD", NULL },
    { 46, "SCD", NULL },
    { 47, "GMWM", NULL },
    { 49, "DID1", NULL },
    { 50, "DID2", NULL },
    { 51, "DID3", NULL },
    { 54, "MCLG", NULL },
    { 55, "M2LG", NULL },
    { 57, "SGC2", NULL },
    { 58, "SGC3", NULL },
    { 59, "SGD3", NULL },
    { 60, "SGE1", NULL },
    { 61, "SGE2", NULL },
    { 62, "SGG0", NULL },
    { 65, "GMQ", NULL },
    { 67, "SGM1", NULL },
    { 68, "Q1YE", NULL },
    { 69, "SGJ1", NULL },
    { 70, "NMC0", NULL },
    { 71, "NMD2", NULL },
    { 72, "NCE0", NULL },
    { 73, "SE0", NULL },
    { 74, "Q1NO", NULL },
    { 81, "AA00", NULL },
    { 82, "AA02", NULL },
    { 83, "AI00", NULL },
    { 84, "AF00", NULL },
    { 85, "AD02", NULL },
    { 86, "AC00", NULL },
    { 87, "BI00", NULL },
    { 88, "BA02", NULL },
    { 89, "BF00", NULL },
    { 90, "BJ02", NULL },
    { 91, "BJ00", NULL },
    { 92, "CI00", NULL },
    { 93, "CA02", NULL },
    { 94, "CF00", NULL },
    { 95, "FA03", NULL },
    { 96, "FA00", NULL },
    { 97, "DA02", NULL },
    { 98, "DE00", NULL },
    { 99, "EA02", NULL },
    { 100, "EF00", NULL },
    { 101, "EI00", NULL },
    { 102, "DJ00", NULL },
    { 103, "EK00", NULL },
    { 104, "EJ00", NULL },
    { 105, "EL00", NULL },
    { 106, "Q2NO", NULL },
    { 107, "DI00", NULL },
    { 108, "DC05", NULL },
    { 109, "DC00", NULL },
#if defined(VERSION_PAL)
    { 110, "MMMC", NULL },
    { 111, "GMMC", NULL },
#endif
    { UI_ACTIONS_END, NULL, NULL },
};

UiManager* gUiManager = NULL;

// The action tables in use (UiManager::actionCounts[0..5]).
static UiManager_Action* gFrontEndActions = gFrontEndActionTable;
static UiManager_Action* gLevelActions = gLevelActionTable;
static UiManager_Action* gCinemaActions = gCinemaActionTable;
static UiManager_Action* gPreGameActions = gPreGameActionTable;
static UiManager_Action* gPaperActions = gPaperActionTable;
static UiManager_Action* gPakCheckActions = gPakCheckActionTable;
// The pulse of "DEMO".
static u8 sDemoPulse = 0;
// The name of the screen shown last.
static char gLastScreenName[512] = "";
// The screens attract mode shows, one after the other.
static s32 gAutoRunIndex = 0;
static const char* gAutoRunSigns[28] = {
    "FI1", "FI2", "FI3", "TT1", "LV1", "LV2", "LV3",
    "LV4", "LV5", "LV6", "LV7", "LV8", "LV9", "LV10",
    "LV11", "LV12", "BN1", "BN2", "BN3", "BN4", "BN5",
    "BN6", "BN7", "BN8", "BN9", "BN10", "BN11", "BN12",
};
// Time (ms) since the last hint in hint mode.
static s32 sHintIdleTime = 0;

// GameSubContext::frontEndScreen when the screen was shown.
static s32 gShownFrontEndScreen;

// Draws the shown elements with the HUD camera (without the depth buffer in a level
// state), the round's HUD, "A NEW CONTROLLER PAK%CHAS BEEN DETECTED" and the pulsing "DEMO",
// then restores the game camera.
void UiManager::draw() {
    GolRenderDevice* dev = gGameContextPtr->app->renderDevice;
    CameraRig* rig = gCameraRig;
    gUiManager->saveCamera();
    N64Camera* camera = rig->gameCamera;
    dev->setCamera(rig->uiCamera);
    dev->applyCamera();
    s32 noDepth = FALSE;
    if (gSessionRunner->child->loadsLevelData()) {
        noDepth = gUiManager->paused == 0;
    }
    if (noDepth) {
        dev->disableZBuffer(0);
    }
    for (u32 i = 0; i < count; i++) {
        GameObject* e = items[i];
        if (e->flags & GAMEOBJ_ACTIVE) {
            e->render();
        }
    }
    dev->disableZBuffer(0);
    s32 hud = FALSE;
    if (gGameSubContext->getState() == 5) {
        hud = gUiManager->paused == 0;
    }
    if (hud) {
        setHudCamera();
        this->hud->draw();
    }
    dev->enableZBuffer();
    dev->disableZBuffer(0);
    GameSubContext* sub = gGameSubContext;
    s32 state = sub->getState();
    if (state == 1) {
        if (gPakSaveMenu->newPakDetected != 0) {
            names->find("DUMY");
            TextRenderer* font = gTextRenderer;
            font->color = state;
            font->scale = 0.9f;
            font->drawFormatted("A NEW CONTROLLER PAK%CHAS BEEN DETECTED", names->find("DUMY"), 0.0f, -8.25f, 1.0f, state);
        }
#if defined(VERSION_PAL)
        if (insertPakShown != 0) {
            names->find("DUMY");
            TextRenderer* font = gTextRenderer;
            font->color = state;
            font->scale = 0.9f;
            font->drawFormatted("INSERT CONTROLLER%CPAK NOW", names->find("DUMY"), 0.0f, -8.25f, 1.0f, state);
        }
#endif
    }
    if (sub->getState() == 5 && sub->playingDemo != 0) {
        names->find("DUMY");
        TextRenderer* font = gTextRenderer;
        font->color = 4;
        font->scale = __sinf(sDemoPulse * 0.20943952f) * 0.25f + 1.25f;
        font->drawFormatted("DEMO", names->find("DUMY"), 0.0f, -9.0f, 1.0f, 1);
        sDemoPulse++;
        if (sDemoPulse >= 30) {
            sDemoPulse = 0;
        }
    }
    dev->enableZBuffer();
    dev->setCamera(camera);
    dev->applyCamera();
}

// Puts the HUD camera back where saveCamera found it, with a fixed window, and applies it.
void UiManager::setHudCamera() {
    N64Camera* camera = gCameraRig->uiCamera;
    GolRenderDevice* dev = gGameContextPtr->app->renderDevice;
    CameraWindow window;
    camera->node->setPosition(&camPos.x);
    camera->flags |= CAMERA_VIEW_DIRTY;
    camera->node->setForwardUp(&camForward.x, &camUp.x);
    camera->flags |= CAMERA_VIEW_DIRTY;
    camera->farClip = camFar;
    camera->flags |= CAMERA_PROJ_DIRTY;
    window.left = -2.0f;
    window.top = -1.5f;
    window.right = 2.0f;
    window.bottom = 1.5f;
    camera->setWindow(&window);
    dev->setCamera(camera);
    dev->applyCamera();
}

// Builds the UI element of record `desc` by its description's kind (the factories), sets it up
// from the record (place, script "OBF\\<name>.OBB"), then its parts' elements as its children,
// recursively; the record is used up.
UiElement* UiManager::buildElements(ObjectRecord* desc, s32 a2) {
    unk20 = a2;
    ObjectDesc* od = desc->desc;
    UiElement* e = NULL;
    if (count >= capacity) {
        growItems();
    }
    switch (od->objectClass) {
    case OBJCLASS_UI_COMMAND:
        e = makeCommandItem(desc);
        break;
    case OBJCLASS_UI_NAME_ENTRY:
        e = makeNameEntry(desc);
        break;
    case OBJCLASS_UI_MODEL:
        e = makeModelItem(desc);
        break;
    case OBJCLASS_UI_SLIDER:
        e = makeSlider(desc);
        break;
    case OBJCLASS_UI_SOUND_SLIDER:
        e = makeSoundSlider(desc);
        break;
    case OBJCLASS_UI_OPTION:
        e = makeOptionItem(desc);
        break;
    case OBJCLASS_UI_CAPTION_LIST:
        e = makeCaptionList(desc);
        break;
    case OBJCLASS_UI_LEVEL_SIGN:
        e = makeLevelSign(desc);
        break;
    case OBJCLASS_UI_LEVEL_INTRO:
        e = makeLevelIntro(desc);
        break;
    case OBJCLASS_UI_RESULTS:
        e = makeResults(desc);
        break;
    case OBJCLASS_UI_CAPTION:
        e = makeCaption(desc);
        break;
    case OBJCLASS_UI_TITLE_FLIGHT:
        e = makeTitleFlight(desc);
        break;
    case OBJCLASS_UI_SCROLL_LINES:
        e = makeScrollLines(desc);
        break;
    case OBJCLASS_UI_BACKGROUND:
        e = makeBackgroundItem(desc);
        break;
    case OBJCLASS_UI_PAK_MENU:
        e = makePakMenu(desc);
        break;
    }
    od->addObject(e);
    e->initFromRecord(desc);
    desc->obj = e;
    {
        Vec3f pos;
        Vec3f up;
        Vec3f dir;
        desc->getOrientation(&dir, &up);
        desc->getPos(&pos);
        e->turnTo(&dir, &up);
        e->moveTo(&pos, 1);
    }
    if (e->isInstanced()) {
        e->reset();
        // the record's script, else the description's, when its file exists
        ScriptedObject* so = e;
        char file[24];
        char base[8];
        const char* script = desc->script;
        if (script[0] != '\0') {
            Name8_ToBaseName(base, script);
        } else {
            Name8_ToBaseName(base, desc->desc->script);
        }
        if (base[0] != '\0') {
            Name8_MakeFileName(file, base, "OBB");
            DirectoryStack* dirs = gDirectoryStack;
            dirs->push("OBF");
            if (GolStream::findFile(file) != IOERR_NOT_FOUND) {
                so->newScript();
                Obb_Load(so->script, base);
                so->setupScript();
            } else {
                so->setupScript();
            }
            dirs->pop();
        } else {
            so->setupScript();
        }
    }
    items[count] = e;
    count++;
    e->allocChildren(od->partCount);
    for (u32 i = 0; i < (u8)od->partCount; i++) {
        ObjectRecord* rec = gObjectRecordList->add(gObjectDescDb->find(od->parts[i].name));
        rec->setPos(&od->parts[i].pos);
        rec->setOrientation(&od->parts[i].forward, &od->parts[i].up);
        e->setChild(i, buildElements(rec, unk20));
    }
    {
        Vec3f pos;
        Vec3f up;
        Vec3f dir;
        desc->getPos(&pos);
        desc->getOrientation(&dir, &up);
        e->turnTo(&dir, &up);
        e->moveTo(&pos, 1);
    }
    e->func_800F9EE4(desc);
    desc->instanced = 1;
    gObjectRecordList->remove(desc);
    return e;
}

UiManager* UiManager::getInstance() {
    return gUiManager;
}

UiElement* UiManager::getScreen() {
    return screen;
}

UiElement* UiManager::getFocus() {
    return focus;
}

void UiManager::setFocus(UiElement* e) {
    focus = e;
}

void UiManager::func_800DFC8C(f32 value) {
    unk68 = value;
}

void UiManager::func_800DFC84(s32 value) {
    unkB8 = value;
}

void UiManager::func_800DFC7C(s32 value) {
    unkB0 = value;
}

void UiManager::setScreenShown(s32 value) {
    screenShown = value;
}

void UiManager::setPaused(s32 value) {
    paused = value;
}

void UiManager::func_800DFC64(s32 value) {
    unk6C = value;
}

void UiManager::func_800DFC5C(s32 value) {
    unk60 = value;
}

void UiManager::func_800DFC54(s32 value) {
    unkBC = value;
}

void UiManager::setPrevFocus(UiElement* e) {
    prevFocus = e;
}

void UiManager::setPrevScreen(UiElement* e) {
    prevScreen = e;
}

void UiManager::setIntroRunning(s32 value) {
    introRunning = value;
}

void UiManager::setIntroStep(s32 value) {
    introStep = value;
}

void UiManager::setMapShown(s32 value) {
    mapShown = value;
}

void UiManager::setScoreNoteShown(s32 value) {
    scoreNoteShown = value;
}

void UiManager::setScoreNoteTitle(const char* text) {
    strcpy(scoreNoteTitle, text);
    scoreNoteShown = 1;
}

void UiManager::setScoreNoteText(const char* text) {
    strcpy(scoreNoteText, text);
    scoreNoteShown = 1;
}

void UiManager::clearTrick() {
    timer = 0;
}

void UiManager::setKeptFocus(UiElement* e) {
    keptFocus = e;
}

f32 UiManager::func_800DFBA8() {
    return unk68;
}

s32 UiManager::isTrickShown() {
    return timer > 0;
}

s32 UiManager::isScreenShown() {
    return screenShown;
}

s32 UiManager::isPaused() {
    return paused;
}

s32 UiManager::func_800DFB78() {
    return unk60;
}

s32 UiManager::func_800DFB6C() {
    return unkBC;
}

UiElement* UiManager::getPrevFocus() {
    return prevFocus;
}

UiElement* UiManager::getPrevScreen() {
    return prevScreen;
}

s32 UiManager::func_800DFB48() {
    return unk6C;
}

s32 UiManager::isIntroRunning() {
    return introRunning;
}

char* UiManager::getTrickName() {
    return trickName;
}

char* UiManager::getTrickPoints() {
    return trickPoints;
}

char* UiManager::getTrickTime() {
    return trickTime;
}

s32 UiManager::getIntroStep() {
    return introStep;
}

s32 UiManager::isMapShown() {
    return mapShown;
}

s32 UiManager::isScoreNoteShown() {
    return scoreNoteShown;
}

char* UiManager::getScoreNoteTitle() {
    return scoreNoteTitle;
}

char* UiManager::getScoreNoteText() {
    return scoreNoteText;
}

UiElement* UiManager::getKeptFocus() {
    return keptFocus;
}

void UiManager::setResult(s32 value) {
    result = value;
}

#if defined(VERSION_PAL)
void UiManager::setInsertPakShown(s32 value) {
    insertPakShown = value;
}
#endif

#if defined(VERSION_PAL)
s32 UiManager::isInsertPakShown() {
    return insertPakShown;
}
#endif

UiManager::UiManager() {
    gUiManager = this;
    unk20 = 0;
    actionCounts[0] = 0;
    actionCounts[1] = 0;
    actionCounts[2] = 0;
    actionCounts[3] = 0;
    actionCounts[5] = 0;
    keptFocus = NULL;
    scoreNoteShown = 0;
    trickName[0] = '\0';
    trickPoints[0] = '\0';
    trickTime[0] = '\0';
#if defined(VERSION_PAL)
    timer = 1000;
    insertPakShown = 0;
#else
    timer = 1000;
#endif
}

UiManager::~UiManager() {
    gUiManager = NULL;
}

// Saves the HUD camera's orientation, far clip and position.
void UiManager::saveCamera() {
    N64Camera* camera = gCameraRig->uiCamera;
    camera->node->getForwardUp(&camForward.x, &camUp.x);
    camFar = camera->farClip;
    camera->node->getPosition(&camPos.x);
}

// Makes a command button (ui_command_item); its model is variant 0 for record `desc`.
UiElement* UiManager::makeCommandItem(ObjectRecord* desc) {
    WorldObject* obj = factory->createAnim(desc->desc, 0);
    UiCommandItem* e = new UiCommandItem;
    e->GameObject::setWorldObject(obj);
    addElement(desc, e);
    return e;
}

// Makes the scrolling caption list (ui_scroll_list) for record `desc`.
UiElement* UiManager::makeCaptionList(ObjectRecord* desc) {
    WorldObject* obj = factory->createAnim(desc->desc, desc->variant);
    UiScrollList* e = new UiScrollList;
    e->GameObject::setWorldObject(obj);
    addElement(desc, e);
    return e;
}

// Makes the level intro (ui_level_intro) for record `desc`.
UiElement* UiManager::makeLevelIntro(ObjectRecord* desc) {
    WorldObject* obj = factory->createAnim(desc->desc, desc->variant);
    UiLevelIntro* e = new UiLevelIntro;
    e->GameObject::setWorldObject(obj);
    addElement(desc, e);
    return e;
}

// Makes the results screen (ui_round_results) for record `desc`.
UiElement* UiManager::makeResults(ObjectRecord* desc) {
    WorldObject* obj = factory->createAnim(desc->desc, desc->variant);
    UiRoundResults* e = new UiRoundResults;
    e->GameObject::setWorldObject(obj);
    addElement(desc, e);
    return e;
}

// Makes a caption (ui_caption) for record `desc`.
UiElement* UiManager::makeCaption(ObjectRecord* desc) {
    WorldObject* obj = factory->createAnim(desc->desc, desc->variant);
    UiCaption* e = new UiCaption;
    e->GameObject::setWorldObject(obj);
    addElement(desc, e);
    return e;
}

// Makes the Controller Pak menu (controller_pak_menu) for record `desc`.
UiElement* UiManager::makePakMenu(ObjectRecord* desc) {
    WorldObject* obj = factory->createAnim(desc->desc, desc->variant);
    ControllerPakMenu* e = new ControllerPakMenu;
    e->GameObject::setWorldObject(obj);
    addElement(desc, e);
    return e;
}

// Makes the title screen's camera flight (ui_title_screen) for record `desc`.
UiElement* UiManager::makeTitleFlight(ObjectRecord* desc) {
    WorldObject* obj = factory->createAnim(desc->desc, desc->variant);
    UiTitleScreen* e = new UiTitleScreen;
    e->GameObject::setWorldObject(obj);
    addElement(desc, e);
    return e;
}

// Makes scrolling lines (MenuTextScroller) for `desc`.
UiElement* UiManager::makeScrollLines(ObjectRecord* desc) {
    WorldObject* model = factory->createAnim(desc->desc, desc->variant);
    MenuTextScroller* e = new MenuTextScroller;
    e->GameObject::setWorldObject(model);
    addElement(desc, e);
    return e;
}

// Makes a backdrop element (ui_background_item) for record `desc`.
UiElement* UiManager::makeBackgroundItem(ObjectRecord* desc) {
    WorldObject* obj = factory->createAnim(desc->desc, desc->variant);
    UiBackgroundItem* e = new UiBackgroundItem;
    e->GameObject::setWorldObject(obj);
    addElement(desc, e);
    return e;
}

// Makes a level sign (LevelSign) for `desc`.
UiElement* UiManager::makeLevelSign(ObjectRecord* desc) {
    WorldObject* model = factory->createAnim(desc->desc, desc->variant);
    LevelSign* e = new LevelSign;
    e->GameObject::setWorldObject(model);
    addElement(desc, e);
    return e;
}

// Makes an option item (ui_option_item) for record `desc`.
UiElement* UiManager::makeOptionItem(ObjectRecord* desc) {
    WorldObject* obj = factory->createAnim(desc->desc, desc->variant);
    UiOptionItem* e = new UiOptionItem;
    e->GameObject::setWorldObject(obj);
    addElement(desc, e);
    return e;
}

// Makes a sound slider (SoundMenuSlider) for `desc`.
UiElement* UiManager::makeSoundSlider(ObjectRecord* desc) {
    WorldObject* model = factory->createAnim(desc->desc, desc->variant);
    SoundMenuSlider* e = new SoundMenuSlider;
    e->GameObject::setWorldObject(model);
    addElement(desc, e);
    return e;
}

// Makes a slider (UiVerticalSlider) for `desc`.
UiElement* UiManager::makeSlider(ObjectRecord* desc) {
    WorldObject* model = factory->createAnim(desc->desc, desc->variant);
    UiVerticalSlider* e = new UiVerticalSlider;
    e->GameObject::setWorldObject(model);
    addElement(desc, e);
    return e;
}

// Makes a name-entry field or key (MenuNameEntry) for `desc`.
UiElement* UiManager::makeNameEntry(ObjectRecord* desc) {
    WorldObject* model = factory->createAnim(desc->desc, desc->variant);
    MenuNameEntry* e = new MenuNameEntry;
    e->GameObject::setWorldObject(model);
    addElement(desc, e);
    return e;
}

// Registers an element under its record's name, hidden.
void UiManager::addElement(ObjectRecord* desc, UiElement* e) {
    if (desc->props != NULL) {
        gObjectNameTable->add(desc->props->names[0], e);
        e->disappear();
    }
}

// Makes a model item (ui_model_item) for record `desc`.
UiElement* UiManager::makeModelItem(ObjectRecord* desc) {
    WorldObject* obj = factory->createAnim(desc->desc, desc->variant);
    UiModelItem* e = new UiModelItem;
    e->GameObject::setWorldObject(obj);
    addElement(desc, e);
    return e;
}

// Deletes element `e`.
void UiManager::destroyElement(GameObject* e) {
    e->desc->removeObject(e);
    e->release();
    delete e;
}

void UiManager::showElement(UiElement* e) {
    e->focusOut();
    if (e->props->hidden != 0) {
        e->disappear();
    } else {
        e->appear();
    }
}

// Shows `e`, the elements after it and their groups.
void UiManager::showChain(UiElement* e) {
    for (; e != NULL; e = e->getLink(UI_LINK_NEXT)) {
        e->focusOut();
        if (e->props->hidden != 0) {
            e->disappear();
        } else {
            e->appear();
        }
        UiElement* child = e->getLink(UI_LINK_CHILD);
        if (child != NULL) {
            showChain(child);
        }
        if (e->isList()) {
            UiScrollList_Relayout(e);
        }
    }
}

// Shows the screen's elements again and focuses its first.
void UiManager::reshowScreen() {
    showChain(screen);
    screen->focusIn();
}

void UiManager::hideElement(GameObject* e) {
    e->disappear();
}

// Hides `e`, the elements after it and their groups.
void UiManager::hideChain(UiElement* e) {
    for (; e != NULL; e = e->getLink(UI_LINK_NEXT)) {
        e->disappear();
        UiElement* child = e->getLink(UI_LINK_CHILD);
        if (child != NULL) {
            hideChain(child);
        }
    }
}

// Hides the shown screen's elements.
void UiManager::hideScreenElements() {
    hideChain(screen);
}

GameObject* UiManager::findElement(const char* name) {
    return names->find(name);
}

static inline GameSubContext* subContext() {
    return gGameSubContext;
}

// Shows the screen whose first element is named `name` and focuses it.
void UiManager::showScreen(const char* name) {
    UiElement* e;
    gShownFrontEndScreen = subContext()->frontEndScreen;
    strcpy(gLastScreenName, name);
    e = (UiElement*)findElement(name);
    focus = e;
    screen = e;
    reshowScreen();
    inputRouter->setMode(0);
    setScreenShown(TRUE);
}

// The frame's result code (UiManager::result, cleared); remembers the focused element's name.
// In the auto run (GameSubContext::autoRun, or headlineRun in state 3) some screens give a code of
// their own: on "NEIG" 0x20 on screens 0, 2 and 7, on "SPNP" 0x23, on "SBTY" 0x26 on screen 2, and
// on screen 5 the next level's sign of gAutoRunSigns is selected (4).
s32 UiManager::updateResult() {
    s32 code = result;
    UiElement* e = focus;
    result = 0;
    if (e != NULL) {
        strcpy(gLastScreenName, e->props->names[0]);
    }
    s32 inLevel = FALSE;
    GameState* state = gGameState;
    GameSubContext* sub = gGameSubContext;
    if (state->loadsLevelData()) {
        inLevel = gUiManager->paused == 0;
    }
    if (inLevel) {
        hud->updateTimeWarning();
    }
    s32 kind = state->state;
    s32 attract = FALSE;
    if (sub->autoRun != 0 || (sub->headlineRun != 0 && sub->getState() == 3)) {
        attract = TRUE;
    }
    if (attract) {
        switch (kind) {
        case 2:
        case 5:
        case 6:
            break;
        case 4:
            if (stricmp(gLastScreenName, "NEIG") == 0 && gShownFrontEndScreen == 0) {
                return 0x20;
            }
            if (stricmp(gLastScreenName, "NEIG") == 0 && gShownFrontEndScreen == 2) {
                return 0x20;
            }
            if (stricmp(gLastScreenName, "NEIG") == 0 && gShownFrontEndScreen == 7) {
                return 0x20;
            }
            break;
        case 3:
            if (stricmp(gLastScreenName, "SPNP") == 0) {
                return 0x23;
            }
            break;
        case 1:
            stricmp(gLastScreenName, "TOP");
            if (stricmp(gLastScreenName, "SBTY") == 0 && gShownFrontEndScreen == 2) {
                return 0x26;
            }
            if (gShownFrontEndScreen == 5) {
                ((UiElement*)gObjectNameTable->find(gAutoRunSigns[gAutoRunIndex]))->select();
                gAutoRunIndex = (gAutoRunIndex + 1) % 28;
                if (gAutoRunIndex == 0) {
                    sub->endAutoRunPass();
                }
                sub->frontEndScreen = 0;
                return 4;
            }
            break;
        }
    }
    if (kind == 1 && code != 0) {
        gPakSaveMenu->ackPakChange();
    }
    return code;
}

static inline void blendToAnim(GolAnimatedEntity* e, s32 anim, s32 frames) {
    e->playAnim(anim, frames, 0.0f, 1, 1, 1);
}

static inline LevelInfo* currentLevel(GameSubContext* sub) {
    return sub->levelInfo;
}

static inline void vec3_scaled(Vec3f* out, Vec3f* v, f32 scale) {
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

// The round's intro: at the start the chase camera snaps behind the player (zoom from the
// settings), the player's animation 0x14 and the level's music start; then every 750 ms a step
// (the "READY"/"SET" sounds 0xEE, "GO" 0xEF: the clock and the player's input start and the
// player is pushed forward at 15 unless the level is a kind-7 one). Every frame "TIME"'s
// element advances, and in hint mode a hint step (0x10) is shown after six idle seconds.
void UiManager::updateIntro(u32 dt) {
    GameSubContext* sub = gGameSubContext;
    if (sub->waitForStart == 0 && paused == 0 && introRunning != 0) {
        if (introTime == -750) {
            ChaseCamera* camera = gChaseCamera;
            camera->setBlendRate(100.0f);
            camera->requestSnap();
            camera->setZoomStep((u8)gGameSettings->getCameraZoom((u8)sub->levelIndex));
            if (sub->playingDemo == 0 && sub->recordingDemo == 0) {
                camera->orbitAngle = -3.1415927f;
                camera->setBlendRate(100.0f);
            }
            gPlayer->obj->obj->setAnim(0x14);
            LevelInfo* level = currentLevel(sub);
            u8 track = level->pickRandomEntry();
            sub->currentSong = track;
            if (sub->playingDemo == 0) {
                gMusicPlayer->play(track, 1);
            }
            if (level->kind == 3) {
                gMusicPlayer->setTempoFlag(TEMPO_1);
            }
        }
        if (introStep < 4) {
            gPlayer->obj->obj->update(dt);
        }
        if (introTime > 750) {
            u32 step = introStep;
            introStep = step + 1;
            switch (step) {
            case 2:
                blendToAnim(gPlayer->obj->obj->animEntity, 9, 400);
            case 1:
                gObjectNameTable->find("SCOR")->playSound(0xEE);
            case 0:
                introTime = 0;
                break;
            case 3: {
                gObjectNameTable->find("SCOR")->playSound(0xEF);
                introTime = 0;
                gChaseCamera->setBlendRate(100.0f);
                GameSubContext* s = gGameSubContext;
                LevelInfo* level = s->levelInfo;
                s->currentSong = (u8)level->pickRandomEntry();
                gRoundClock->setPaused(0);
                gInputRouter->replayPlayerInput();
                if (level->kind != 7) {
                    Vec3f motion;
                    Vec3f dir;
                    Vec3f up;
                    f32 speed;
                    gPlayer->enterBehavior(0x34);
                    gPlayer->getMotion(&motion, &speed);
                    gPlayer->getOrientation(&dir, &up);
                    vec3_scaled(&motion, &dir, 15.0f);
                    speed = 15.0f;
                    gPlayer->setMotion(&motion, 15.0f);
                }
                break;
            }
            case 4:
                introRunning = 0;
                break;
            }
        }
        introTime += dt;
    }
    gObjectNameTable->find("TIME")->advance(dt);
    GameSettings* settings = gGameSettings;
    if (settings->hintsOn != 0) {
        s32 off = FALSE;
        if (settings->porchHintDone == 0 || settings->mailboxHintDone == 0) {
            off = TRUE;
        }
        if (!off && settings->poseHintDone == 0) {
            sHintIdleTime += dt;
            if (sHintIdleTime >= 6000 && gRoundClock->running != 0) {
                gTutorial->startStep(0x10);
                sHintIdleTime = 0;
            }
        }
    }
}

static inline RouteMap* routeMap() {
    return gRouteMap;
}

static inline s32 gameState() {
    return subContext()->getState();
}

// Whether the game is in a state that has the route map: the pre-game screen or a level.
static inline s32 showsRouteMap() {
    return gameState() == 4 || gameState() == 5;
}

// Updates the shown elements, the timer, the result screen and the round's intro.
void UiManager::update(s32 dt) {
    u32 i;
    for (i = 0; i < count; i++) {
        GameObject* e = items[i];
        if (e->GameObject_IsActive()) {
            e->advance(dt);
        }
    }
    if (dt < timer) {
        timer -= dt;
    } else {
        clearTrick();
    }
    if (showsRouteMap()) {
        routeMap()->update(dt);
    }
    if (!isScreenShown()) {
        updateIntro(dt);
    }
}

// The result code of the action whose element is `e` (0: none).
s32 UiManager::findResult(UiElement* e) {
    UiManager_Action* a;
    s32 i;
    for (i = 0, a = gFrontEndActions; i < actionCounts[0]; i++, a++) {
        if (e == a->element) {
            return a->result;
        }
    }
    for (i = 0, a = gLevelActions; i < actionCounts[1]; i++, a++) {
        if (e == a->element) {
            return a->result;
        }
    }
    for (i = 0, a = gPreGameActions; i < actionCounts[2]; i++, a++) {
        if (e == a->element) {
            return a->result;
        }
    }
    for (i = 0, a = gCinemaActions; i < actionCounts[3]; i++, a++) {
        if (e == a->element) {
            return a->result;
        }
    }
    for (i = 0, a = gPaperActions; i < actionCounts[4]; i++, a++) {
        if (e == a->element) {
            return a->result;
        }
    }
    for (i = 0, a = gPakCheckActions; i < actionCounts[5]; i++, a++) {
        if (e == a->element) {
            return a->result;
        }
    }
    return 0;
}

void UiManager::setup() {
    introTime = -750;
    InputRouter* d = gInputRouter;
    bindWorld();
    unk6C = -1;
    screen = NULL;
    focus = NULL;
    prevFocus = NULL;
    prevScreen = NULL;
    unk60 = 0;
    unk64 = 0;
    unk68 = 0;
    screenShown = 0;
    unkB0 = 0;
    paused = 0;
    unkBC = 1;
    unkB8 = 0;
    unkC0 = 0;
    introRunning = 0;
    introStep = 0;
    mapShown = 0;
    inputRouter = d;
    names = gObjectNameTable;
    hud = new RoundHud;
    hud->initHouseCount();
}

// Chooses the action table gFrontEndActions.
void UiManager::useFrontEndActions() {
    UiManager_Action* a = gFrontEndActions;
    s32 n = 0;
    UiManager_Action* entry = a;
    while (TRUE) {
        s32 result = a->result;
        a++;
        if (result == UI_ACTIONS_END) {
            break;
        }
        n++;
        entry->element = (UiElement*)names->find(entry->name);
        entry++;
    }
    actionCounts[0] = n;
    actionCounts[1] = 0;
    actionCounts[2] = 0;
    actionCounts[3] = 0;
    actionCounts[4] = 0;
    result = 0;
}

// Chooses the action table gLevelActions.
void UiManager::useLevelActions() {
    UiManager_Action* a = gLevelActions;
    s32 n = 0;
    UiManager_Action* entry = a;
    while (TRUE) {
        s32 result = a->result;
        a++;
        if (result == UI_ACTIONS_END) {
            break;
        }
        n++;
        entry->element = (UiElement*)names->find(entry->name);
        entry++;
    }
    actionCounts[0] = 0;
    actionCounts[1] = n;
    actionCounts[2] = 0;
    actionCounts[3] = 0;
    actionCounts[4] = 0;
    result = 0;
}

// Chooses the action table gCinemaActions.
void UiManager::useCinemaActions() {
    UiManager_Action* a = gCinemaActions;
    s32 n = 0;
    UiManager_Action* entry = a;
    while (TRUE) {
        s32 result = a->result;
        a++;
        if (result == UI_ACTIONS_END) {
            break;
        }
        n++;
        entry->element = (UiElement*)names->find(entry->name);
        entry++;
    }
    actionCounts[3] = n;
    actionCounts[0] = 0;
    actionCounts[1] = 0;
    actionCounts[2] = 0;
    actionCounts[4] = 0;
    actionCounts[5] = 0;
    result = 0;
}

// Chooses the action table gPakCheckActions.
void UiManager::usePakCheckActions() {
    UiManager_Action* a = gPakCheckActions;
    s32 n = 0;
    UiManager_Action* entry = a;
    while (TRUE) {
        s32 result = a->result;
        a++;
        if (result == UI_ACTIONS_END) {
            break;
        }
        n++;
        entry->element = (UiElement*)names->find(entry->name);
        entry++;
    }
    actionCounts[5] = n;
    actionCounts[0] = 0;
    actionCounts[1] = 0;
    actionCounts[2] = 0;
    actionCounts[4] = 0;
    result = 0;
}

// Chooses the action table gPreGameActions.
void UiManager::usePreGameActions() {
    UiManager_Action* a = gPreGameActions;
    s32 n = 0;
    UiManager_Action* entry = a;
    while (TRUE) {
        s32 result = a->result;
        a++;
        if (result == UI_ACTIONS_END) {
            break;
        }
        n++;
        entry->element = (UiElement*)names->find(entry->name);
        entry++;
    }
    actionCounts[2] = n;
    actionCounts[0] = 0;
    actionCounts[1] = 0;
    actionCounts[3] = 0;
    actionCounts[4] = 0;
    actionCounts[5] = 0;
    result = 0;
}

// Chooses the action table gPaperActions.
void UiManager::usePaperActions() {
    UiManager_Action* a = gPaperActions;
    s32 n = 0;
    UiManager_Action* entry = a;
    while (TRUE) {
        s32 result = a->result;
        a++;
        if (result == UI_ACTIONS_END) {
            break;
        }
        n++;
        entry->element = (UiElement*)names->find(entry->name);
        entry++;
    }
    actionCounts[4] = n;
    actionCounts[0] = 0;
    actionCounts[1] = 0;
    actionCounts[2] = 0;
    actionCounts[3] = 0;
    actionCounts[5] = 0;
    result = 0;
}

// Deletes the elements and the HUD.
void UiManager::destroyElements() {
    u32 i;
    for (i = 0; i < count; i++) {
        GameObject* e = items[i];
        e->desc->removeObject(e);
        e->release();
        delete e;
    }
    delete[] items;
    clearItems();
    hud->release();
    delete hud;
}

// Shows screen `id` of screen_table's table.
void UiManager::showScreenById(s32 id) {
    showScreen(gScreenTable->getScreenName(id));
}

// Hides the shown screen.
void UiManager::hideScreen() {
    hideScreenElements();
    screen = NULL;
    screenShown = 0;
    inputRouter->setMode(1);
}

// Moves the focus to `e`.
void UiManager::moveFocus(UiElement* e) {
    focus->focusOut();
    e->focusIn();
    focus = e;
}

void UiManager::enterScreenByName(const char* name) {
    enterScreen((UiElement*)gObjectNameTable->find(name));
}

UiElement* UiManager::getList(UiElement* e) {
    return e->getLink(UI_LINK_LIST);
}

UiElement* UiManager::getChild(UiElement* e) {
    return e->getLink(UI_LINK_CHILD);
}

u32 UiManager::getHouseCount(const char* level) {
    return gRoute->getCount();
}

void UiManager::startObjects() {
    u32 i = 0;
    while (i < count) {
        GameObject* e = items[i];
        i++;
        e->startObject();
    }
    if (gGameSubContext->getState() == 5) {
        hud->findElements();
    }
}

// TIME's block type is not known: a word at 0x54 (types 3, 5 and 6 have one; read as 3).
void UiManager::setTimeValue(s32 value) {
    *(s32*)&((ObjectRecord_Props3*)gObjectNameTable->find("TIME")->props)->rowSpacing = value;
}

// TIME's block type is not known: a word at 0x54 (types 3, 5 and 6 have one; read as 3).
s32 UiManager::getTimeValue() {
    return *(s32*)&((ObjectRecord_Props3*)gObjectNameTable->find("TIME")->props)->rowSpacing;
}

// Goes back to the level select, focusing the element the manager kept (keptFocus).
void UiManager::returnToLevelSelect() {
    UiElement* keep = gUiManager->keptFocus;
    hideScreen();
    showScreen("LV1");
    moveFocus(keep);
}

static inline LevelTable* levelTable() {
    return gLevelTable;
}

// Whether level `level` can be played (unlocked, reached and available).
s32 UiManager::isLevelPlayable(u8 level) {
    LevelTable* levels = levelTable();
    GameSubContext* sub = gGameSubContext;
    s32 ok = levels->isAllowedAtDifficulty(level) != 0;
    if (sub->levelUnlocked[level] == 0) {
        ok = FALSE;
    }
    if (!levels->isLevelOpen(level)) {
        ok = FALSE;
    }
    return ok;
}

void UiManager::setTrickName(const char* text) {
    if (text == NULL) {
        trickName[0] = '\0';
        return;
    }
    strcpy(trickName, text);
    timer = 3000;
}

void UiManager::setTrickPoints(const char* text) {
    if (text == NULL) {
        trickPoints[0] = '\0';
        return;
    }
    gRoundHud->offsetPointsText();
    strcpy(trickPoints, text);
    timer = 3000;
}

// Shows the seconds a trick or ADDTIME gave, for 3/2/1 s by difficulty (NULL: none).
void UiManager::setTrickTime(const char* text) {
    if (text == NULL) {
        trickTime[0] = '\0';
        return;
    }
    strcpy(trickTime, text);
    switch (gGameSettings->difficulty) {
    case 0:
        timer = 3000;
        break;
    case 1:
        timer = 2000;
        break;
    case 2:
        timer = 1000;
        break;
    }
    gRoundHud->offsetTimeText();
}

// Moves the focus to link `slot` of the focused element, if it has one.
static inline s32 focusLink(UiManager* ui, s32 slot) {
    UiElement* next = ui->focus->getLink(slot);
    if (next != NULL) {
        ui->focus->focusOut();
        next->focusIn();
        ui->focus = next;
        return TRUE;
    }
    return FALSE;
}

// Routes a pad action to the focused element: up/down (through a list item's list, link 8)
// and left/right move the focus along links 4..7 when the element allows it, 0 selects (the
// result code; link 2 enters the back screen), 19 goes back (link 10, the "back" command 0x59,
// or the screen it came from), the others are the element's release and extra actions.
void UiManager::handleAction(u32 action) {
    UiElement* next;
    gUiCommandRegistry->resetIdleTimer();
    switch (action) {
    case 5: {
        s32 moved;
        if (focus->isListItem()) {
            next = focus->getLink(UI_LINK_LIST);
            moved = next->pressUp();
        } else {
            moved = focus->pressUp();
        }
        if (moved) {
            focusLink(this, UI_LINK_UP);
        }
        break;
    }
    case 6:
        focus->releaseUp();
        break;
    case 7: {
        s32 moved;
        if (focus->isListItem()) {
            next = focus->getLink(UI_LINK_LIST);
            moved = next->pressDown();
        } else {
            moved = focus->pressDown();
        }
        if (moved) {
            focusLink(this, UI_LINK_DOWN);
        }
        break;
    }
    case 8:
        focus->releaseDown();
        break;
    case 11:
        focus->pressCLeft();
        break;
    case 13:
        focus->pressCUp();
        break;
    case 15:
        focus->pressCDown();
        break;
    case 17:
        focus->pressCRight();
        break;
    case 3:
        if (focus->pressRight()) {
            focusLink(this, UI_LINK_RIGHT);
        }
        break;
    case 4:
        focus->releaseRight();
        break;
    case 1:
        if (focus->pressLeft()) {
            focusLink(this, UI_LINK_LEFT);
        }
        break;
    case 2:
        focus->releaseLeft();
        break;
    case 0: {
        focus->select();
        result = findResult(focus);
        next = focus->getLink(UI_LINK_SELECT);
        if (next != NULL) {
            enterScreen(next);
            next->playSound(0xFF);
        }
#if defined(VERSION_PAL)
        insertPakShown = 0;
#endif
        break;
    }
    case 19: {
#if defined(VERSION_PAL)
        insertPakShown = 0;
#endif
        next = focus->getLink(UI_LINK_BACK);
        if (next != NULL) {
            enterScreen(next);
            next->playSound(0xFF);
            break;
        }
        UiCommandRegistry* events = gUiCommandRegistry;
        if (events->run(focus->getProps()->names[UI_LINK_NAME], UI_EVENT_BACK, 0) == 0) {
            char* back = gUiManager->screen->callerName;
            if (back[0] != '\0') {
                gUiManager->hideScreen();
                gUiManager->showScreen(back);
            }
        }
        break;
    }
    }
}

// Leaves the shown screen for `next`, remembering the way back.
void UiManager::enterScreen(UiElement* next) {
    next->setCallerName(screen->props->names[0]);
    prevFocus = focus;
    prevScreen = screen;
    if (next->desc->objectClass == 3) {
        ((MenuNameEntry*)next)->setName("");
    }
    hideScreenElements();
    UiElement* e = next;
    focus = e;
    screen = e;
    showChain(e);
    screen->focusIn();
}

// Places element `e` at offset (x, y, z) in the frame of `anchor`'s model (its skeleton root,
// 0.1 nearer) and turns it with it.
void UiManager::placeAtPlayer(UiElement* e, GameObject* anchor, Vec3f offset) {
    Vec3f pos;
    Mat3f rot;
    Vec3f root;
    memset(&pos, 0, sizeof(pos));
    anchor->obj->obj->getSkeletonPos(&root);
    anchor->obj->obj->getRotation(&rot);
    pos.x = offset.x * rot.m[0][0];
    pos.y = offset.x * rot.m[0][1];
    pos.z = offset.x * rot.m[0][2];
    pos.x += offset.y * rot.m[1][0];
    pos.y += offset.y * rot.m[1][1];
    pos.z += offset.y * rot.m[1][2];
    pos.x += offset.z * rot.m[2][0];
    pos.y += offset.z * rot.m[2][1];
    pos.z += offset.z * rot.m[2][2];
    f32 scale = anchor->obj->obj->model->scale;
    pos.x += root.x * scale;
    pos.y += root.y * scale;
    pos.z = pos.z + root.z * scale + 0.1f;
    e->moveTo(&pos, 0);
    e->obj->obj->entity->setRotation(&rot);
}

// Whether the level has at least three flags, and more than when it was picked from the menu.
static inline s32 gotNewCoins(GameSubContext* sub) {
    return (s8)sub->countCoins((u8)sub->levelIndex) >= 3 &&
           (s8)sub->countCoins((u8)sub->levelIndex) > sub->coinsBefore;
}

// Back to the level select ("OPSC") after a round: hides the shown screen and focuses the next
// level's sign: the one whose coins opened a bonus level (sound 0xFC), the level the round
// opened (gNextLevelName, sound 0xFC), the next one in the chain if it is open and its target
// not reached, else the round's own level.
void UiManager::showLevelSelect() {
    char name[8];
    GameSubContext* sub = gGameSubContext;
    sub->frontEndScreen = 5;
    LevelTable* levels = gLevelTable;
    UiElement* sign = (UiElement*)gObjectNameTable->find(sub->levelSignName);
    hideScreen();
    showScreen("LV1");
    if (sign->getLink(UI_LINK_DOWN) != NULL) {
        if (gotNewCoins(sub)) {
            sign = sign->getLink(UI_LINK_DOWN);
            sign->playSound(0xFC);
            sub->unk5F8 = 0;
            moveFocus(sign);
            return;
        }
    }
    if (sign->getLink(UI_LINK_UP) != NULL) {
        sub->unk5F8 = 0;
        sign = sign->getLink(UI_LINK_UP);
        moveFocus(sign);
        return;
    }
    UiElement* right = sign->getLink(UI_LINK_RIGHT);
    if (right != NULL) {
        s32 index = gNextLevelIndex;
        s32 playable = isLevelPlayable(index);
        if (playable && D_8012795C == 0) {
            sign = (UiElement*)gObjectNameTable->find(gNextLevelName);
            sign->playSound(0xFC);
            sub->unk5F8 = 0;
            moveFocus(sign);
            return;
        }
        Name8_Copy(name, ((ObjectRecord_Props4*)right->props)->level);
        index = levels->findIndex(name);
        LevelInfo* info = levels->find(name);
        playable = isLevelPlayable(index);
        if (playable) {
            if (!levels->isTargetReached(index) && info->kind != 7) {
                sub->unk5F8 = 0;
                moveFocus(right);
                return;
            }
            sign = (UiElement*)gObjectNameTable->find(sub->levelSignName);
            moveFocus(sign);
            return;
        } else {
            sign = (UiElement*)gObjectNameTable->find(sub->levelSignName);
            Name8_Copy(name, ((ObjectRecord_Props4*)sign->props)->level);
            info = levels->find(name);
            if (info->kind == 7) {
                sign = (UiElement*)gObjectNameTable->find(sub->levelSignName);
                moveFocus(sign);
                return;
            }
            sign = sign->getLink(UI_LINK_LEFT);
            Name8_Copy(name, ((ObjectRecord_Props4*)sign->props)->level);
            s32 prev = levels->findIndex(name);
            info = levels->find(name);
            if (levels->isTargetReached(prev) || info->kind == 7) {
                sign = (UiElement*)gObjectNameTable->find(sub->levelSignName);
                moveFocus(sign);
                return;
            }
            moveFocus(sign);
            return;
        }
    }
    sign = (UiElement*)gObjectNameTable->find(sub->levelSignName);
    moveFocus(sign);
}
