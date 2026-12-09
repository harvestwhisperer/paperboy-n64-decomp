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

INCLUDE_RODATA("src/seg3/menu_name_entry", D_8012A490);

// Blends the animated entity into animation `anim`.
static inline void blendTo(GolAnimatedEntity* e, u16 anim) {
    e->blendAnim = anim;
    e->flags &= ~0x4E0000;
    e->flags |= 0x100000;
    e->flags |= 0x400000;
}

// Gains the focus: clears the entry, plays animations 0xC2 and 0xC3 and sound 0xEC; a key tells
// the hub (action 7).
void MenuNameEntry::focusIn() {
    len = 0;
    name[0] = '\0';
    name2[0] = '\0';
    s32 anim = (u8)((AnimWorldObject*)obj)->data->indexOf(0xC2);
    if (anim != 0xFF) {
        obj->obj->animEntity->setAnim(anim);
    }
    anim = (u8)((AnimWorldObject*)obj)->data->indexOf(0xC3);
    if (anim != 0xFF) {
        blendTo(obj->obj->animEntity, anim);
    }
    playSound(0xEC);
    focused = 1;
    if (getLink(UI_LINK_CHILD) != NULL) {
        gUiManager->handleAction(7);
    }
}

// Draws the item, then a key's caption ("\xNN": the character of code NN) or the field's name.
s32 MenuNameEntry::render() {
    char buf[0x100];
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
        text->unk14 = 5;
    }
    text->unk14 = 1;
    text->scale = 1.0f;
    text->drawShadowed(buf, this, 0.0f, y, 0.5f);
    return 0;
}

// Pressed: plays animations 0xB7 and 0x4D; a key edits its field (link 8) or ends the entry.
void MenuNameEntry::select() {
    s32 anim = (u8)((AnimWorldObject*)obj)->data->indexOf(0xB7);
    if (anim != 0xFF) {
        obj->obj->animEntity->setAnim(anim);
    }
    anim = (u8)((AnimWorldObject*)obj)->data->indexOf(0x4D);
    if (anim != 0xFF) {
        blendTo(obj->obj->animEntity, anim);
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

// Ends the entry on the screen that opened it: "SCEC" checks a secret code (shows "SCOK" or
// "SCNO"), "NGN" takes the player's name and, for "PAPERBOY"/"PAPERGIRL", switches the
// character; other screens take the name as their caption.
#ifdef NON_MATCHING
// differs: registers: the properties pointer and the field swap s0/s2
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
            if (game->unk18 == 1) {
                s32 anim;
                e = gObjectNameTable->find("BY");
                e->obj->obj->animEntity->setAnim((u8)((AnimWorldObject*)e->obj)->data->indexOf(0xC0));
                anim = (u8)((AnimWorldObject*)e->obj)->data->indexOf(0xBD);
                blendTo(e->obj->obj->animEntity, anim);
                e = gObjectNameTable->find("BYWV");
                e->obj->obj->animEntity->setAnim((u8)((AnimWorldObject*)e->obj)->data->indexOf(0xC0));
                anim = (u8)((AnimWorldObject*)e->obj)->data->indexOf(0xBD);
                blendTo(e->obj->obj->animEntity, anim);
                playSound(0xEB);
                game->setGirl(0);
                ((ObjectRecord_Props2*)gObjectNameTable->find("NGG")->props)->nextOption();
            }
        } else if (strcmp(field->name, "PAPERGIRL") == 0) {
            if (game->unk18 == 0) {
                s32 anim;
                e = gObjectNameTable->find("BYWV");
                e->obj->obj->animEntity->setAnim((u8)((AnimWorldObject*)e->obj)->data->indexOf(0xBE));
                anim = (u8)((AnimWorldObject*)e->obj)->data->indexOf(0xBF);
                blendTo(e->obj->obj->animEntity, anim);
                e = gObjectNameTable->find("BY");
                e->obj->obj->animEntity->setAnim((u8)((AnimWorldObject*)e->obj)->data->indexOf(0xBE));
                anim = (u8)((AnimWorldObject*)e->obj)->data->indexOf(0xBF);
                blendTo(e->obj->obj->animEntity, anim);
                playSound(0xEB);
                game->setGirl(1);
                ((ObjectRecord_Props2*)gObjectNameTable->find("NGG")->props)->nextOption();
            }
        }
    } else {
        strcpy(props->text, field->name);
    }
}
#else
INCLUDE_ASM("src/seg3/menu_name_entry", finishEntry__13MenuNameEntry);
INCLUDE_RODATA("src/seg3/menu_name_entry", D_8012A4D0);
INCLUDE_RODATA("src/seg3/menu_name_entry", D_8012A4D8);
INCLUDE_RODATA("src/seg3/menu_name_entry", D_8012A4E0);
INCLUDE_RODATA("src/seg3/menu_name_entry", D_8012A4E4);
INCLUDE_RODATA("src/seg3/menu_name_entry", D_8012A4F0);
INCLUDE_RODATA("src/seg3/menu_name_entry", D_8012A4F4);
INCLUDE_RODATA("src/seg3/menu_name_entry", D_8012A4FC);
INCLUDE_RODATA("src/seg3/menu_name_entry", D_8012A500);
#endif

