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

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBAD0);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBB18);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBB1C);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBB20);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBB24);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBB28);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBB2C);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBB30);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBB34);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBB38);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBB3C);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBB40);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBB44);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBB48);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBB4C);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBB50);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBB54);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBB58);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBB5C);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBB60);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBB64);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBB68);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBB6C);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBB70);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBB74);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBB78);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBB7C);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBB80);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBB88);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBB94);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBB9C);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBBA4);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBBAC);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBBB4);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBBBC);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBBC4);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBBCC);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBBD4);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBBDC);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBBE4);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBBEC);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBBF4);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBBFC);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBC04);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBC0C);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBC14);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBC1C);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBC24);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBC2C);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBC34);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBC3C);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBC44);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBC50);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBC5C);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBC68);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBC74);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBC80);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBC88);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBC90);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBC9C);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBCA8);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBCB4);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBCBC);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBCC4);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBCCC);

INCLUDE_RODATA("src/seg2/text_renderer", sMainFontImageNames);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBDD4);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBDDC);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBDE4);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBDEC);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBDF4);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBDFC);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBE04);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBE0C);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBE14);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBE1C);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBE24);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBE2C);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBE34);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBE3C);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBE44);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBE4C);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBE54);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBE5C);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBE64);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBE6C);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBE74);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBE7C);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBE84);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBE8C);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBE94);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBE9C);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBEA4);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBEA8);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBEAC);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBEB0);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBEB4);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBEB8);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBEBC);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBEC0);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBEC4);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBEC8);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBECC);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBED4);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBEDC);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBEE4);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBEEC);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBEF4);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBEFC);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBF04);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBF0C);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBF14);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBF1C);

INCLUDE_RODATA("src/seg2/text_renderer", sPaperFontImageNames);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBFE0);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBFE8);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBFF0);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BBFF8);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC000);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC008);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC010);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC018);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC020);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC028);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC030);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC038);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC040);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC048);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC050);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC058);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC060);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC068);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC070);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC078);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC080);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC088);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC090);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC098);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC0A0);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC0A8);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC0B0);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC0B4);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC0B8);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC0BC);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC0C0);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC0C4);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC0C8);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC0CC);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC0D0);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC0D4);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC0D8);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC0E0);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC0E8);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC0F0);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC0F8);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC100);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC108);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC110);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC118);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC120);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC128);

INCLUDE_RODATA("src/seg2/text_renderer", sTitleFontImageNames);

#ifdef NON_MATCHING
// differs: draft; the three name tables (local initialisers the compiler copies from .rodata,
// sMainFontImageNames..) and the loops are unverified
// The render device of the game's app.
static inline GolRenderDevice* renderDevice() {
    return (GolRenderDevice*)gGameContextPtr->unk48->unk78;
}

// The material `name` of a material set, if it has any.
static inline GolMaterial* findFontMaterial(N64MaterialSet* set, const char* name) {
    GolMaterial* m = NULL;
    if (set->entries != NULL) {
        m = (GolMaterial*)set->findByName(name);
    }
    return m;
}

