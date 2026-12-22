#include "common.h"
#include "types/text_renderer.h"
#include "types/world_object.h"
#include "types/world_object_factory.h"
#include "types/object_desc_db.h"
#include "types/track_obj.h"
#include "types/track_obj_manager.h"
#include "types/n64_material_set.h"
#include "types/gol_model_material_table.h"
#include "types/n64_model.h"
#include "types/gol_model_entity.h"
#include "types/gol_stream.h"
#include "types/game_object.h"
#include "types/game.h"
#include "types/app.h"
#include "types/player_input.h"
#include "types/input_router.h"
#include "types/render/gol_render_device.h"
#include "src/main/game_context.h"
#include "src/main/name_utils.h"
#include "src/seg2/text_renderer.h"
#include "src/seg2/world_object_factory.h"
#include "src/seg2/track_obj_manager.h"
#include "src/seg2/directory_stack.h"
#include "src/seg2/player.h"
#include "src/seg2/game_settings.h"
#include "src/seg2/input_router.h"

// An unused "NULL" of a header's inline function.
static inline const char* nullName() {
    return "NULL";
}

TextRenderer* gTextRenderer = NULL;

// The colour objects' descriptions, by colour.
const char* gTextColorNames[7] = {
    "F_BLACK", "F_WHITE", "F_BLUE", "F_GREEN", "F_RED", "F_YELLOW", "F_PURPLE"
};

