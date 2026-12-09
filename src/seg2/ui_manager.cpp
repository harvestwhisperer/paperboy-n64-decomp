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
#include "src/seg2/route_map.h"
#include "src/seg2/screen_table.h"
#include "src/seg2/object_desc.h"
#include "src/seg2/player.h"
#include "src/seg3/ui_scroll_list.h"
#include "types/menu_name_entry.h"
#include "types/menu_text_scroller.h"
#include "types/world_object_factory.h"
#include "types/object_record.h"
#include "types/sound_menu_slider.h"
#include "types/ui_vertical_slider.h"
#include "types/level_sign.h"
#include "types/ui_model_item.h"
#include "types/ui_option_item.h"
#include "types/unk_800B5968.h"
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

INCLUDE_RODATA("src/seg2/ui_manager", D_800B6190);

INCLUDE_RODATA("src/seg2/ui_manager", D_800B6198);

INCLUDE_RODATA("src/seg2/ui_manager", D_800B61A0);

INCLUDE_RODATA("src/seg2/ui_manager", D_800B61A4);

INCLUDE_RODATA("src/seg2/ui_manager", D_800B61AC);

INCLUDE_RODATA("src/seg2/ui_manager", D_800B61B4);

INCLUDE_RODATA("src/seg2/ui_manager", D_800B61B8);

INCLUDE_RODATA("src/seg2/ui_manager", D_800B61C0);

INCLUDE_RODATA("src/seg2/ui_manager", D_800B61C8);

INCLUDE_ASM("src/seg2/ui_manager", draw__8RoundHud);

INCLUDE_ASM("src/seg2/ui_manager", updateTimeWarning__8RoundHud);

INCLUDE_ASM("src/seg2/ui_manager", drawTime__8RoundHudP12TextRendererP12Unk_800C3A18);

INCLUDE_RODATA("src/seg2/ui_manager", D_800B6240);

INCLUDE_RODATA("src/seg2/ui_manager", D_800B6318);

INCLUDE_ASM("src/seg2/ui_manager", drawCrashQuip__8RoundHudP12TextRendererP15ObjectNameTable);

INCLUDE_RODATA("src/seg2/ui_manager", D_800B6330);

INCLUDE_ASM("src/seg2/ui_manager", drawScore__8RoundHudP12TextRendererP15ObjectNameTable);

INCLUDE_RODATA("src/seg2/ui_manager", D_800B63DC);

INCLUDE_ASM("src/seg2/ui_manager", drawPapers__8RoundHudP12TextRendererP15ObjectNameTable);

INCLUDE_ASM("src/seg2/ui_manager", drawPowerUp__8RoundHudP15ObjectNameTable);

INCLUDE_ASM("src/seg2/ui_manager", drawBonusIcons__8RoundHudP15ObjectNameTableP9UiManager);

INCLUDE_ASM("src/seg2/ui_manager", setBar__8RoundHudScScPCc);

void RoundHud::flashHighlight() {
    unk0 = 15;
}

// Resets the bar element `name`'s material (the material set's getMaterial(0)).
void RoundHud::resetBar(const char* name) {
    gObjectNameTable->find(name)->obj->obj->materials->getMaterial(0);
}

INCLUDE_ASM("src/seg2/ui_manager", drawCountdown__8RoundHudP12TextRendererP15ObjectNameTableP9UiManager);

void RoundHud::func_800DC160() {
}

// Writes `n` as tally marks: n % 10 '+', then n / 10 '*'.
void RoundHud::formatTally(u8 n, char* out) {
    if (n != 0) {
        u8 tens = n / 10;
        u8 ones = n % 10;
        s32 i;
        for (i = 0; i < ones; i++) {
            *out++ = '+';
        }
        for (i = 0; i < tens; i++) {
            *out++ = '*';
        }
        *out = '\0';
    }
}

void RoundHud::func_800DC1EC() {
}

void RoundHud::release() {
}

