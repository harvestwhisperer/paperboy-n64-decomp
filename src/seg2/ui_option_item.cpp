#include "common.h"
#include "types/ui_option_item.h"
#include "types/ui_manager.h"
#include "types/world_object.h"
#include "types/game.h"
#include "src/seg2/game_settings.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/text_renderer.h"

INCLUDE_RODATA("src/seg2/ui_option_item", D_800B7890);

// Selects the player's character (0 Paperboy, 1 Papergirl).
static inline void setCharacter(GameSettings* game, s32 girl) {
    game->setGirl(girl);
    game->blendCharacterAnims();
}

#ifdef NON_MATCHING
// differs: the ROM keeps gGameSettings in two registers (s0, s3), so the arms' calls are not shared
// Steps to the next option; "Paperboy" and "Papergirl" also pick the player's character.
void UiOptionItem::select() {
    UiCommandItem::select();
    ObjectRecord_Props2* desc = (ObjectRecord_Props2*)props;
    desc->nextOption();
    UiCommandRegistry* events = gUiCommandRegistry;
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_SELECT, desc->index);
    GameSettings* game = gGameSettings;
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
#else
INCLUDE_ASM("src/seg2/ui_option_item", select__12UiOptionItem);
#endif

INCLUDE_RODATA("src/seg2/ui_option_item", _vt.12UiOptionItem);

UiOptionItem::~UiOptionItem() {
}

UiOptionItem::UiOptionItem() {
}

void UiOptionItem::reset() {
    UiElement::reset();
}

#ifdef NON_MATCHING
// differs: the colour (5 or 1) is chosen by a branch and a jump, not set before the branch
// Draws the item, then its current option (in colour 5 when selected).
s32 UiOptionItem::render() {
    UiElement::render();
    TextRenderer* text = gTextRenderer;
    ObjectRecord_Props2* desc = (ObjectRecord_Props2*)props;
    text->scale = 1.0f;
    if (desc != NULL) {
        char* option = desc->options[desc->index];
        text->unk14 = this == gUiManager->focus ? 5 : 1;
        text->drawShadowed(option, this, 0.0f, 0.0f, 0.5f);
    }
    return 0;
}
#else
INCLUDE_ASM("src/seg2/ui_option_item", render__12UiOptionItem);
#endif

void UiOptionItem::advance(s32 dt) {
    obj->update(dt);
}

void UiOptionItem::release() {
    UiCommandItem::release();
}