// The fonts' glyphs, by character.
TextRenderer_Glyph gMainFontGlyphs[124] = {
    { -1, 0, 0 }, { 48, 12, 0 }, { 49, 12, 0 }, { 50, 12, 0 }, { 51, 12, 0 }, { 53, 12, 0 },
    { 52, 12, 0 }, { 55, 12, 0 }, { 26, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 },
    { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 },
    { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 },
    { -1, 0, 0 }, { -1, 0, 0 }, { 57, 0, 0 }, { 58, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 },
    { -1, 0, 0 }, { -1, 0, 0 }, { -1, 10, 0 }, { 42, 4, 0 }, { 63, 5, 0 }, { 62, 8, 0 },
    { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { 47, 4, 0 }, { 40, 4, 0 }, { 41, 4, 0 },
    { 61, 8, 0 }, { 56, 8, 0 }, { 45, 5, 0 }, { 44, 5, 0 }, { 39, 5, 0 }, { 54, 6, 0 },
    { 28, 8, 0 }, { 29, 6, 0 }, { 30, 8, 0 }, { 31, 8, 0 }, { 32, 9, 0 }, { 33, 8, 0 },
    { 34, 8, 0 }, { 35, 8, 0 }, { 36, 8, 0 }, { 37, 9, 0 }, { 46, 5, 0 }, { 43, 5, 0 },
    { -1, 0, 0 }, { 59, 8, 0 }, { -1, 0, 0 }, { 38, 8, 0 }, { 60, 10, 0 }, { 0, 10, 0 },
    { 1, 9, 0 }, { 2, 8, 0 }, { 3, 10, 0 }, { 4, 7, 0 }, { 5, 7, 0 }, { 6, 9, 0 },
    { 7, 9, 0 }, { 8, 5, 0 }, { 9, 6, 0 }, { 10, 9, 0 }, { 11, 7, 0 }, { 12, 10, 0 },
    { 13, 9, 0 }, { 14, 9, 0 }, { 15, 9, 0 }, { 16, 10, 0 }, { 17, 9, 0 }, { 18, 8, 0 },
    { 19, 9, 0 }, { 20, 9, 0 }, { 21, 9, 0 }, { 22, 10, 0 }, { 23, 10, 0 }, { 24, 9, 0 },
    { 25, 8, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 10, 0 },
    { 47, 5, 0 }, { 0, 9, 0 }, { 1, 9, 0 }, { 2, 8, 0 }, { 3, 10, 0 }, { 4, 7, 0 },
    { 5, 7, 0 }, { 6, 9, 0 }, { 7, 9, 0 }, { 8, 5, 0 }, { 9, 6, 0 }, { 10, 9, 0 },
    { 11, 7, 0 }, { 12, 10, 0 }, { 13, 9, 0 }, { 14, 10, 0 }, { 15, 9, 0 }, { 16, 10, 0 },
    { 17, 9, 0 }, { 18, 8, 0 }, { 19, 9, 0 }, { 20, 9, 0 }, { 21, 9, 0 }, { 22, 10, 0 },
    { 23, 10, 0 }, { 24, 9, 0 }, { 25, 8, 0 }, { 0, 0, 0 },
};

TextRenderer_Glyph gTitleFontGlyphs[124] = {
    { -1, 0, 0 }, { -1, 10, 0 }, { -1, 10, 0 }, { -1, 10, 0 }, { -1, 10, 0 }, { -1, 10, 0 },
    { -1, 10, 0 }, { -1, 5, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 },
    { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 },
    { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 },
    { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 },
    { -1, 0, 0 }, { -1, 0, 0 }, { -1, 10, 0 }, { 40, 8, 0 }, { -1, 0, 0 }, { -1, 0, 0 },
    { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { 45, 5, 0 }, { 38, 4, 0 }, { 39, 4, 0 },
    { -1, 10, 0 }, { -1, 5, 0 }, { 43, 5, 0 }, { 42, 5, 0 }, { 37, 5, 0 }, { 45, 9, 0 },
    { 26, 7, 0 }, { 27, 5, 0 }, { 28, 7, 0 }, { 29, 7, 0 }, { 30, 8, 0 }, { 31, 7, 0 },
    { 32, 7, 0 }, { 33, 6, 0 }, { 34, 8, 0 }, { 35, 8, 0 }, { 44, 5, 0 }, { 41, 5, 0 },
    { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { 36, 5, 0 }, { -1, 0, 0 }, { 0, 10, 0 },
    { 1, 9, 0 }, { 2, 10, 0 }, { 3, 10, 0 }, { 4, 9, 0 }, { 5, 9, 0 }, { 6, 10, 0 },
    { 7, 10, 0 }, { 8, 5, 0 }, { 9, 8, 0 }, { 10, 10, 0 }, { 11, 8, 0 }, { 12, 10, 0 },
    { 13, 10, 0 }, { 14, 10, 0 }, { 15, 9, 0 }, { 16, 10, 0 }, { 17, 10, 0 }, { 18, 9, 0 },
    { 19, 9, 0 }, { 20, 9, 0 }, { 21, 9, 0 }, { 22, 10, 0 }, { 23, 10, 0 }, { 24, 8, 0 },
    { 25, 9, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 },
    { 45, 5, 0 }, { 0, 10, 0 }, { 1, 9, 0 }, { 2, 10, 0 }, { 3, 10, 0 }, { 4, 9, 0 },
    { 5, 9, 0 }, { 6, 10, 0 }, { 7, 10, 0 }, { 8, 5, 0 }, { 9, 8, 0 }, { 10, 10, 0 },
    { 11, 8, 0 }, { 12, 10, 0 }, { 13, 10, 0 }, { 14, 10, 0 }, { 15, 9, 0 }, { 16, 10, 0 },
    { 17, 10, 0 }, { 18, 9, 0 }, { 19, 9, 0 }, { 20, 9, 0 }, { 21, 9, 0 }, { 22, 10, 0 },
    { 23, 10, 0 }, { 24, 8, 0 }, { 25, 9, 0 }, { 0, 0, 0 },
};

TextRenderer_Glyph gPaperFontGlyphs[124] = {
    { -1, 0, 0 }, { -1, 10, 0 }, { -1, 10, 0 }, { -1, 10, 0 }, { -1, 10, 0 }, { -1, 10, 0 },
    { -1, 10, 0 }, { -1, 5, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 },
    { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 },
    { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 },
    { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 },
    { -1, 0, 0 }, { -1, 0, 0 }, { -1, 5, 0 }, { 40, 8, 0 }, { -1, 0, 0 }, { -1, 0, 0 },
    { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { 45, 5, 0 }, { 38, 4, 0 }, { 39, 4, 0 },
    { -1, 10, 0 }, { -1, 5, 0 }, { 43, 5, 0 }, { 42, 5, 0 }, { 37, 5, 0 }, { 45, 9, 0 },
    { 26, 7, 0 }, { 27, 5, 0 }, { 28, 7, 0 }, { 29, 7, 0 }, { 30, 8, 0 }, { 31, 7, 0 },
    { 32, 7, 0 }, { 33, 6, 0 }, { 34, 8, 0 }, { 35, 8, 0 }, { 44, 5, 0 }, { 41, 5, 0 },
    { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { 36, 5, 0 }, { -1, 0, 0 }, { 0, 7, 0 },
    { 1, 7, 0 }, { 2, 7, 0 }, { 3, 7, 0 }, { 4, 7, 0 }, { 5, 7, 0 }, { 6, 8, 0 },
    { 7, 7, 0 }, { 8, 4, 0 }, { 9, 7, 0 }, { 10, 6, 0 }, { 11, 7, 0 }, { 12, 10, 0 },
    { 13, 7, 0 }, { 14, 7, 0 }, { 15, 7, 0 }, { 16, 7, 0 }, { 17, 7, 0 }, { 18, 7, 0 },
    { 19, 7, 0 }, { 20, 7, 0 }, { 21, 7, 0 }, { 22, 10, 0 }, { 23, 7, 0 }, { 24, 7, 0 },
    { 25, 6, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 }, { -1, 0, 0 },
    { 45, 5, 0 }, { 0, 7, 0 }, { 1, 7, 0 }, { 2, 7, 0 }, { 3, 7, 0 }, { 4, 7, 0 },
    { 5, 7, 0 }, { 6, 8, 0 }, { 7, 7, 0 }, { 8, 4, 0 }, { 9, 7, 0 }, { 10, 6, 0 },
    { 11, 7, 0 }, { 12, 10, 0 }, { 13, 7, 0 }, { 14, 7, 0 }, { 15, 7, 0 }, { 16, 7, 0 },
    { 17, 7, 0 }, { 18, 7, 0 }, { 19, 7, 0 }, { 20, 7, 0 }, { 21, 7, 0 }, { 22, 10, 0 },
    { 23, 7, 0 }, { 24, 7, 0 }, { 25, 6, 0 }, { 0, 0, 0 },
};

// The render device of the game's app.
static inline GolRenderDevice* renderDevice() {
    return gGameContextPtr->app->renderDevice;
}

// The material `name` of a material set, if it has any.
static inline GolMaterial* findFontMaterial(N64MaterialSet* set, const char* name) {
    if (set->entries != NULL) {
        return (GolMaterial*)set->findByName(name);
    }
    return NULL;
}

// Sets the text drawer up: the fonts of `fonts` (1 main "MAINFONT", 4 paper "PAPER", 2 title
// "TITLE", each a material set and a texture set from FONTS\, one material table per glyph image)
// and the seven colour objects (gTextColorNames).
void TextRenderer::init(s32 unused, s32 fonts) {
    char suffix[1] = { 'A' };
    char tag[16];
    char name[8];

    this->factory = gWorldObjectFactory;
    const char* mainNames[64] = {
        "FUA", "FUB", "FUC", "FUD", "FUE", "FUF", "FUG", "FUH", "FUI", "FUJ", "FUK", "FUL", "FUM",
        "FUN", "FUO", "FUP", "FUQ", "FUR", "FUS", "FUT", "FUU", "FUV", "FUW", "FUX", "FUY", "FUZ",
        "IPAPER", "IPAPER10", "FSY0", "FSY1", "FSY2", "FSY3", "FSY4", "FSY5", "FSY6", "FSY7",
        "FSY8", "FSY9", "FSYQUES", "FSYPERD", "FSYPARL", "FSYPARR", "FSYEXCL", "FSYSEMI",
        "FSYDASH", "FSYCOMA", "FSYCOLN", "FSYAPOS", "FSYBUTA", "FSYBUTB", "FSYBUTCU", "FSYBUTCD",
        "FSYBUTCR", "FSYBUTCL", "FSYSLASH", "GICOIN", "FSYPLUS", "FSYRAROW", "FSYLAROW",
        "FSYEQUAL", "FSYAT", "FSYSTAR", "FSYHASH", "FSYQUOT"
    };
    const char* paperNames[47] = {
        "FNUA", "FNUB", "FNUC", "FNUD", "FNUE", "FNUF", "FNUG", "FNUH", "FNUI", "FNUJ", "FNUK",
        "FNUL", "FNUM", "FNUN", "FNUO", "FNUP", "FNUQ", "FNUR", "FNUS", "FNUT", "FNUU", "FNUV",
        "FNUW", "FNUX", "FNUY", "FNUZ", "FN0", "FN1", "FN2", "FN3", "FN4", "FN5", "FN6", "FN7",
        "FN8", "FN9", "FNQUES", "FNPERD", "FNPARL", "FNPARR", "FNEXCL", "FNSEMI", "FNDASH",
        "FNCOMA", "FNCOLN", "FNAPOS", "FNSLASH"
    };
    const char* titleNames[47] = {
        "FTUA", "FTUB", "FTUC", "FTUD", "FTUE", "FTUF", "FTUG", "FTUH", "FTUI", "FTUJ", "FTUK",
        "FTUL", "FTUM", "FTUN", "FTUO", "FTUP", "FTUQ", "FTUR", "FTUS", "FTUT", "FTUU", "FTUV",
        "FTUW", "FTUX", "FTUY", "FTUZ", "FT0", "FT1", "FT2", "FT3", "FT4", "FT5", "FT6", "FT7",
        "FT8", "FT9", "FTQUES", "FTPERD", "FTPARL", "FTPARR", "FTEXCL", "FTSEMI", "FTDASH",
        "FTCOMA", "FTCOLN", "FTAPOS", "FTSLASH"
    };
    u8 i;

    ObjectDescDb* descs = gObjectDescDb;
    GolStream::setCurrentDir("GameData");
    DirectoryStack* dirs = gDirectoryStack;
    dirs->push("FONTS");
    this->fonts = fonts;
    if (fonts & TEXTFONT_MAIN) {
        dirs->push("MAINFONT");
        Name8_Copy(name, "mfonts.mdf");
        this->mainTextures = gTrackObjManager->acquireTextures(name);
        this->mainMaterials = gTrackObjManager->acquireMaterials(name);
        for (i = 0; i < 64; i++) {
            this->images0[i] = new GolModelMaterialTable;
            this->images0[i]->alloc(renderDevice(), 1);
            Name8_Copy(name, mainNames[i]);
            GolMaterial* material = findFontMaterial(this->mainMaterials, name);
            this->images0[i]->setMaterial(0, material);
        }
        dirs->pop();
    }
    if (fonts & TEXTFONT_PAPER) {
        dirs->push("PAPER");
        Name8_Copy(name, "nfonts.mdf");
        this->paperTextures = gTrackObjManager->acquireTextures(name);
        this->paperMaterials = gTrackObjManager->acquireMaterials(name);
        for (i = 0; i < 47; i++) {
            this->images2[i] = new GolModelMaterialTable;
            this->images2[i]->alloc(renderDevice(), 1);
            Name8_Copy(name, paperNames[i]);
            GolMaterial* material = findFontMaterial(this->paperMaterials, name);
            this->images2[i]->setMaterial(0, material);
        }
        dirs->pop();
    }
    if (fonts & TEXTFONT_TITLE) {
        dirs->push("TITLE");
        Name8_Copy(name, "tfonts.mdf");
        this->titleTextures = gTrackObjManager->acquireTextures(name);
        this->titleMaterials = gTrackObjManager->acquireMaterials(name);
        for (i = 0; i < 47; i++) {
            this->images1[i] = new GolModelMaterialTable;
            this->images1[i]->alloc(renderDevice(), 1);
            Name8_Copy(name, titleNames[i]);
            GolMaterial* material = findFontMaterial(this->titleMaterials, name);
            this->images1[i]->setMaterial(0, material);
        }
        dirs->pop();
    }
    this->objs = new WorldObject*[7];
    i = 0;
    do {
        this->objs[i] = NULL;
        i++;
    } while (i < 7);
    this->scale = 1.0f;
    i = 0;
    do {
        ObjectDesc* desc = descs->add();
        sprintf(tag, gTextColorNames[i], suffix[0]);
        Name8_Copy(desc->name, tag);
        Name8_ToBaseName(desc->names[0].name[0], desc);
        desc->unk60 = 8;
        desc->flags = OBJDESC_NO_TEXTURES;
        this->objs[i] = this->factory->createStatic(desc, 0);
        this->objs[i]->init();
        i++;
    } while (i < 7);
    dirs->pop();
    this->font = 0;
}

// Releases the colour objects and the loaded fonts.
void TextRenderer::release() {
    WorldObjectFactory* factory = gWorldObjectFactory;
    char name[8];
    u32 i = 0;

    do {
        WorldObject* obj = this->objs[i];
        if (obj != NULL) {
            obj->release();
            factory->destroy(obj);
        }
        i++;
    } while (i < 7);
    if (this->objs != NULL) {
        delete[] this->objs;
    }
    if (this->fonts & TEXTFONT_MAIN) {
        Name8_Copy(name, "mfonts.mdf");
        i = 0;
        do {
            this->images0[i]->free();
            delete this->images0[i];
            i++;
        } while (i < 64);
        gTrackObjManager->releaseMaterials(name, this->mainMaterials);
        gTrackObjManager->releaseTextures(name, this->mainTextures);
    }
    if (this->fonts & TEXTFONT_PAPER) {
        Name8_Copy(name, "nfonts.mdf");
        i = 0;
        do {
            this->images2[i]->free();
            delete this->images2[i];
            i++;
        } while (i < 47);
        gTrackObjManager->releaseMaterials(name, this->paperMaterials);
        gTrackObjManager->releaseTextures(name, this->paperTextures);
    }
    if (this->fonts & TEXTFONT_TITLE) {
        Name8_Copy(name, "tfonts.mdf");
        i = 0;
        do {
            this->images1[i]->free();
            delete this->images1[i];
            i++;
        } while (i < 47);
        gTrackObjManager->releaseMaterials(name, this->titleMaterials);
        gTrackObjManager->releaseTextures(name, this->titleTextures);
    }
}

// The index of character `ch` in the current font's images; -1 if it has none.
s8 TextRenderer::getGlyphIndex(s8 ch) {
    s8 i;
    if (font == 0) {
        i = gMainFontGlyphs[ch].index;
        if (i >= 64 || i == -1) {
            return -1;
        }
        return i;
    }
    if (font == 1) {
        i = gTitleFontGlyphs[ch].index;
        if (i >= 47 || i == -1) {
            return -1;
        }
        return i;
    }
    if (font == 2) {
        i = gPaperFontGlyphs[ch].index;
        if (i >= 47 || i == -1) {
            return -1;
        }
        return i;
    }
    return 0;
}

TextRenderer::TextRenderer() {
    gTextRenderer = this;
    objs = NULL;
    mainTextures = NULL;
    mainMaterials = NULL;
    paperTextures = NULL;
    paperMaterials = NULL;
    titleTextures = NULL;
    titleMaterials = NULL;
    color = 1;
    fonts = 0;
}

TextRenderer::~TextRenderer() {
    gTextRenderer = NULL;
}

void TextRenderer::drawAtObject(const char* str, GameObject* owner, Mat3f* rot) {
    const char* s = str;
    s16 i;
    s16 len = strlen(s);

    for (i = 0; i < len; i++) {
        drawCharAtObject(*s++, owner, i, len, rot);
    }
}

// Draws `str` at (x, y), each character after the advance of those before it.
void TextRenderer::draw(const char* str, void* dev, f32 x, f32 y, f32 extra) {
    if (str != NULL) {
        const char* s = str;
        f32 offset = 0.0f;
        s16 len = strlen(s);
        f32 width = getWidth(s);
        s16 i;

        for (i = 0; i < len; i++) {
            drawChar(*s, dev, i, width, x, y, offset, extra);
            offset += getAdvance(*s); s++;
        }
    }
}

// Draws `str` with a black shadow: first in colour 0, slightly larger, 0.1 right and down
// and with the device's alpha override (0x80), then in the current colour 0.2 nearer.
void TextRenderer::drawShadowed(const char* str, void* dev, f32 x, f32 y, f32 size) {
    const char* s = str;
    s16 len = strlen(s);
    f32 width = getWidth(s);
    GameContext* ctx = gGameContextPtr;
    s32 colour = color;
    s16 i;
    f32 offset;

    ctx->app->renderDevice->setAlphaOverride(128, 1);
    color = 0;
    scale += 0.1f;
    offset = 0.0f;
    for (i = 0; i < len; i++, s++) {
        drawChar(*s, dev, i, width, x + 0.1f, y - 0.1f, offset, size);
        scale -= 0.1f;
        offset += getAdvance(*s);
        scale += 0.1f;
    }
    scale -= 0.1f;
    ctx->app->renderDevice->clearAlphaOverride();
    s = str;
    len = strlen(s);
    width = getWidth(s);
    color = colour;
    offset = 0.0f;
    for (i = 0; i < len; i++) {
        drawChar(*s, dev, i, width, x, y, offset, size + 0.2f);
        offset += getAdvance(*s);
        s++;
    }
}

// Draws character `ch`, the `i`th of a string `width` wide, `offset` along it, in the frame of
// the game object `dev` (its skeleton root, rotation and position; `extra` nearer): the colour
// object takes the glyph's material table and is drawn at the glyph's scale, mirrored back
// when the object is upside down.
void TextRenderer::drawChar(u8 ch, void* dev, s16 i, f32 width, f32 x, f32 y, f32 offset, f32 extra) {
    GameObject* owner = (GameObject*)dev;
    Vec3f local;
    Vec3f origin;
    Vec3f root;
    Mat3f rot;
    Vec3f pos;
    f32 left;

    switch (align) {
    case 1:
        if (!(width <= 1.0f)) {
            goto centred;
        }
    case 0:
        left = 0.0f;
        break;
    case 2:
        left = 0.0f - width;
        break;
    default:
    centred:
        left = 0.0f - width * 0.5f;
        break;
    }
    local.x = left + offset + x;
    local.y = y + 0.0f;
    local.z = 0.0f;
    if (getGlyphIndex(ch) == -1) {
        return;
    }
    WorldObject* glyph = objs[color];
    if (glyph == NULL) {
        return;
    }
    TrackObj* shown = glyph->obj;
    f32 glyphScale = shown->model->scale;
    shown->model->scale = glyphScale * scale;
    TrackObj* frame = owner->obj->obj;
    f32 rootScale = frame->model->scale;
    frame->getSkeletonPos(&root);
    frame->getRotation(&rot);
    pos.x = local.x * rot.m[0][0];
    pos.y = local.x * rot.m[0][1];
    pos.z = local.x * rot.m[0][2];
    pos.x += local.y * rot.m[1][0];
    pos.y += local.y * rot.m[1][1];
    pos.z += local.y * rot.m[1][2];
    pos.x += local.z * rot.m[2][0];
    pos.y += local.z * rot.m[2][1];
    pos.z += local.z * rot.m[2][2];
    pos.x += root.x * rootScale;
    pos.y += root.y * rootScale;
    pos.z += root.z * rootScale;
    origin = owner->pos;
    pos.x += origin.x;
    pos.y += origin.y;
    pos.z += origin.z + extra;
    glyph->obj->entity->setRotation(&rot);
    glyph->obj->entity->setPosition(&pos);
    shown = glyph->obj;
    GolModelEntity* entity = shown->entity;
    GolModelMaterialTable* image = NULL;
    if (font == 0) {
        image = images0[getGlyphIndex(ch)];
    } else if (font == 1) {
        image = images1[getGlyphIndex(ch)];
    } else if (font == 2) {
        image = images2[getGlyphIndex(ch)];
    }
    entity->overrideModels[0] = (GolModelBase*)image;
    if (!(rot.m[1][1] >= 0.0f)) {
        rot.m[1][1] = -rot.m[1][1];
        glyph->obj->entity->setRotation(&rot);
        glyph->obj->entity->setPosition(&pos);
    }
    glyph->draw();
    shown->model->scale = glyphScale;
}

// Draws character `ch`, the `i`th of `len`, on the object `owner`: on its bounding sphere's
// surface (the radius out, 0.1 up), turned by `rot`, from its skeleton root and position.
void TextRenderer::drawCharAtObject(u8 ch, GameObject* owner, s16 i, f32 len, Mat3f* rot) {
    Vec3f local;
    Vec3f pos2;
    Vec3f root;
    Vec3f pos;
    Vec3f center;
    f32 left;

    switch (align) {
    case 0:
        left = 0.0f;
        break;
    case 2:
        left = 0.0f - (len - 1.0f);
        break;
    default:
    case 1:
        left = 0.0f - (len - 1.0f) * 0.5f;
        break;
    }
    owner->getCenter(&center);
    local.x = left + i * scale;
    local.y = owner->getRadius();
    local.z = 0.1f;
    if (getGlyphIndex(ch) == -1) {
        return;
    }
    WorldObject* glyph = objs[getFont()];
    TrackObj* frame = owner->obj->obj;
    f32 rootScale = frame->model->scale;
    frame->getSkeletonPos(&root);
    pos.x = local.x * rot->m[0][0];
    pos.y = local.x * rot->m[0][1];
    pos.z = local.x * rot->m[0][2];
    pos.x += local.y * rot->m[1][0];
    pos.y += local.y * rot->m[1][1];
    pos.z += local.y * rot->m[1][2];
    pos.x += local.z * rot->m[2][0];
    pos.y += local.z * rot->m[2][1];
    pos.z += local.z * rot->m[2][2];
    pos.x += root.x * rootScale;
    pos.y += root.y * rootScale;
    pos.z += root.z * rootScale;
    frame->getPos(&pos2);
    pos.x += pos2.x;
    pos.y += pos2.y;
    pos.z += pos2.z;
    glyph->obj->entity->setRotation(rot);
    glyph->obj->entity->setPosition(&pos);
    glyph->draw();
}

// Draws `str` with its tags: "%C" ends a line (`size` lower), "%N" the player's name, "%L" the
// level's, "%P" "Paperboy" or "Papergirl", "%S<col>" a colour (BLK WHT BLU GRN RED YEL PRP),
// "%V<act>" the glyph of the pad button bound to an action (ACC BRA HOP MAP PWR CAM TRL TRR
// SWI) or of A/B (ABT, BBT); with `shadowed` each line is drawn with drawShadowed.
void TextRenderer::drawFormatted(const char* str, void* dev, f32 x, f32 y, f32 size, s32 shadowed) {
    char text[1024];
    char line[64];
    char tag[8];
    u32 len;
    TextRenderer* drawer = gTextRenderer;
    GameSettings* settings = gGameSettings;
    len = strlen(str);
    strcpy(text, str);
    s32 n = 0;
    u32 i = 0;
    f32 dy = 0.0f;
    char* playerName = settings->name;

    for (; i < len; i++) {
        if (text[i] == '%') {
            char c = text[i + 1];
            if (c == 'C') {
                line[n] = '\0';
                s32 colour = drawer->color;
                drawer->color = colour;
                if (shadowed) {
                    drawer->drawShadowed(line, dev, x, y + dy, 0.3f);
                } else {
                    drawer->draw(line, dev, x, y + dy, 0.3f);
                }
                n = 0;
                i++;
                line[0] = '\0';
                dy -= size;
            } else if (c == 'N') {
                line[n] = ' ';
                line[n + 1] = '\0';
                n++;
                strcat(line, playerName);
                n += strlen(playerName);
                i++;
            } else if (c == 'L') {
                line[n] = ' ';
                line[n + 1] = '\0';
                n++;
                strcat(line, gGameSubContext->levelName);
                i++;
                n += strlen(gGameSubContext->levelName);
            } else if (c == 'P') {
                line[n] = '\0';
                if (settings->girl == 0) {
                    strcat(line, "Paperboy");
                    n += 8;
                } else {
                    strcat(line, "Papergirl");
                    n += 9;
                }
                i++;
            } else if (c == 'S') {
                strncpy(tag, &text[i], 5);
                tag[5] = '\0';
                if (strcmp(tag, "%SBLK") == 0) {
                    color = 0;
                } else if (strcmp(tag, "%SWHT") == 0) {
                    color = 1;
                } else if (strcmp(tag, "%SBLU") == 0) {
                    color = 2;
                } else if (strcmp(tag, "%SGRN") == 0) {
                    color = 3;
                } else if (strcmp(tag, "%SRED") == 0) {
                    color = 4;
                } else if (strcmp(tag, "%SYEL") == 0) {
                    color = 5;
                } else if (strcmp(tag, "%SPRP") == 0) {
                    color = 6;
                }
                i += 4;
            } else if (c == 'V') {
                u8 glyph = 1;
                PlayerInput* input = (PlayerInput*)gInputRouter->handlers[1];
                strncpy(tag, &text[i], 5);
                tag[5] = '\0';
                if (strcmp(tag, "%VACC") == 0) {
                    glyph = input->getSlotGlyph(input->findLayoutSlot(CONTROL_ACCELERATE));
                } else if (strcmp(tag, "%VBRA") == 0) {
                    glyph = input->getSlotGlyph(input->findLayoutSlot(CONTROL_BRAKE));
                } else if (strcmp(tag, "%VHOP") == 0) {
                    glyph = input->getSlotGlyph(input->findLayoutSlot(CONTROL_HOP));
                } else if (strcmp(tag, "%VMAP") == 0) {
                    glyph = input->getSlotGlyph(input->findLayoutSlot(CONTROL_LOOK));
                } else if (strcmp(tag, "%VPWR") == 0) {
                    glyph = input->getSlotGlyph(input->findLayoutSlot(CONTROL_POWERUP));
                } else if (strcmp(tag, "%VCAM") == 0) {
                    glyph = input->getSlotGlyph(input->findLayoutSlot(CONTROL_ZOOM));
                } else if (strcmp(tag, "%VTRL") == 0) {
                    glyph = input->getSlotGlyph(input->findLayoutSlot(CONTROL_THROW_LEFT));
                } else if (strcmp(tag, "%VTRR") == 0) {
                    glyph = input->getSlotGlyph(input->findLayoutSlot(CONTROL_THROW_RIGHT));
                } else if (strcmp(tag, "%VSWI") == 0) {
                    glyph = input->getSlotGlyph(input->findLayoutSlot(CONTROL_PAUSE));
                } else if (strcmp(tag, "%VABT") == 0) {
                    glyph = 1;
                } else if (strcmp(tag, "%VBBT") == 0) {
                    glyph = 2;
                }
                line[n++] = glyph;
                i += 4;
            } else {
                line[n++] = text[i];
            }
        } else {
            line[n++] = text[i];
        }
    }
    line[n] = '\0';
    if (shadowed) {
        drawer->drawShadowed(line, dev, x, y + dy, 0.5f);
        return;
    }
    drawer->draw(line, dev, x, y + dy, 0.5f);
}

// The advance of character `ch`: its width in tenths of the scale.
f32 TextRenderer::getAdvance(char ch) {
    f32 w = 0.0f;

    if (font == 0) {
        w = gMainFontGlyphs[(s8)ch].width;
    } else if (font == 1) {
        w = gTitleFontGlyphs[(s8)ch].width;
    } else if (font == 2) {
        w = gPaperFontGlyphs[(s8)ch].width;
    }
    w /= 10.0f;
    return w * scale;
}

// The x of the bounding sphere's centre of colour object `ch`'s model, negated.
f32 TextRenderer::getGlyphBearing(s8 ch) {
    s8 index = getGlyphIndex(ch);
    if (index >= 0) {
        WorldObject* glyph = objs[index];
        if (glyph != NULL) {
            N64Model* model = glyph->obj->model;
            Vec3f center;
            f32 radius;
            model->computeBounds(&center, &radius, model->scale);
            return -center.x;
        }
    }
    return 0.0f;
}

// Draws the characters of `str` whose place (x + index) lies in [lo, hi].
void TextRenderer::drawClipped(const char* str, void* dev, f32 x, f32 y, f32 lo, f32 hi) {
    const char* s = str;
    s16 len = strlen(s);
    s16 i;
    f32 at;

    for (i = 0; i < len; i++, s++) {
        at = i + x;
        if (lo <= at && at <= hi) {
            drawChar(*s, dev, i, len, x, y, 0.0f, 0.0f);
        }
    }
}

// The image of character `ch` in the current font.
GolModelMaterialTable* TextRenderer::getGlyphImage(char ch) {
    if (font == 0) {
        return images0[getGlyphIndex(ch)];
    }
    if (font == 1) {
        return images1[getGlyphIndex(ch)];
    }
    if (font == 2) {
        return images2[getGlyphIndex(ch)];
    }
    return NULL;
}

// The width of `str`: its glyphs' widths, in tenths of the scale.
f32 TextRenderer::getWidth(const char* str) {
    f32 width = 0.0f;
    const char* p = str;

    for (s32 i = 0; i < (s32)strlen(str); i++) {
        width += getAdvance(*p++);
    }
    return width;
}

s32 TextRenderer::getFont() {
    return font;
}

// The number of lines of `str` ("%C" starts one).
s32 TextRenderer::countLines(const char* str) {
    u32 len = strlen(str);
    s32 lines = 1;
    u32 i;

    for (i = 0; i < len; i++) {
        if (str[i] == '%' && str[i + 1] == 'C') {
            lines++;
        }
    }
    return lines;
}
