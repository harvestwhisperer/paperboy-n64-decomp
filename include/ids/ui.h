#ifndef IDS_UI_H
#define IDS_UI_H

/* Slots of a UI element's links (ObjectRecord_Props::names, UiElement::links): the LDB link
 * keywords 0x56..0x5F, 0x82 (docs/resources.md, LDB). Slot 9 (keyword 0x82) has no known use. */
#define UI_LINK_NAME 0   // the element's own name (UiName)
#define UI_LINK_NEXT 1   // the next element of the same screen
#define UI_LINK_SELECT 2 // the screen entered on select
#define UI_LINK_CHILD 3  // the element group shown with this one
#define UI_LINK_UP 4
#define UI_LINK_DOWN 5
#define UI_LINK_LEFT 6
#define UI_LINK_RIGHT 7
#define UI_LINK_LIST 8
#define UI_LINK_BACK 10  // the screen the "back" action opens
#define UI_LINK_COUNT 11

/* Events of the UI command table (UiCommandRegistry::run): LDB keywords, the link ones reused. */
#define UI_EVENT_SELECT 0x58
#define UI_EVENT_BACK 0x59
#define UI_EVENT_UP 0x5B
#define UI_EVENT_DOWN 0x5C
#define UI_EVENT_RIGHT 0x5D
#define UI_EVENT_LEFT 0x5E
#define UI_EVENT_FOCUS 0x7A
#define UI_EVENT_UNFOCUS 0x7B
#define UI_EVENT_TICK 0x98

#endif