// Sets the text drawer up: the fonts of `fonts` (1 main "MAINFONT", 4 paper "PAPER", 2 title
// "TITLE", each a material set and a texture set from FONTS\, one material table per glyph image)
// and the seven colour objects (gTextColorNames).
void TextRenderer_Init(TextRenderer* text, s32 unused, s32 fonts) {
    char tag[16];
    char name[8];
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
    static const char suffix = 'A';
    u8 i;

    text->factory = gWorldObjectFactory;
    ObjectDescDb* descs = gObjectDescDb;
    GolStream::setCurrentDir("GameData");
    DirectoryStack* dirs = gDirectoryStack;
    dirs->push("FONTS");
    text->fonts = fonts;
    if (fonts & 1) {
        dirs->push("MAINFONT");
        Name8_Copy(name, "mfonts.mdf");
        text->mainTextures = gTrackObjManager->acquireTextures(name);
        text->mainMaterials = gTrackObjManager->acquireMaterials(name);
        for (i = 0; i < 64; i++) {
            text->images0[i] = new GolModelMaterialTable;
            text->images0[i]->alloc(renderDevice(), 1);
            Name8_Copy(name, mainNames[i]);
            text->images0[i]->setMaterial(0, findFontMaterial(text->mainMaterials, name));
        }
        dirs->pop();
    }
    if (fonts & 4) {
        dirs->push("PAPER");
        Name8_Copy(name, "nfonts.mdf");
        text->paperTextures = gTrackObjManager->acquireTextures(name);
        text->paperMaterials = gTrackObjManager->acquireMaterials(name);
        for (i = 0; i < 47; i++) {
            text->images2[i] = new GolModelMaterialTable;
            text->images2[i]->alloc(renderDevice(), 1);
            Name8_Copy(name, paperNames[i]);
            text->images2[i]->setMaterial(0, findFontMaterial(text->paperMaterials, name));
        }
        dirs->pop();
    }
    if (fonts & 2) {
        dirs->push("TITLE");
        Name8_Copy(name, "tfonts.mdf");
        text->titleTextures = gTrackObjManager->acquireTextures(name);
        text->titleMaterials = gTrackObjManager->acquireMaterials(name);
        for (i = 0; i < 47; i++) {
            text->images1[i] = new GolModelMaterialTable;
            text->images1[i]->alloc(renderDevice(), 1);
            Name8_Copy(name, titleNames[i]);
            text->images1[i]->setMaterial(0, findFontMaterial(text->titleMaterials, name));
        }
        dirs->pop();
    }
    text->objs = new WorldObject*[7];
    i = 0;
    do {
        text->objs[i] = NULL;
        i++;
    } while (i < 7);
    text->scale = 1.0f;
    i = 0;
    do {
        ObjectDesc* desc = descs->add();
        sprintf(tag, gTextColorNames[i], suffix, &suffix);
        Name8_Copy(desc->name, tag);
        Name8_ToBaseName(desc->names[0][0], desc);
        desc->unk60 = 8;
        desc->flags = 0x4000;
        text->objs[i] = text->factory->createStatic(desc, 0);
        text->objs[i]->init();
        i++;
    } while (i < 7);
    dirs->pop();
    text->font = 0;
}
#else
INCLUDE_ASM("src/seg2/text_renderer", TextRenderer_Init);
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("src/seg2/text_renderer", D_800BC20C);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC218);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC220);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC22C);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC234);

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC240);
#endif

#ifdef NON_MATCHING
// differs: draft; the release loops are unverified
// Releases the colour objects and the loaded fonts.
void TextRenderer_Release(TextRenderer* text) {
    WorldObjectFactory* factory = gWorldObjectFactory;
    char name[8];
    u32 i = 0;

    do {
        WorldObject* obj = text->objs[i];
        if (obj != NULL) {
            obj->release();
            factory->destroy(obj);
        }
        i++;
    } while (i < 7);
    if (text->objs != NULL) {
        delete[] text->objs;
    }
    if (text->fonts & 1) {
        Name8_Copy(name, "mfonts.mdf");
        i = 0;
        do {
            text->images0[i]->free();
            delete text->images0[i];
            i++;
        } while (i < 64);
        gTrackObjManager->releaseMaterials(name, text->mainMaterials);
        gTrackObjManager->releaseTextures(name, text->mainTextures);
    }
    if (text->fonts & 4) {
        Name8_Copy(name, "nfonts.mdf");
        i = 0;
        do {
            text->images2[i]->free();
            delete text->images2[i];
            i++;
        } while (i < 47);
        gTrackObjManager->releaseMaterials(name, text->paperMaterials);
        gTrackObjManager->releaseTextures(name, text->paperTextures);
    }
    if (text->fonts & 2) {
        Name8_Copy(name, "tfonts.mdf");
        i = 0;
        do {
            text->images1[i]->free();
            delete text->images1[i];
            i++;
        } while (i < 47);
        gTrackObjManager->releaseMaterials(name, text->titleMaterials);
        gTrackObjManager->releaseTextures(name, text->titleTextures);
    }
}
#else
INCLUDE_ASM("src/seg2/text_renderer", TextRenderer_Release);
#endif

#ifdef NON_MATCHING
// The index of character `ch` in the current font's images; -1 if it has none.
s8 TextRenderer::getGlyphIndex(s8 ch) {  // differs: unverified draft
    s8 i;

    switch (font) {
        case 0:
            i = gMainFontGlyphs[ch].index;
            if (i >= 0x40 || i == -1) {
                return -1;
            }
            return i;
        case 1:
            i = gTitleFontGlyphs[ch].index;
            if (i < 0x2F && i != -1) {
                return i;
            }
            return -1;
        case 2:
            i = gPaperFontGlyphs[ch].index;
            if (i < 0x2F && i != -1) {
                return i;
            }
            return -1;
        default:
            return 0;
    }
}
#else
INCLUDE_ASM("src/seg2/text_renderer", getGlyphIndex__12TextRendererSc);
#endif

