#ifndef IDS_OBJECTS_H
#define IDS_OBJECTS_H

/* ObjectDesc::kind (OCB keyword Kind). In the archive the second letter of the description's
 * name follows it (285 of the 292 with such a name): A animal, C person, O prop, S structure,
 * V vehicle ("SAdog", "SVcar"). */
#define OBJKIND_ANIMAL 1
#define OBJKIND_PERSON 2
#define OBJKIND_UI 3        // UI elements, icons, pickups
#define OBJKIND_PROP 4
#define OBJKIND_STRUCTURE 5 // houses, big trees, monuments
#define OBJKIND_VEHICLE 8
#define OBJKIND_SKY 9       // "sksunny", "sknight", ...

/* ObjectDesc::objectClass (OCB keyword Class): the class GameObjectManager::makeObject or
 * UiManager::buildElements makes for a description. 1, 16, 19 and 26 have no maker. */
#define OBJCLASS_UI_COMMAND 2
#define OBJCLASS_UI_NAME_ENTRY 3
#define OBJCLASS_PULSING 4
#define OBJCLASS_UI_SOUND_SLIDER 5
#define OBJCLASS_HOUSE 6
#define OBJCLASS_UI_LEVEL_SIGN 7
#define OBJCLASS_UI_CAPTION_LIST 8
#define OBJCLASS_BACKDROP 9
#define OBJCLASS_BRIGHT 10
#define OBJCLASS_PLAYER 11
#define OBJCLASS_COLLECTABLE 12
#define OBJCLASS_VEHICLE 13
#define OBJCLASS_NEWSPAPER 14
#define OBJCLASS_CHARACTER 15
#define OBJCLASS_UI_MODEL 17
#define OBJCLASS_SCRIPTED 18
#define OBJCLASS_COLLIDE 20
#define OBJCLASS_UI_SLIDER 21
#define OBJCLASS_UI_OPTION 22
#define OBJCLASS_CAMERA_DRIVER 23
#define OBJCLASS_CHASE_CAMERA 24
#define OBJCLASS_UI_LEVEL_INTRO 25
#define OBJCLASS_UI_RESULTS 27
#define OBJCLASS_UI_CAPTION 28
#define OBJCLASS_UI_TITLE_FLIGHT 29
#define OBJCLASS_UI_SCROLL_LINES 30
#define OBJCLASS_UI_BACKGROUND 31
#define OBJCLASS_UI_PAK_MENU 32

#endif
