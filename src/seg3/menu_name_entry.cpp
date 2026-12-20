#include "common.h"
#include "types/menu_name_entry.h"
#include "types/ui_manager.h"
#include "types/anim_world_object.h"
#include "types/odb_file.h"
#include "types/track_obj.h"
#include "types/object_name_table.h"
#include "types/game_settings.h"
#include "types/cheat_codes.h"
#include "types/gol_animated_entity.h"
#include "types/text_renderer.h"
#include "src/seg2/object_name_table.h"
#include "src/seg2/game_settings.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/cheat_codes.h"
#include "src/seg2/text_renderer.h"
#include "ids/tokens/obb.h"

// An unused "NULL" of a header's inline function.
static inline const char* nullName() {
    return "NULL";
}

// Blends the animated entity into animation `anim`.
static inline void blendTo(GolAnimatedEntity* e, u16 anim) {
    e->blendAnim = anim;
    e->flags &= ~(ENTITY_BLENDING | ENTITY_LOOPING | ENTITY_FINISHED | ENTITY_NEXT_LOOPING);
    e->flags |= ENTITY_QUEUED;
    e->flags |= ENTITY_NEXT_LOOPING;
}

void MenuNameEntry::releaseRight() {
}

void MenuNameEntry::releaseLeft() {
}

void MenuNameEntry::releaseDown() {
}

void MenuNameEntry::releaseUp() {
}

void MenuNameEntry::pressCLeft() {
}

void MenuNameEntry::pressCUp() {
}

void MenuNameEntry::pressCDown() {
}

void MenuNameEntry::pressCRight() {
}

void MenuNameEntry::incLength() {
    len++;
}

char* MenuNameEntry::getName() {
    return name;
}

u8 MenuNameEntry::getLength() {
    return len;
}

void MenuNameEntry::func_80137088() {
    unk19C = 1;
}

void MenuNameEntry::func_80137080() {
    unk19C = 0;
}

void MenuNameEntry::reset() {
    UiElement::reset();
    getWorldObject()->obj->animEntity->flags |= ENTITY_PLAYING;
    s32 anim = (u8)((AnimWorldObject*)getWorldObject())->data->indexOf(OBB_AS_IDLE);
    if (anim != 0xFF) {
        getWorldObject()->obj->animEntity->setAnim(anim);
    }
}

void MenuNameEntry::advance(s32 dt) {
    obj->update(dt);
}

void MenuNameEntry::release() {
    UiElement::release();
}

s32 MenuNameEntry::pressDown() {
    if (gUiManager->getChild(this) != NULL) {
        unk19C = 1;
    }
    return 1;
}

s32 MenuNameEntry::pressUp() {
    return 1;
}

s32 MenuNameEntry::pressLeft() {
    return 1;
}

s32 MenuNameEntry::pressRight() {
    return 1;
}

MenuNameEntry::MenuNameEntry() {
    unk19C = 0;
    len = 0;
    name[0] = '\0';
    name2[0] = '\0';
    focused = 0;
}

MenuNameEntry::~MenuNameEntry() {
}

// Loses the focus: plays animations 0xC4 and 0x4D.
void MenuNameEntry::focusOut() {
    s32 anim = (u8)((AnimWorldObject*)getWorldObject())->data->indexOf(OBB_AS_UNFOCUS);
    if (anim != 0xFF) {
        getWorldObject()->obj->animEntity->setAnim(anim);
    }
    anim = (u8)((AnimWorldObject*)getWorldObject())->data->indexOf(OBB_AS_IDLE);
    if (anim != 0xFF) {
        blendTo(getWorldObject()->obj->animEntity, anim);
    }
    focused = 0;
}

// Gains the focus: clears the entry, plays animations 0xC2 and 0xC3 and sound 0xEC; a key tells
// the hub (action 7).
void MenuNameEntry::focusIn() {
    len = 0;
    name[0] = '\0';
    name2[0] = '\0';
    s32 anim = (u8)((AnimWorldObject*)getWorldObject())->data->indexOf(OBB_AS_GETFOCUS);
    if (anim != 0xFF) {
        getWorldObject()->obj->animEntity->setAnim(anim);
    }
    anim = (u8)((AnimWorldObject*)getWorldObject())->data->indexOf(OBB_AS_INFOCUS);
    if (anim != 0xFF) {
        blendTo(getWorldObject()->obj->animEntity, anim);
    }
    playSound(0xEC);
    focused = 1;
    if (getLink(UI_LINK_CHILD) != NULL) {
        gUiManager->handleAction(7);
    }
}

// Draws the item, then a key's caption ("\xNN": the character of code NN) or the field's name.
s32 MenuNameEntry::render() {
    char buf[256];
    f32 y;

    UiElement::render();
    TextRenderer* text = gTextRenderer;
    if (getLink(UI_LINK_LIST) != NULL) {
        strcpy(buf, getCaption());
        if (buf[0] == '\\' && buf[1] == 'x') {
            char num[4] = "";
            s32 i;
            for (i = 0; i < 4; i++) {
                if (buf[i + 2] == '\0') {
                    break;
                }
                num[i] = buf[i + 2];
            }
            sprintf(buf, "%c", (u8)atoi(num));
        }
        y = 0.0f;
    } else {
        strcpy(buf, name);
        y = 6.0f;
    }
    if (focused) {
        text->color = 5;
    }
    text->color = 1;
    text->scale = 1.0f;
    text->drawShadowed(buf, this, 0.0f, y, 0.5f);
    return 0;
}