// Draws the route map's mini map while it is shown.
void RoundHud::drawMiniMap() {
    RouteMap* map = gRouteMap;
    if (*(s32*)map->pad64 != 0) {
        ::drawMiniMap(map);
    }
}

void RoundHud::drawMapScreen() {
    if (gUiManager->unkC4 != 0) {
        gRouteMap->drawMap();
    }
}

INCLUDE_ASM("src/seg2/ui_manager", drawScoreNote__8RoundHudP12TextRendererP15ObjectNameTableP9UiManager);

void RoundHud::offsetPowerUpIcon() {
    unk34 = -5.0f;
    unk38 = -8.0f;
}

// Places the "SUB" text by the level's kind.
#ifdef NON_MATCHING
// differs: the else value is loaded before the test instead of in its own branch
void RoundHud::offsetSubText() {
    f32 x;
    if (gLevelTable->levels[gGameSubContext->unkE4]->unk24 == 1) {
        x = 12.0f;
    } else {
        x = -1.0f;
    }
    unk2C = x;
    unk30 = -12.0f;
}
#else
INCLUDE_ASM("src/seg2/ui_manager", offsetSubText__8RoundHud);
#endif

void RoundHud::offsetScoreText() {
    unk24 = -1.0f;
    unk28 = -12.0f;
}

#ifdef NON_MATCHING
// differs: matches; "CAMERA CONTROL MODE" is a literal of draw__8RoundHud (asm), which uses it first
// While the pause menu is in camera mode: "CAMERA CONTROL MODE" on the score element.
void RoundHud::drawCameraMode() {
    if (gGameSession->unk90 == 1) {
        gTextRenderer->draw("CAMERA CONTROL MODE", scor, 0.0f, 0.0f, 1.5f);
    }
}
#else
INCLUDE_ASM("src/seg2/ui_manager", drawCameraMode__8RoundHud);
#endif

#ifdef NON_MATCHING
// differs: matches; its names are the literals at the head of .rodata (a header inline's), which asm keeps there
void RoundHud::findElements() {
    ObjectNameTable* names = gObjectNameTable;
    dumy = names->find("DUMY");
    puf = names->find("PUF");
    ihlt = names->find("IHLT");
    ibos = names->find("IBOS");
    sub = names->find("SUB");
    scor = names->find("SCOR");
    time = names->find("TIME");
}
#else
INCLUDE_ASM("src/seg2/ui_manager", findElements__8RoundHud);
#endif

void RoundHud::initHouseCount() {
    unk20 = gLevelTable->calcRemaining();
}

void RoundHud::pulseIbos() {
    unk10 = 1.0f;
}

void RoundHud::pulseIhlt() {
    unkC = 1.0f;
}

INCLUDE_RODATA("src/seg2/ui_manager", D_800B6530);

INCLUDE_RODATA("src/seg2/ui_manager", D_800B6548);

INCLUDE_RODATA("src/seg2/ui_manager", D_800B6580);

INCLUDE_RODATA("src/seg2/ui_manager", D_800B6588);

INCLUDE_RODATA("src/seg2/ui_manager", D_800B6590);

INCLUDE_RODATA("src/seg2/ui_manager", D_800B661C);

#if defined(VERSION_PAL)
INCLUDE_RODATA("src/seg2/ui_manager", D_pal_800B6890);

#endif
#if defined(VERSION_US)
INCLUDE_RODATA("src/seg2/ui_manager", D_800B67C0);

#endif

RoundHud::~RoundHud() {
    gRoundHud = NULL;
}

RoundHud::RoundHud() {
    gRoundHud = this;
    unk0 = 0;
    unk4 = 0;
    powerUp = 0;
    unkC = 0;
    unk10 = 0;
    unk14 = 0;
    unk18 = 0;
    medal = 0;
    unk20 = 0;
    unk24 = 0;
    unk28 = 0;
    unk2C = 0;
    unk30 = 0;
    unk34 = 0;
    unk38 = 0;
    puIcon = NULL;
    puf = NULL;
    ihlt = NULL;
    ibos = NULL;
    sub = NULL;
    scor = NULL;
    time = NULL;
    dumy = NULL;
}