void MenuNameEntry::decLength() {
    if (len != 0) {
        len--;
    }
}

void MenuNameEntry::func_80136D84(const char* text) {
    strcpy(name2, text);
}

void MenuNameEntry::setName(const char* text) {
    strcpy(name, text);
}

void MenuNameEntry::deleteLetter() {
    if (len != 0) {
        name[len - 1] = '\0';
        decLength();
    }
}

void MenuNameEntry::appendText(const char* text) {
    if (strlen(name) < 10) {
        strcat(name, text);
        len++;
    }
}

char* MenuNameEntry::getCaption() {
    return props->text;
}

// Loses the focus: plays animations 0xC4 and 0x4D.
void MenuNameEntry::focusOut() {
    s32 anim = (u8)((AnimWorldObject*)obj)->data->indexOf(0xC4);
    if (anim != 0xFF) {
        obj->obj->animEntity->setAnim(anim);
    }
    anim = (u8)((AnimWorldObject*)obj)->data->indexOf(0x4D);
    if (anim != 0xFF) {
        blendTo(obj->obj->animEntity, anim);
    }
    focused = 0;
}

INCLUDE_RODATA("src/seg3/menu_name_entry", _vt.13MenuNameEntry);

MenuNameEntry::~MenuNameEntry() {
}

MenuNameEntry::MenuNameEntry() {
    unk19C = 0;
    len = 0;
    name[0] = '\0';
    name2[0] = '\0';
    focused = 0;
}

s32 MenuNameEntry::pressRight() {
    return 1;
}

s32 MenuNameEntry::pressLeft() {
    return 1;
}

s32 MenuNameEntry::pressUp() {
    return 1;
}

s32 MenuNameEntry::pressDown() {
    if (gUiManager->getChild(this) != NULL) {
        unk19C = 1;
    }
    return 1;
}

void MenuNameEntry::release() {
    UiElement::release();
}

void MenuNameEntry::advance(s32 dt) {
    obj->update(dt);
}

void MenuNameEntry::reset() {
    UiElement::reset();
    obj->obj->animEntity->flags |= 0x10000;
    s32 anim = (u8)((AnimWorldObject*)obj)->data->indexOf(0x4D);
    if (anim != 0xFF) {
        obj->obj->animEntity->setAnim(anim);
    }
}

void MenuNameEntry::func_80137080() {
    unk19C = 0;
}

void MenuNameEntry::func_80137088() {
    unk19C = 1;
}

u8 MenuNameEntry::getLength() {
    return len;
}

char* MenuNameEntry::getName() {
    return name;
}

void MenuNameEntry::incLength() {
    len++;
}

void MenuNameEntry::vfunc74() {
}

void MenuNameEntry::vfunc73() {
}

void MenuNameEntry::vfunc72() {
}

void MenuNameEntry::vfunc71() {
}

void MenuNameEntry::releaseUp() {
}

void MenuNameEntry::releaseDown() {
}

void MenuNameEntry::releaseLeft() {
}

void MenuNameEntry::releaseRight() {
}
