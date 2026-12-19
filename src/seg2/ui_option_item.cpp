#include "common.h"
#include "types/ui_option_item.h"
#include "types/ui_manager.h"
#include "types/world_object.h"
#include "types/game.h"
#include "src/seg2/game_settings.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/text_renderer.h"

// An unused "NULL" of a header's inline function.
static inline const char* nullName() {
    return "NULL";
}

void UiOptionItem::release() {
    UiCommandItem::release();
}

void UiOptionItem::advance(s32 dt) {
    obj->update(dt);
}

// Draws the item, then its current option (in colour 5 when selected).
s32 UiOptionItem::render() {
    UiElement::render();
    TextRenderer* text = gTextRenderer;
    ObjectRecord_Props2* desc = (ObjectRecord_Props2*)props;
    text->scale = 1.0f;
    if (desc != NULL) {
        char* option = desc->options[desc->index];
        if (this == gUiManager->focus) {
            text->unk14 = 5;
        } else {
            text->unk14 = 1;
        }
        text->drawShadowed(option, this, 0.0f, 0.0f, 0.5f);
    }
    return 0;
}

void UiOptionItem::reset() {
    UiElement::reset();
}

UiOptionItem::UiOptionItem() {
}

UiOptionItem::~UiOptionItem() {
}

// Selects the player's character (0 Paperboy, 1 Papergirl).
static inline void setCharacter(GameSettings* game, s32 girl) {
    game->setGirl(girl);
    game->blendCharacterAnims();
}

static inline GameSettings* gameSettings() {
    return gGameSettings;
}

// Steps to the next option; "Paperboy" and "Papergirl" also pick the player's character.
void UiOptionItem::select() {
    UiCommandItem::select();
    ObjectRecord_Props2* desc = (ObjectRecord_Props2*)props;
    desc->nextOption();
    UiCommandRegistry* events = gUiCommandRegistry;
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_SELECT, desc->index);
    GameSettings* game = gameSettings();
    char* option = desc->options[desc->index];
    if (strstr(option, "Paperboy") != NULL) {
        playSound(0xEB);
        setCharacter(game, 0);
    } else if (strstr(option, "Papergirl") != NULL) {
        playSound(0xEB);
        setCharacter(game, 1);
    } else {
        playSound(0xED);
    }
}