INCLUDE_ASM("src/seg2/ui_manager", draw__9UiManager);

// Puts the HUD camera back where saveCamera found it, with a fixed window, and applies it.
void UiManager::setHudCamera() {
    N64Camera* camera = gCameraRig->unkC;
    GolRenderDevice* dev = (GolRenderDevice*)gGameContextPtr->unk48->unk78;
    CameraWindow window;
    camera->node->setPosition(&camPos.x);
    camera->flags |= 1;
    camera->node->setForwardUp(&camForward.x, &camUp.x);
    camera->flags |= 1;
    camera->farClip = camFar;
    camera->flags |= 2;
    window.left = -2.0f;
    window.top = -1.5f;
    window.right = 2.0f;
    window.bottom = 1.5f;
    camera->setWindow(&window);
    dev->setCamera(camera);
    dev->applyCamera();
}

INCLUDE_ASM("src/seg2/ui_manager", buildElements__9UiManagerP12ObjectRecordl);

// Shows the screen whose first element is named `name` and focuses it.
void UiManager::showScreen(const char* name) {
    UiElement* e;
    gScreenShownTime = gGameSubContext->unk178;
    strcpy(gLastScreenName, name);
    e = (UiElement*)names->find(name);
    focus = e;
    screen = e;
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
    screen->focusIn();
    unk40->setMode(0);
    unk70 = 1;
}

INCLUDE_ASM("src/seg2/ui_manager", updateResult__9UiManager);

INCLUDE_RODATA("src/seg2/ui_manager", D_800B68C8);

INCLUDE_RODATA("src/seg2/ui_manager", D_800B68D0);

INCLUDE_ASM("src/seg2/ui_manager", updateIntro__9UiManagerUl);