#ifdef NON_MATCHING
// differs: the characters passed to getAdvance are loaded with lb, the ROM's with lbu (unextended)
// Draws `str` with a black shadow: first in colour 0, slightly larger, 0.1 right and down
// and with the device's alpha override (0x80), then in the current colour 0.2 nearer.
void TextRenderer::drawShadowed(const char* str, void* dev, f32 x, f32 y, f32 size) {
    const char* s = str;
    s16 len = strlen(s);
    f32 width = getWidth(s);
    GameContext* ctx = gGameContextPtr;
    s32 colour = unk14;
    s16 i;
    f32 offset;

    ((GolRenderDevice*)ctx->unk48->unk78)->setAlphaOverride(0x80, 1);
    unk14 = 0;
    scale += 0.1f;
    offset = 0.0f;
    for (i = 0; i < len; i++, s++) {
        drawChar(*s, dev, i, width, x + 0.1f, y - 0.1f, offset, size);
        scale -= 0.1f;
        offset += getAdvance(*s);
        scale += 0.1f;
    }
    scale -= 0.1f;
    ((GolRenderDevice*)ctx->unk48->unk78)->clearAlphaOverride();
    s = str;
    len = strlen(s);
    width = getWidth(s);
    unk14 = colour;
    offset = 0.0f;
    for (i = 0; i < len; i++) {
        drawChar(*s, dev, i, width, x, y, offset, size + 0.2f);
        offset += getAdvance(*s++);
    }
}
#else
INCLUDE_ASM("src/seg2/text_renderer", drawShadowed__12TextRendererPCcPvfff);
#endif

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

    switch (unkC) {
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
    WorldObject* glyph = objs[unk14];
    if (glyph == NULL) {
        return;
    }
    TrackObj* shown = glyph->obj;
    f32 glyphScale = shown->model->unk40;
    shown->model->unk40 = glyphScale * scale;
    TrackObj* frame = owner->obj->obj;
    f32 rootScale = frame->model->unk40;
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
    entity->overrideAnim[0] = (GolModelBase*)image;
    if (!(rot.m[1][1] >= 0.0f)) {
        rot.m[1][1] = -rot.m[1][1];
        glyph->obj->entity->setRotation(&rot);
        glyph->obj->entity->setPosition(&pos);
    }
    glyph->draw();
    shown->model->unk40 = glyphScale;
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

    switch (unkC) {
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
    f32 rootScale = frame->model->unk40;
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

// Draws `str` plainly at (x, y), each character after the advance of those before it.
static inline void drawPlain(TextRenderer* text, const char* str, void* dev, f32 x, f32 y, f32 extra) {
    s16 len = strlen(str);
    f32 offset = 0.0f;
    f32 width = text->getWidth(str);
    s16 i;

    for (i = 0; i < len; i++) {
        text->drawChar(*str, dev, i, width, x, y, offset, extra);
        u8 ch = *str;
        str++;
        offset += text->getAdvance(ch);
    }
}

#ifdef NON_MATCHING
// differs: draft; the tag ladders and the loop are unverified
// Draws `str` with its tags: "%C" ends a line (`size` lower), "%N" the player's name, "%L" the
// level's, "%P" "Paperboy" or "Papergirl", "%S<col>" a colour (BLK WHT BLU GRN RED YEL PRP),
// "%V<act>" the glyph of the pad button bound to an action (ACC BRA HOP MAP PWR CAM TRL TRR
// SWI) or of A/B (ABT, BBT); with `shadowed` each line is drawn with drawShadowed.
void TextRenderer::drawFormatted(const char* str, void* dev, f32 x, f32 y, f32 size, s32 shadowed) {
    char text[0x400];
    char line[0x40];
    char tag[8];
    TextRenderer* drawer = gTextRenderer;
    GameSettings* settings = gGameSettings;
    u32 len = strlen(str);
    strcpy(text, str);
    s32 n = 0;
    u32 i = 0;
    char* src = text;
    f32 dy = 0.0f;
    char* playerName = settings->name;

    for (; i < len; i++) {
        char* at = &src[i];
        if (*at != '%') {
            line[n++] = *at;
            continue;
        }
        char c = src[i + 1];
        if (c == 'C') {
            line[n] = '\0';
            if (shadowed) {
                drawer->drawShadowed(line, dev, x, y + dy, 0.3f);
            } else {
                drawPlain(drawer, line, dev, x, y + dy, 0.3f);
            }
            n = 0;
            i++;
            line[0] = '\0';
            dy -= size;
        } else if (c == 'N') {
            line[n] = ' ';
            line[n + 1] = '\0';
            strcat(line, playerName);
            i++;
            n += 1 + strlen(playerName);
        } else if (c == 'L') {
            line[n] = ' ';
            line[n + 1] = '\0';
            strcat(line, gGameSubContext->unk17C);
            i++;
            n += 1 + strlen(gGameSubContext->unk17C);
        } else if (c == 'P') {
            line[n] = '\0';
            if (settings->unk18 == 0) {
                strcat(line, "Paperboy");
                n += 8;
            } else {
                strcat(line, "Papergirl");
                n += 9;
            }
            i++;
        } else if (c == 'S') {
            strncpy(tag, at, 5);
            tag[5] = '\0';
            if (strcmp(tag, "%SBLK") == 0) {
                unk14 = 0;
            } else if (strcmp(tag, "%SWHT") == 0) {
                unk14 = 1;
            } else if (strcmp(tag, "%SBLU") == 0) {
                unk14 = 2;
            } else if (strcmp(tag, "%SGRN") == 0) {
                unk14 = 3;
            } else if (strcmp(tag, "%SRED") == 0) {
                unk14 = 4;
            } else if (strcmp(tag, "%SYEL") == 0) {
                unk14 = 5;
            } else if (strcmp(tag, "%SPRP") == 0) {
                unk14 = 6;
            }
            i += 4;
        } else if (c == 'V') {
            u8 glyph = 1;
            PlayerInput* input = (PlayerInput*)gInputRouter->handlers[1];
            strncpy(tag, at, 5);
            tag[5] = '\0';
            if (strcmp(tag, "%VACC") == 0) {
                glyph = input->getSlotGlyph(input->findLayoutSlot(0x12));
            } else if (strcmp(tag, "%VBRA") == 0) {
                glyph = input->getSlotGlyph(input->findLayoutSlot(0x14));
            } else if (strcmp(tag, "%VHOP") == 0) {
                glyph = input->getSlotGlyph(input->findLayoutSlot(0x16));
            } else if (strcmp(tag, "%VMAP") == 0) {
                glyph = input->getSlotGlyph(input->findLayoutSlot(0x20));
            } else if (strcmp(tag, "%VPWR") == 0) {
                glyph = input->getSlotGlyph(input->findLayoutSlot(0x18));
            } else if (strcmp(tag, "%VCAM") == 0) {
                glyph = input->getSlotGlyph(input->findLayoutSlot(0x1E));
            } else if (strcmp(tag, "%VTRL") == 0) {
                glyph = input->getSlotGlyph(input->findLayoutSlot(0x1A));
            } else if (strcmp(tag, "%VTRR") == 0) {
                glyph = input->getSlotGlyph(input->findLayoutSlot(0x1C));
            } else if (strcmp(tag, "%VSWI") == 0) {
                glyph = input->getSlotGlyph(input->findLayoutSlot(2));
            } else if (strcmp(tag, "%VABT") == 0) {
                glyph = 1;
            } else if (strcmp(tag, "%VBBT") == 0) {
                glyph = 2;
            }
            line[n++] = glyph;
            i += 4;
        } else {
            line[n++] = *at;
        }
    }
    line[n] = '\0';
    if (shadowed) {
        drawer->drawShadowed(line, dev, x, y + dy, 0.5f);
        return;
    }
    drawPlain(drawer, line, dev, x, y + dy, 0.5f);
}
#else
INCLUDE_ASM("src/seg2/text_renderer", drawFormatted__12TextRendererPCcPvfffl);
#endif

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

s32 TextRenderer::getFont() {
    return font;
}

#ifdef NON_MATCHING
// The width of `str`: its glyphs' widths, in tenths of the scale.
f32 TextRenderer::getWidth(const char* str) {  // differs: unverified draft; its 10.0 is the stub's literal
    u32 i = 0;
    f32 width = 0.0f;
    const char* p = str;

    while (i < strlen(str)) {
        u8 ch = *p;
        f32 w = 0.0f;

        p++;
        switch (font) {
            case 0:
                w = gMainFontGlyphs[(s8)ch].width;
                break;
            case 1:
                w = gTitleFontGlyphs[(s8)ch].width;
                break;
            case 2:
                w = gPaperFontGlyphs[(s8)ch].width;
                break;
        }
        i++;
        width += (w / 10.0f) * scale;
    }
    return width;
}
#else
INCLUDE_ASM("src/seg2/text_renderer", getWidth__12TextRendererPCc);
#endif

// The image of character `ch` in the current font.
void* TextRenderer::getGlyphImage(char ch) {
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

#ifdef NON_MATCHING
// Draws the characters of `str` whose place (x + index) lies in [lo, hi].
void TextRenderer::drawClipped(const char* str, void* dev, f32 x, f32 y, f32 lo, f32 hi) {  // differs: unverified draft
    s16 len = strlen(str);
    s16 i = 0;

    if (len > 0) {
        do {
            f32 at = i + x;

            if (lo <= at && at <= hi) {
                drawChar(*str, dev, i, len, x, y, 0.0f, 0.0f);
            }
            i++;
            str++;
        } while (i < len);
    }
}
#else
INCLUDE_ASM("src/seg2/text_renderer", drawClipped__12TextRendererPCcPvffff);
#endif

// The x of the bounding sphere's centre of colour object `ch`'s model, negated.
f32 TextRenderer::getGlyphBearing(s8 ch) {
    s8 index = getGlyphIndex(ch);
    if (index >= 0) {
        WorldObject* glyph = objs[index];
        if (glyph != NULL) {
            N64Model* model = glyph->obj->model;
            Vec3f center;
            f32 radius;
            model->computeBounds(&center, &radius, model->unk40);
            return -center.x;
        }
    }
    return 0.0f;
}

INCLUDE_RODATA("src/seg2/text_renderer", D_800BC324);

#ifdef NON_MATCHING
// The advance of character `ch`: its width in tenths of the scale.
f32 TextRenderer::getAdvance(char ch) {  // differs: unverified draft; its 10.0 is the stub D_800BC324
    TextRenderer_Glyph* glyphs;
    f32 w = 0.0f;

    if (font == 0) {
        glyphs = gMainFontGlyphs;
    } else if (font == 1) {
        glyphs = gTitleFontGlyphs;
    } else if (font == 2) {
        glyphs = gPaperFontGlyphs;
    } else {
        return w / 10.0f * scale;
    }
    w = glyphs[ch].width;
    return w / 10.0f * scale;
}
#else
INCLUDE_ASM("src/seg2/text_renderer", getAdvance__12TextRendererc);
#endif

#ifdef NON_MATCHING
// Draws `str` at (x, y), each character after the advance of those before it.
void TextRenderer::draw(const char* str, void* dev, f32 x, f32 y, f32 extra) {  // differs: unverified draft
    if (str != NULL) {
        f32 offset = 0.0f;
        s16 len = strlen(str);
        f32 width = getWidth(str);
        s16 i = 0;

        if (len > 0) {
            do {
                u8 ch;

                drawChar(*str, dev, i, width, x, y, offset, extra);
                ch = *str;
                str++;
                i++;
                offset += getAdvance(ch);
            } while (i < len);
        }
    }
}
#else
INCLUDE_ASM("src/seg2/text_renderer", draw__12TextRendererPCcPvfff);
#endif

#ifdef NON_MATCHING
void TextRenderer::drawAtObject(const char* str, GameObject* owner, Mat3f* rot) {  // differs: unverified draft
    s16 len = strlen(str);
    s16 i = 0;

    if (len > 0) {
        f32 n = len;

        do {
            drawCharAtObject(*str, owner, i, n, rot);
            str++;
            i++;
        } while (i < len);
    }
}
#else
INCLUDE_ASM("src/seg2/text_renderer", drawAtObject__12TextRendererPCcP10GameObjectP5Mat3f);
#endif

TextRenderer::~TextRenderer() {
    gTextRenderer = NULL;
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
    unk14 = 1;
    fonts = 0;
}