// Pressed: plays animations 0xB7 and 0x4D; a key edits its field (link 8) or ends the entry.
void MenuNameEntry::select() {
    s32 anim = (u8)((AnimWorldObject*)getWorldObject())->data->indexOf(OBB_AS_PRESS);
    if (anim != 0xFF) {
        getWorldObject()->obj->animEntity->setAnim(anim);
    }
    anim = (u8)((AnimWorldObject*)getWorldObject())->data->indexOf(OBB_AS_IDLE);
    if (anim != 0xFF) {
        blendTo(getWorldObject()->obj->animEntity, anim);
    }
    MenuNameEntry* field = (MenuNameEntry*)getLink(UI_LINK_LIST);
    if (field != NULL) {
        if (strcmp(getCaption(), " END") == 0) {
            unk19C = 0;
            finishEntry();
        } else if (strcmp(getCaption(), "\\x27") == 0) {
            field->deleteLetter();
        } else if (strcmp(getCaption(), "\\x26") == 0) {
            field->appendText(" ");
        } else {
            field->appendText(getCaption());
        }
    }
    playSound(0xED);
}

char* MenuNameEntry::getCaption() {
    return props->text;
}

void MenuNameEntry::appendText(const char* text) {
    if (strlen(name) < 10) {
        strcat(name, text);
        len++;
    }
}

void MenuNameEntry::deleteLetter() {
    if (len != 0) {
        name[len - 1] = '\0';
        decLength();
    }
}

void MenuNameEntry::setName(const char* text) {
    strcpy(name, text);
}

void MenuNameEntry::setName2(const char* text) {
    strcpy(name2, text);
}

void MenuNameEntry::decLength() {
    if (len != 0) {
        len--;
    }
}

// Ends the entry on the screen that opened it: "SCEC" checks a secret code (shows "SCOK" or
// "SCNO"), "NGN" takes the player's name and, for "PAPERBOY"/"PAPERGIRL", switches the
// character; other screens take the name as their caption.
void MenuNameEntry::finishEntry() {
    UiManager* hub = gUiManager;
    GameObject* e = hub->prevFocus;
    ObjectRecord_Props* props = e->getProps();
    MenuNameEntry* field = (MenuNameEntry*)hub->screen;
    if (strcmp(props->names[0], "SCEC") == 0) {
        CheatCodes* cheats = gCheatCodes;
        if (cheats->isCheatName(field->name)) {
            playSound(0x104);
            if (cheats->enterCheat(cheats->getCheatByName(field->name)->name, NULL) == 0) {
                return;
            }
            cheats->findCheatByName(field->name)->apply(1);
            cheats->showCodes();
            gObjectNameTable->find("SCOK")->props->setHidden(0);
            gObjectNameTable->find("SCNO")->props->setHidden(1);
        } else {
            playSound(0xFB);
            gObjectNameTable->find("SCNO")->props->setHidden(0);
            gObjectNameTable->find("SCOK")->props->setHidden(1);
        }
    } else if (strcmp(props->names[0], "NGN") == 0) {
        GameSettings* game = gGameSettings;
        game->setName(field->name);
        strcpy(props->text, field->name);
        if (strcmp(field->name, "PAPERBOY") == 0) {
            if (game->girl == 1) {
                s32 anim;
                e = gObjectNameTable->find("BY");
                e->obj->obj->animEntity->setAnim((u8)((AnimWorldObject*)e->obj)->data->indexOf(OBB_AS_TOBOY));
                anim = (u8)((AnimWorldObject*)e->obj)->data->indexOf(OBB_AS_BOYIDLE);
                blendTo(e->obj->obj->animEntity, anim);
                e = gObjectNameTable->find("BYWV");
                e->obj->obj->animEntity->setAnim((u8)((AnimWorldObject*)e->obj)->data->indexOf(OBB_AS_TOBOY));
                anim = (u8)((AnimWorldObject*)e->obj)->data->indexOf(OBB_AS_BOYIDLE);
                blendTo(e->obj->obj->animEntity, anim);
                playSound(0xEB);
                game->setGirl(0);
                props = gObjectNameTable->find("NGG")->props;
                ((ObjectRecord_Props2*)props)->nextOption();
            }
        } else if (strcmp(field->name, "PAPERGIRL") == 0) {
            if (game->girl == 0) {
                s32 anim;
                e = gObjectNameTable->find("BYWV");
                e->obj->obj->animEntity->setAnim((u8)((AnimWorldObject*)e->obj)->data->indexOf(OBB_AS_TOGIRL));
                anim = (u8)((AnimWorldObject*)e->obj)->data->indexOf(OBB_AS_GIRLIDLE);
                blendTo(e->obj->obj->animEntity, anim);
                e = gObjectNameTable->find("BY");
                e->obj->obj->animEntity->setAnim((u8)((AnimWorldObject*)e->obj)->data->indexOf(OBB_AS_TOGIRL));
                anim = (u8)((AnimWorldObject*)e->obj)->data->indexOf(OBB_AS_GIRLIDLE);
                blendTo(e->obj->obj->animEntity, anim);
                playSound(0xEB);
                game->setGirl(1);
                props = gObjectNameTable->find("NGG")->props;
                ((ObjectRecord_Props2*)props)->nextOption();
            }
        }
    } else {
        strcpy(props->text, field->name);
    }
}