// vfunc4: updates the shown elements, the timer, the result screen and the round's intro.
void UiManager::update(s32 dt) {
    u32 i;
    for (i = 0; i < count; i++) {
        GameObject* e = items[i];
        if (e->flags & 1) {
            e->advance(dt);
        }
    }
    if (dt < timer) {
        timer -= dt;
    } else {
        timer = 0;
    }
    s32 round = FALSE;
    if (gGameSubContext->getState() == 4) {
        round = TRUE;
    } else if (gGameSubContext->getState() == 5) {
        round = TRUE;
    }
    if (round) {
        gRouteMap->update(dt);
    }
    if (unk70 == 0) {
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

INCLUDE_ASM("src/seg2/ui_manager", handleAction__9UiManagerUl);

// Leaves the shown screen for `next`, remembering the way back.
void UiManager::enterScreen(UiElement* next) {
    UiElement* e;
    next->setCallerName(screen->props->names[0]);
    prevFocus = focus;
    prevScreen = screen;
    if (next->desc->unk64 == 3) {
        ((MenuNameEntry*)next)->setName("");
    }
    for (e = screen; e != NULL; e = e->getLink(UI_LINK_NEXT)) {
        e->disappear();
        UiElement* child = e->getLink(UI_LINK_CHILD);
        if (child != NULL) {
            hideChain(child);
        }
    }
    e = next;
    focus = e;
    screen = e;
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
    screen->focusIn();
}

INCLUDE_ASM("src/seg2/ui_manager", placeAtPlayer);

INCLUDE_ASM("src/seg2/ui_manager", showLevelSelect__9UiManager);

// Shows a trick's score text, for 3/2/1 s by difficulty (NULL: none).
void UiManager::setTrickScore(const char* text) {
    if (text == NULL) {
        unkAA[0] = '\0';
        return;
    }
    strcpy(unkAA, text);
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
    gRoundHud->offsetScoreText();
}

void UiManager::setTrickPoints(const char* text) {
    if (text == NULL) {
        unk9E[0] = '\0';
        return;
    }
    gRoundHud->offsetSubText();
    strcpy(unk9E, text);
    timer = 3000;
}

void UiManager::setTrickName(const char* text) {
    if (text == NULL) {
        unk80[0] = '\0';
        return;
    }
    strcpy(unk80, text);
    timer = 3000;
}

// Whether level `level` can be played (unlocked, reached and available).
static inline LevelTable* levelTable() {
    return gLevelTable;
}

s32 UiManager::isLevelPlayable(u8 level) {
    LevelTable* levels = levelTable();
    GameSubContext* sub = gGameSubContext;
    s32 ok = levels->isAllowedAtDifficulty(level) != 0;
    if (sub->unk24[level] == 0) {
        ok = FALSE;
    }
    if (!levels->isLevelOpen(level)) {
        ok = FALSE;
    }
    return ok;
}

// Goes back to the level select, focusing the element the manager kept (unk5C).
void UiManager::returnToLevelSelect() {
    UiElement* e;
    UiElement* keep = gUiManager->unk5C;
    for (e = screen; e != NULL; e = e->getLink(UI_LINK_NEXT)) {
        e->disappear();
        UiElement* child = e->getLink(UI_LINK_CHILD);
        if (child != NULL) {
            hideChain(child);
        }
    }
    screen = NULL;
    unk70 = 0;
    unk40->setMode(1);
    showScreen(D_800B6590);
    focus->focusOut();
    keep->focusIn();
    focus = keep;
}

#ifdef NON_MATCHING
// differs: matches; its "TIME" is updateIntro's literal, which asm keeps
// TIME's block type is not known: a word at 0x54 (types 3, 5 and 6 have one; read as 3).
s32 UiManager::getTimeValue() {
    return ((ObjectRecord_Props3*)gObjectNameTable->find("TIME")->props)->unk54;
}
#else
INCLUDE_ASM("src/seg2/ui_manager", getTimeValue__9UiManager);
#endif

#ifdef NON_MATCHING
// differs: matches; its "TIME" is updateIntro's literal, which asm keeps
// TIME's block type is not known: a word at 0x54 (types 3, 5 and 6 have one; read as 3).
void UiManager::setTimeValue(s32 value) {
    ((ObjectRecord_Props3*)gObjectNameTable->find("TIME")->props)->unk54 = value;
}
#else
INCLUDE_ASM("src/seg2/ui_manager", setTimeValue__9UiManagerl);
#endif

// vfunc6.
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

u32 UiManager::getHouseCount(const char* level) {
    return gRoute->getCount();
}

UiElement* UiManager::getChild(UiElement* e) {
    return e->getLink(UI_LINK_CHILD);
}

UiElement* UiManager::getList(UiElement* e) {
    return e->getLink(8);
}

void UiManager::enterScreenByName(const char* name) {
    enterScreen((UiElement*)gObjectNameTable->find(name));
}

// Moves the focus to `e`.
void UiManager::moveFocus(UiElement* e) {
    focus->focusOut();
    e->focusIn();
    focus = e;
}

// Hides the shown screen.
void UiManager::hideScreen() {
    UiElement* e;
    for (e = screen; e != NULL; e = e->getLink(UI_LINK_NEXT)) {
        e->disappear();
        UiElement* child = e->getLink(UI_LINK_CHILD);
        if (child != NULL) {
            hideChain(child);
        }
    }
    screen = NULL;
    unk70 = 0;
    unk40->setMode(1);
}

// Shows screen `id` of screen_table's table.
void UiManager::showScreenById(s32 id) {
    showScreen(gScreenTable->getScreenName(id));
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

// Chooses the action table D_80128024.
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

// Chooses the action table D_80128020.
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

// Chooses the action table D_80128028.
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

// Chooses the action table D_8012801C.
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

// Chooses the action table D_80128018.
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

// Chooses the action table D_80128014.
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

void UiManager::setup() {
    unk7C = -750;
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
    unk70 = 0;
    unkB0 = 0;
    unkB4 = 0;
    unkBC = 1;
    unkB8 = 0;
    unkC0 = 0;
    unk74 = 0;
    unk78 = 0;
    unkC4 = 0;
    unk40 = d;
    names = gObjectNameTable;
    hud = new RoundHud;
    hud->initHouseCount();
}

GameObject* UiManager::findElement(const char* name) {
    return names->find(name);
}

// Hides the shown screen's elements.
void UiManager::hideScreenElements() {
    UiElement* e;
    for (e = screen; e != NULL; e = e->getLink(UI_LINK_NEXT)) {
        e->disappear();
        UiElement* child = e->getLink(UI_LINK_CHILD);
        if (child != NULL) {
            hideChain(child);
        }
    }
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

void UiManager::hideElement(GameObject* e) {
    e->disappear();
}

// Shows the screen's elements again and focuses its first.
void UiManager::reshowScreen() {
    UiElement* e;
    for (e = screen; e != NULL; e = e->getLink(UI_LINK_NEXT)) {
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
    screen->focusIn();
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

void UiManager::showElement(UiElement* e) {
    e->focusOut();
    if (e->props->hidden != 0) {
        e->disappear();
    } else {
        e->appear();
    }
}

// Deletes element `e`.
void UiManager::destroyElement(GameObject* e) {
    e->desc->removeObject(e);
    e->release();
    delete e;
}

// Registers an element under its record's name, hidden (addElement, inlined).
static inline void registerElement(ObjectRecord* desc, UiElement* e) {
    if (desc->props != NULL) {
        gObjectNameTable->add(desc->props->names[0], e);
        e->disappear();
    }
}

// Makes a model item (ui_model_item) for record `desc`.
UiElement* UiManager::makeModelItem(ObjectRecord* desc) {
    WorldObject* obj = unk18->createAnim(desc->desc, desc->variant);
    UiModelItem* e = new UiModelItem;
    e->GameObject::setWorldObject(obj);
    registerElement(desc, e);
    return e;
}

// Registers an element under its record's name, hidden.
void UiManager::addElement(ObjectRecord* desc, UiElement* e) {
    registerElement(desc, e);
}

// Makes a name-entry field or key (MenuNameEntry) for `desc`.
UiElement* UiManager::makeNameEntry(ObjectRecord* desc) {
    WorldObject* model = unk18->createAnim(desc->desc, desc->variant);
    MenuNameEntry* e = new MenuNameEntry;
    e->GameObject::setWorldObject(model);
    addElement(desc, e);
    return e;
}

// Makes a slider (UiVerticalSlider) for `desc`.
UiElement* UiManager::makeSlider(ObjectRecord* desc) {
    WorldObject* model = unk18->createAnim(desc->desc, desc->variant);
    UiVerticalSlider* e = new UiVerticalSlider;
    e->GameObject::setWorldObject(model);
    addElement(desc, e);
    return e;
}

// Makes a sound slider (SoundMenuSlider) for `desc`.
UiElement* UiManager::makeSoundSlider(ObjectRecord* desc) {
    WorldObject* model = unk18->createAnim(desc->desc, desc->variant);
    SoundMenuSlider* e = new SoundMenuSlider;
    e->GameObject::setWorldObject(model);
    addElement(desc, e);
    return e;
}

// Makes an option item (ui_option_item) for record `desc`.
UiElement* UiManager::makeOptionItem(ObjectRecord* desc) {
    WorldObject* obj = unk18->createAnim(desc->desc, desc->variant);
    UiOptionItem* e = new UiOptionItem;
    e->GameObject::setWorldObject(obj);
    addElement(desc, e);
    return e;
}

// Makes a level sign (LevelSign) for `desc`.
UiElement* UiManager::makeLevelSign(ObjectRecord* desc) {
    WorldObject* model = unk18->createAnim(desc->desc, desc->variant);
    LevelSign* e = new LevelSign;
    e->GameObject::setWorldObject(model);
    addElement(desc, e);
    return e;
}

// Makes a backdrop element (ui_background_item) for record `desc`.
UiElement* UiManager::func_800DF504(ObjectRecord* desc) {
    WorldObject* obj = unk18->createAnim(desc->desc, desc->variant);
    Unk_800B5968* e = new Unk_800B5968;
    e->GameObject::setWorldObject(obj);
    addElement(desc, e);
    return e;
}

// Makes scrolling lines (MenuTextScroller) for `desc`.
UiElement* UiManager::makeScrollLines(ObjectRecord* desc) {
    WorldObject* model = unk18->createAnim(desc->desc, desc->variant);
    MenuTextScroller* e = new MenuTextScroller;
    e->GameObject::setWorldObject(model);
    addElement(desc, e);
    return e;
}

// Makes the title screen's camera flight (ui_title_screen) for record `desc`.
UiElement* UiManager::makeTitleFlight(ObjectRecord* desc) {
    WorldObject* obj = unk18->createAnim(desc->desc, desc->variant);
    UiTitleScreen* e = new UiTitleScreen;
    e->GameObject::setWorldObject(obj);
    addElement(desc, e);
    return e;
}

// Makes the Controller Pak menu (controller_pak_menu) for record `desc`.
UiElement* UiManager::makePakMenu(ObjectRecord* desc) {
    WorldObject* obj = unk18->createAnim(desc->desc, desc->variant);
    ControllerPakMenu* e = new ControllerPakMenu;
    e->GameObject::setWorldObject(obj);
    addElement(desc, e);
    return e;
}

// Makes a caption (ui_caption) for record `desc`.
UiElement* UiManager::makeCaption(ObjectRecord* desc) {
    WorldObject* obj = unk18->createAnim(desc->desc, desc->variant);
    UiCaption* e = new UiCaption;
    e->GameObject::setWorldObject(obj);
    addElement(desc, e);
    return e;
}

// Makes the results screen (ui_round_results) for record `desc`.
UiElement* UiManager::makeResults(ObjectRecord* desc) {
    WorldObject* obj = unk18->createAnim(desc->desc, desc->variant);
    UiRoundResults* e = new UiRoundResults;
    e->GameObject::setWorldObject(obj);
    addElement(desc, e);
    return e;
}

// Makes the level intro (ui_level_intro) for record `desc`.
UiElement* UiManager::makeLevelIntro(ObjectRecord* desc) {
    WorldObject* obj = unk18->createAnim(desc->desc, desc->variant);
    UiLevelIntro* e = new UiLevelIntro;
    e->GameObject::setWorldObject(obj);
    addElement(desc, e);
    return e;
}

// Makes the scrolling caption list (ui_scroll_list) for record `desc`.
UiElement* UiManager::makeCaptionList(ObjectRecord* desc) {
    WorldObject* obj = unk18->createAnim(desc->desc, desc->variant);
    UiScrollList* e = new UiScrollList;
    e->GameObject::setWorldObject(obj);
    addElement(desc, e);
    return e;
}

// Makes a command button (ui_command_item); its model is variant 0 for record `desc`.
UiElement* UiManager::makeCommandItem(ObjectRecord* desc) {
    WorldObject* obj = unk18->createAnim(desc->desc, 0);
    UiCommandItem* e = new UiCommandItem;
    e->GameObject::setWorldObject(obj);
    addElement(desc, e);
    return e;
}

// Saves the HUD camera's orientation, far clip and position.
void UiManager::saveCamera() {
    N64Camera* camera = gCameraRig->unkC;
    camera->node->getForwardUp(&camForward.x, &camUp.x);
    camFar = camera->farClip;
    camera->node->getPosition(&camPos.x);
}

INCLUDE_RODATA("src/seg2/ui_manager", _vt.9UiManager);

UiManager::~UiManager() {
    gUiManager = NULL;
}

UiManager::UiManager() {
    gUiManager = this;
    unk20 = 0;
    actionCounts[0] = 0;
    actionCounts[1] = 0;
    actionCounts[2] = 0;
    actionCounts[3] = 0;
    actionCounts[5] = 0;
    unk5C = NULL;
    unkC8 = 0;
    unk80[0] = '\0';
    unk9E[0] = '\0';
    unkAA[0] = '\0';
#if defined(VERSION_PAL)
    timer = 1000;
    unk12C = 0;
#else
    timer = 1000;
#endif
}

#if defined(VERSION_PAL)
s32 UiManager::func_pal_800DFCAC() {
    return unk12C;
}

void UiManager::func_pal_800DFCB8(s32 value) {
    unk12C = value;
}

#endif
void UiManager::setResult(s32 value) {
    result = value;
}

UiElement* UiManager::getKeptFocus() {
    return unk5C;
}

char* UiManager::getScoreNoteText() {
    return unkD6;
}

char* UiManager::getScoreNoteTitle() {
    return unkCC;
}

s32 UiManager::isScoreNoteShown() {
    return unkC8;
}

s32 UiManager::isMapShown() {
    return unkC4;
}

s32 UiManager::getIntroStep() {
    return unk78;
}

char* UiManager::getTrickScore() {
    return unkAA;
}

char* UiManager::getTrickPoints() {
    return unk9E;
}

char* UiManager::getTrickName() {
    return unk80;
}

s32 UiManager::isIntroRunning() {
    return unk74;
}

s32 UiManager::func_800DFB48() {
    return unk6C;
}

UiElement* UiManager::getPrevScreen() {
    return prevScreen;
}

UiElement* UiManager::getPrevFocus() {
    return prevFocus;
}

s32 UiManager::func_800DFB6C() {
    return unkBC;
}

s32 UiManager::func_800DFB78() {
    return unk60;
}

s32 UiManager::isPaused() {
    return unkB4;
}

s32 UiManager::isScreenShown() {
    return unk70;
}

s32 UiManager::isTrickShown() {
    return timer > 0;
}

f32 UiManager::func_800DFBA8() {
    return unk68;
}

void UiManager::setKeptFocus(UiElement* e) {
    unk5C = e;
}

void UiManager::clearTrick() {
    timer = 0;
}

void UiManager::setScoreNoteText(const char* text) {
    strcpy(unkD6, text);
    unkC8 = 1;
}

void UiManager::setScoreNoteTitle(const char* text) {
    strcpy(unkCC, text);
    unkC8 = 1;
}

void UiManager::setScoreNoteShown(s32 value) {
    unkC8 = value;
}

void UiManager::setMapShown(s32 value) {
    unkC4 = value;
}

void UiManager::setIntroStep(s32 value) {
    unk78 = value;
}

void UiManager::setIntroRunning(s32 value) {
    unk74 = value;
}

void UiManager::setPrevScreen(UiElement* e) {
    prevScreen = e;
}

void UiManager::setPrevFocus(UiElement* e) {
    prevFocus = e;
}

void UiManager::func_800DFC54(s32 value) {
    unkBC = value;
}

void UiManager::func_800DFC5C(s32 value) {
    unk60 = value;
}

void UiManager::func_800DFC64(s32 value) {
    unk6C = value;
}

void UiManager::setPaused(s32 value) {
    unkB4 = value;
}

void UiManager::setScreenShown(s32 value) {
    unk70 = value;
}

void UiManager::func_800DFC7C(s32 value) {
    unkB0 = value;
}

void UiManager::func_800DFC84(s32 value) {
    unkB8 = value;
}

void UiManager::func_800DFC8C(f32 value) {
    unk68 = value;
}

void UiManager::setFocus(UiElement* e) {
    focus = e;
}

UiElement* UiManager::getFocus() {
    return focus;
}

UiElement* UiManager::getScreen() {
    return screen;
}

UiManager* UiManager::getInstance() {
    return gUiManager;
}
