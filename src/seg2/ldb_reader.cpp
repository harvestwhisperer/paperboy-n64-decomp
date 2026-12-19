#include "common.h"
#include "types/gol_bin_parser.h"
#include "types/object_record.h"
#include "types/object_record_list.h"
#include "types/object_desc_db.h"
#include "types/track_obj.h"
#include "types/unk_800F1B78_props.h"
#include "types/path.h"
#include "types/region.h"
#include "types/group_def.h"
#include "types/game.h"
#include "types/level_db.h"
#include "types/ui_command_registry.h"
#include "types/flag_mask.h"
#include "src/main/name_utils.h"
#include "src/seg2/object_record_list.h"
#include "src/seg2/player.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/world_collision.h"
#include "src/seg2/ldb_reader.h"
#include "ids/tokens/ldb.h"

// An unused "NULL" of a header's inline function.
static inline const char* nullName() {
    return "NULL";
}

// Reads the next token as a string (a virtual call: the parser is reached through a pointer).
static inline u8* nextString(GolFileParser* parser) {
    parser->nextToken();
    return parser->stringValue;
}

// Skips `[n]` records: keywords Unk2E..Unk31 alone, Unk32 with a token and an int, until `}`.
void Ldb_SkipRecords(ObjectDescDb* db, LevelDb* section, GolFileParser* parser) {
    parser->expectToken(TOKEN_OPEN_BRACKET);
    parser->readInt();
    s32 n = parser->intValue;
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    while (--n != -1) {
        parser->expectToken(TOKEN_OPEN_BRACE);
        u32 token;
        while ((token = parser->nextToken()) != TOKEN_CLOSE_BRACE) {
            switch (token) {
                case LDB_Unk2E:
                case LDB_Unk2E + 1:
                case LDB_Unk2E + 2:
                case LDB_Unk31:
                    break;
                case LDB_Unk32:
                    parser->nextToken();
                    parser->readInt();
                    break;
                default:
                    parser->parseError(0);
                    break;
            }
        }
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

// Reads the record's values: `[n] [mask]`, an int per unmasked value.
void Ldb_ReadValues(GolFileParser* parser, ObjectRecord* rec) {
    FlagMask flags;
    u32 mask;
    parser->expectToken(TOKEN_OPEN_BRACKET);
    u32 count = parser->readInt();
    rec->allocValues(count);
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACKET);
    mask = parser->readInt();
    rec->masks[3] = mask;
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    flags.start(&mask);
    for (u32 i = 0; i < count; i++) {
        if (flags.testNext()) {
            continue;
        }
        rec->getValues()[i] = parser->readInt();
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

// Reads the section's camera placement: `{` position, direction, a third vector `}` into
// LevelDb 0x1C, 0x34, 0x28.
void Ldb_ReadPlacement(GolFileParser* parser, LevelDb* section) {
    Vec3f a;
    Vec3f b;
    parser->expectToken(TOKEN_OPEN_BRACE);
    a.x = parser->readFloat();
    a.y = parser->readFloat();
    a.z = parser->readFloat();
    *(Vec3f*)&section->unk1C = a;
    b.x = parser->readFloat();
    b.y = parser->readFloat();
    b.z = parser->readFloat();
    *(Vec3f*)&section->unk34 = b;
    b.x = parser->readFloat();
    b.y = parser->readFloat();
    b.z = parser->readFloat();
    *(Vec3f*)&section->unk28 = b;
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

static inline void setColor(UiCommandRegistry* reg, s32 i, ColorRGBA c) {
    *(ColorRGBA*)&reg->pad8C5[i * 4] = c;
}

// Reads the UI's colours: `[n] {` red, green, blue each (alpha 0).
void Ldb_ReadColors(GolFileParser* parser) {
    ColorRGBA c;
    memset(&c, 0, sizeof(c));
    UiCommandRegistry* reg = gUiCommandRegistry;
    parser->expectToken(TOKEN_OPEN_BRACKET);
    s32 n = parser->readInt();
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    for (s32 i = 0; i < n; i++) {
        c.r = parser->readInt();
        c.g = parser->readInt();
        c.b = parser->readInt();
        setColor(reg, i, c);
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

static inline ObjectRecord_Props* propsOf(ObjectRecord* rec) {
    return rec->props;
}

// Reads an object's properties block entry `slot`: the link names (slots 0..10) or, for the
// special slots, its type's block (12 options, 13 a float and an int, 14 a start place, 15
// names, 16 a caption's timing, 17 a second colour). Makes the block first (type by slot).
void Ldb_ReadProps(s32 slot, ObjectRecord* rec, GolFileParser* parser) {
    if (rec->type == 0) {
        if (slot == 12) {
            rec->makeProps(2);
        } else if (slot == 13) {
            rec->makeProps(3);
        } else if (slot == 14) {
            rec->makeProps(4);
        } else if (slot == 16) {
            rec->makeProps(5);
        } else if (slot == 15) {
            rec->makeProps(6);
        } else if (slot == 17) {
            rec->makeProps(7);
        } else {
            rec->makeProps(1);
        }
    }
    switch (rec->type) {
        case 2: {
            ObjectRecord_Props2* props = (ObjectRecord_Props2*)rec->props;
            if (slot == 12) {
                parser->expectToken(TOKEN_OPEN_BRACKET);
                u8 n = parser->readInt();
                parser->expectToken(TOKEN_CLOSE_BRACKET);
                parser->expectToken(TOKEN_OPEN_BRACE);
                for (u8 i = 0; i < n; i++) {
                    strcpy(props->options[i], (char*)nextString(parser));
                    props->count++;
                }
                parser->expectToken(TOKEN_CLOSE_BRACE);
            } else {
                strcpy(props->names[slot], (char*)nextString(parser));
            }
            break;
        }
        case 3: {
            ObjectRecord_Props3* block = (ObjectRecord_Props3*)rec->props;
            ObjectRecord_Props3* props = block;
            if (slot == 13) {
                parser->expectToken(TOKEN_OPEN_BRACE);
                parser->nextToken();
                *(f32*)&block->rowSpacing = parser->readFloat();
                parser->nextToken();
                block->rowsShown = parser->readInt();
                parser->expectToken(TOKEN_CLOSE_BRACE);
            } else {
                strcpy(props->names[slot], (char*)nextString(parser));
            }
            break;
        }
        case 6: {
            ObjectRecord_Props6* block = (ObjectRecord_Props6*)rec->props;
            ObjectRecord_Props6* props = block;
            if (slot == 15) {
                parser->expectToken(TOKEN_OPEN_BRACE);
                parser->nextToken();
                u32 n = parser->readInt();
                block->lineCount = n;
                for (u8 i = 0; i < n; i++) {
                    strcpy((char*)&props->entries[i], (char*)nextString(parser));
                }
                parser->expectToken(TOKEN_CLOSE_BRACE);
            } else {
                strcpy(props->names[slot], (char*)nextString(parser));
            }
            break;
        }
        case 7: {
            ObjectRecord_Props7* block = (ObjectRecord_Props7*)rec->props;
            ObjectRecord_Props7* props = block;
            if (slot == 17) {
                ColorRGBA c;
                parser->expectToken(TOKEN_OPEN_BRACE);
                c.r = parser->readInt();
                c.g = parser->readInt();
                c.b = parser->readInt();
                c.a = parser->readInt();
                *(ColorRGBA*)block->color2 = c;
                parser->expectToken(TOKEN_CLOSE_BRACE);
            } else {
                strcpy(props->names[slot], (char*)nextString(parser));
            }
            break;
        }
        case 4: {
            ObjectRecord_Props4* block = (ObjectRecord_Props4*)rec->props;
            ObjectRecord_Props4* props = block;
            if (slot == 14) {
                Vec3f v;
                Vec2f pair;
                parser->expectToken(TOKEN_OPEN_BRACE);
                strcpy(block->level, (char*)nextString(parser));
                parser->nextToken();
                v.x = parser->readFloat();
                v.y = parser->readFloat();
                v.z = parser->readFloat();
                block->setStartPos(&v);
                parser->nextToken();
                block->unk88.x = parser->readFloat();
                parser->nextToken();
                pair.x = parser->readFloat();
                pair.y = parser->readFloat();
                *(Vec2f*)&block->unk88.y = pair;
                parser->nextToken();
                v.x = parser->readFloat();
                v.y = parser->readFloat();
                v.z = parser->readFloat();
                block->unk94 = v;
                parser->nextToken();
                v.x = parser->readFloat();
                v.y = parser->readFloat();
                v.z = parser->readFloat();
                *(Vec3f*)&block->unkA4 = v;
                parser->expectToken(TOKEN_CLOSE_BRACE);
            } else {
                strcpy(props->names[slot], (char*)nextString(parser));
            }
            break;
        }
        case 5: {
            ObjectRecord_Props5* block = (ObjectRecord_Props5*)rec->props;
            ObjectRecord_Props5* props = block;
            if (slot == 16) {
                parser->expectToken(TOKEN_OPEN_BRACE);
                switch ((u32)parser->nextToken()) {
                    case LDB_Blink:
                        block->blinks = parser->readInt();
                        block->onTime = parser->readInt();
                        block->offTime = parser->readInt();
                        block->duration = parser->readInt();
                        parser->nextToken();
                        strcpy(block->caption, (char*)nextString(parser));
                        parser->nextToken();
                        block->delay = parser->readFloat();
                        break;
                    case LDB_Scroll:
                        block->scrolls = parser->readInt();
                        block->scrollStep = parser->readFloat();
                        block->direction = parser->readInt();
                        block->bottom = parser->readFloat();
                        block->top = parser->readFloat();
                        block->start = parser->readFloat();
                        parser->nextToken();
                        strcpy(block->caption, (char*)nextString(parser));
                        parser->nextToken();
                        block->delay = parser->readFloat();
                        break;
                    case LDB_Static:
                        parser->nextToken();
                        strcpy(block->caption, (char*)nextString(parser));
                        break;
                }
                parser->expectToken(TOKEN_CLOSE_BRACE);
            } else {
                strcpy(props->names[slot], (char*)nextString(parser));
            }
            break;
        }
        case 1: {
            ObjectRecord_Props1* props = (ObjectRecord_Props1*)rec->props;
            strcpy(props->names[slot], (char*)nextString(parser));
            break;
        }
    }
}

// Reads the record's caption text (types 1..6).
void Ldb_ReadPropsName(ObjectRecord* rec, GolFileParser* parser) {
    u8* name = nextString(parser);
    switch (rec->type) {
        case 1:
            strcpy(propsOf(rec)->text, (char*)name);
            break;
        case 2:
            strcpy(propsOf(rec)->text, (char*)name);
            break;
        case 3:
            strcpy(propsOf(rec)->text, (char*)name);
            break;
        case 4:
            strcpy(propsOf(rec)->text, (char*)name);
            break;
        case 5:
            strcpy(propsOf(rec)->text, (char*)name);
            break;
        case 6:
            strcpy(propsOf(rec)->text, (char*)name);
            break;
    }
}

// Reads the record's colour (four bytes; types 1..6).
void Ldb_ReadPropsColor(ObjectRecord* rec, GolFileParser* parser) {
    u8 rgba[4];
    rgba[0] = parser->readInt();
    rgba[1] = parser->readInt();
    rgba[2] = parser->readInt();
    rgba[3] = parser->readInt();
    switch (rec->type) {
        case 1:
            propsOf(rec)->setColor(rgba);
            break;
        case 2:
            propsOf(rec)->setColor(rgba);
            break;
        case 3:
            propsOf(rec)->setColor(rgba);
            break;
        case 4:
            propsOf(rec)->setColor(rgba);
            break;
        case 5:
            propsOf(rec)->setColor(rgba);
            break;
        case 6:
            propsOf(rec)->setColor(rgba);
            break;
    }
}

// Reads whether the record starts hidden (types 1..6).
void Ldb_ReadPropsHidden(ObjectRecord* rec, GolFileParser* parser) {
    s32 hidden = parser->readInt();
    switch (rec->type) {
        case 1: {
            ObjectRecord_Props1* props = (ObjectRecord_Props1*)propsOf(rec);
            props->setHidden(hidden);
            break;
        }
        case 2: {
            ObjectRecord_Props2* props = (ObjectRecord_Props2*)propsOf(rec);
            props->setHidden(hidden);
            break;
        }
        case 3: {
            ObjectRecord_Props3* props = (ObjectRecord_Props3*)propsOf(rec);
            props->setHidden(hidden);
            break;
        }
        case 4: {
            ObjectRecord_Props4* props = (ObjectRecord_Props4*)propsOf(rec);
            props->setHidden(hidden);
            break;
        }
        case 5: {
            ObjectRecord_Props5* props = (ObjectRecord_Props5*)propsOf(rec);
            props->setHidden(hidden);
            break;
        }
        case 6: {
            ObjectRecord_Props6* props = (ObjectRecord_Props6*)propsOf(rec);
            props->setHidden(hidden);
            break;
        }
    }
}

static inline void setUnk1C(Path* path, s32 on) {
    path->unk1C = on;
}

// Reads the record's paths: `[n] [mask]`, then per unmasked path its anchoring (Relative or
// Absolute), flags until its closure (Unk42, then Closed or Open), its type (PathType0, Polyline,
// Spline with a tension, PathType3) and `[nodes]` flag and position each.
void Ldb_ReadPaths(GolFileParser* parser, ObjectRecord* rec) {
    FlagMask flags;
    u32 mask;
    Vec3f v;
    parser->expectToken(TOKEN_OPEN_BRACKET);
    u32 count = parser->readInt();
    rec->allocItems(count);
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACKET);
    mask = parser->readInt();
    rec->masks[0] = mask;
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    flags.start(&mask);
    for (u32 i = 0; i < count; i++) {
        if (flags.testNext()) {
            continue;
        }
        Path* path = &rec->getItems()[i];
        s32 done;
        switch (parser->nextToken()) {
            case LDB_Relative:
                path->setRelative(NULL, 1);
                break;
            case LDB_Absolute:
                path->setRelative(NULL, 0);
                break;
        }
        done = FALSE;
        while (!done) {
            s32 token = parser->nextToken();
            switch (token) {
                case LDB_Unk42:
                    setUnk1C(path, 1);
                    break;
                case LDB_Closed:
                    path->closed = 1;
                    path->updateLengths();
                    done = TRUE;
                    break;
                case LDB_Open:
                    path->closed = 0;
                    path->updateLengths();
                    done = TRUE;
                    break;
            }
        }
        switch ((u32)parser->nextToken()) {
            case LDB_PathType0:
                path->type = 0;
                break;
            case LDB_Polyline:
                path->type = 1;
                break;
            case LDB_Spline:
                path->type = 2;
                path->setTension(parser->readFloat());
                break;
            case LDB_PathType3:
                path->type = 3;
                break;
        }
        parser->expectToken(TOKEN_OPEN_BRACKET);
        u32 n = parser->readInt();
        path->grow(n);
        parser->expectToken(TOKEN_CLOSE_BRACKET);
        parser->expectToken(TOKEN_OPEN_BRACE);
        for (u32 j = 0; j < n; j++) {
            u8 flag = parser->readInt();
            path->setNodeFlag(j, flag);
            v.x = parser->readFloat();
            v.y = parser->readFloat();
            v.z = parser->readFloat();
            path->setNode(j, &v);
        }
        path->updateLengths();
        parser->expectToken(TOKEN_CLOSE_BRACE);
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

// Reads the record's spheres: `[n] [mask]`, then per unmasked sphere its anchoring (Relative or
// Absolute), radius and position.
void Ldb_ReadSpheres(GolFileParser* parser, ObjectRecord* rec) {
    FlagMask flags;
    u32 mask;
    Vec3f v;
    parser->expectToken(TOKEN_OPEN_BRACKET);
    u32 count = parser->readInt();
    rec->allocSpheres(count);
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACKET);
    mask = parser->readInt();
    rec->masks[1] = mask;
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    flags.start(&mask);
    for (u32 i = 0; i < count; i++) {
        if (flags.testNext()) {
            continue;
        }
        Region* sphere = &rec->getSpheres()[i];
        switch (parser->nextToken()) {
            case LDB_Relative:
                sphere->setAttached(1);
                break;
            case LDB_Absolute:
                sphere->setAttached(0);
                break;
        }
        sphere->radius = parser->readFloat();
        v.x = parser->readFloat();
        v.y = parser->readFloat();
        v.z = parser->readFloat();
        sphere->setWorldPos(&v);
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

// Reads the record's data blocks: `[n] [mask]`, then per unmasked block a name and `[size]` ints.
void Ldb_ReadDataBlocks(GolFileParser* parser, ObjectRecord* rec) {
    FlagMask flags;
    u32 mask;
    char name[8];
    parser->expectToken(TOKEN_OPEN_BRACKET);
    u32 count = parser->readInt();
    rec->allocGroupDefs(count);
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACKET);
    mask = parser->readInt();
    rec->masks[2] = mask;
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    flags.start(&mask);
    for (u32 i = 0; i < count; i++) {
        if (flags.testNext()) {
            continue;
        }
        u32 j = 0;
        GroupDef* block = &rec->getGroupDefs()[i];
        Name8_Copy(name, (char*)nextString(parser));
        block->setName(name);
        parser->expectToken(TOKEN_OPEN_BRACKET);
        u32 size = parser->readInt();
        block->alloc(size);
        parser->expectToken(TOKEN_CLOSE_BRACKET);
        parser->expectToken(TOKEN_OPEN_BRACE);
        while (j < size) {
            u8 v = parser->readInt();
            block->data[j++] = v;
        }
        parser->expectToken(TOKEN_CLOSE_BRACE);
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

// The counter ReadObject raises around the setUp/setDir calls (a word in world_collision's
// .data object, which the ROM reaches without a relocation).
#define sObjectAxisDepth (*(s32*)((u8*)&gWorldCollision + 0x10))

// Reads the object list: `[n] {` then per object its tokens until `}`: kind, name (its
// description, marked used), position, up, direction, placement, ..., paths, spheres, data
// blocks, values, flags, variant, coin and the properties block's entries (link and block
// keywords, by slot).
s32 Ldb_ReadObject(ObjectDescDb* db, LevelDb* section, GolFileParser* parser, s32* count) {
    parser->expectToken(TOKEN_OPEN_BRACKET);
    parser->readInt();
    s32 n = parser->intValue;
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    for (s32 i = 0; i < n; i++) {
        parser->expectToken(TOKEN_OPEN_BRACE);
        ObjectRecord* rec = gObjectRecordList->add(NULL);
        s32 token;
        while ((token = parser->nextToken()) != TOKEN_CLOSE_BRACE) {
            switch (token) {
                case LDB_Id:
                    parser->nextToken();
                    rec->setId(parser->readInt());
                    break;
                case LDB_Unk35:
                    parser->nextToken();
                    break;
                case LDB_Desc: {
                    char name[8];
                    parser->nextToken();
                    char* s = (char*)parser->stringValue;
                    rec->setName(s);
                    Name8_Copy(name, s);
                    rec->desc = db->find(name);
                    rec->desc->mark();
                    break;
                }
                case LDB_Position: {
                    Vec3f a;
                    a.x = parser->readFloat();
                    a.y = parser->readFloat();
                    a.z = parser->readFloat();
                    rec->setPos(&a);
                    break;
                }
                case LDB_UpVector: {
                    Vec3f a;
                    a.x = parser->readFloat();
                    a.y = parser->readFloat();
                    a.z = parser->readFloat();
                    sObjectAxisDepth++;
                    rec->setUp(&a);
                    sObjectAxisDepth--;
                    break;
                }
                case LDB_Direction: {
                    Vec3f a;
                    a.x = parser->readFloat();
                    a.y = parser->readFloat();
                    a.z = parser->readFloat();
                    sObjectAxisDepth++;
                    rec->setDir(&a);
                    sObjectAxisDepth--;
                    break;
                }
                case LDB_Placement: {
                    Vec3f a;
                    Vec3f b;
                    Vec3f c;
                    a.x = parser->readFloat();
                    a.y = parser->readFloat();
                    a.z = parser->readFloat();
                    b.x = parser->readFloat();
                    b.y = parser->readFloat();
                    b.z = parser->readFloat();
                    c.x = parser->readFloat();
                    c.y = parser->readFloat();
                    c.z = parser->readFloat();
                    rec->setPos(&a);
                    rec->setOrientation(&b, &c);
                    break;
                }
                case LDB_Script: {
                    char name[8];
                    Name8_Copy(name, (char*)nextString(parser));
                    rec->setScript(name);
                    break;
                }
                case LDB_Unk3C:
                    rec->unk4B = parser->readInt();
                    break;
                case LDB_PoseAnim:
                    rec->poseAnim = parser->readInt();
                    break;
                case LDB_PoseTime:
                    rec->poseTime = parser->readInt();
                    break;
                case LDB_Scale:
                    rec->unk40 = parser->readFloat();
                    break;
                case LDB_Unk40:
                    parser->nextToken();
                    parser->readInt();
                    if (parser->nextToken() != LDB_Unk53) {
                        parser->parseError(0);
                    }
                    break;
                case LDB_Paths:
                    Ldb_ReadPaths(parser, rec);
                    break;
                case LDB_Spheres:
                    Ldb_ReadSpheres(parser, rec);
                    break;
                case LDB_DataBlocks:
                    Ldb_ReadDataBlocks(parser, rec);
                    break;
                case LDB_Values:
                    Ldb_ReadValues(parser, rec);
                    break;
                case LDB_UseFlags: {
                    u16 flags = parser->readInt();
                    rec->useFlags = flags;
                    if (flags & 0x7000) {
                        rec->useSubscribers = parser->readInt();
                    }
                    break;
                }
                case LDB_Variant:
                    rec->setVariantOnce(parser->readInt());
                    break;
                case LDB_Unk51:
                    parser->nextToken();
                case LDB_Unk4E:
                    parser->readInt();
                    break;
                case LDB_Coin:
                    rec->setCoin(1);
                    break;
                case LDB_UiName:
                    Ldb_ReadProps(0, rec, parser);
                    break;
                case LDB_List:
                    Ldb_ReadProps(8, rec, parser);
                    break;
                case LDB_Next:
                    Ldb_ReadProps(1, rec, parser);
                    break;
                case LDB_Select:
                    Ldb_ReadProps(2, rec, parser);
                    break;
                case LDB_Back:
                    Ldb_ReadProps(10, rec, parser);
                    break;
                case LDB_Child:
                    Ldb_ReadProps(3, rec, parser);
                    break;
                case LDB_Up:
                    Ldb_ReadProps(4, rec, parser);
                    break;
                case LDB_Down:
                    Ldb_ReadProps(5, rec, parser);
                    break;
                case LDB_Right:
                    Ldb_ReadProps(7, rec, parser);
                    break;
                case LDB_Left:
                    Ldb_ReadProps(6, rec, parser);
                    break;
                case LDB_Options:
                    Ldb_ReadProps(12, rec, parser);
                    break;
                case LDB_ScrollList:
                    Ldb_ReadProps(13, rec, parser);
                    break;
                case LDB_LevelSign:
                    Ldb_ReadProps(14, rec, parser);
                    break;
                case LDB_TextLines:
                    Ldb_ReadProps(15, rec, parser);
                    break;
                case LDB_ClearColor:
                    Ldb_ReadProps(17, rec, parser);
                    break;
                case LDB_Link9:
                    Ldb_ReadProps(9, rec, parser);
                    break;
                case LDB_Label:
                    Ldb_ReadPropsName(rec, parser);
                    break;
                case LDB_Color:
                    Ldb_ReadPropsColor(rec, parser);
                    break;
                case LDB_Hidden:
                    Ldb_ReadPropsHidden(rec, parser);
                    break;
                case LDB_Caption:
                    Ldb_ReadProps(16, rec, parser);
                    break;
                default:
                    parser->parseError(0);
                    break;
            }
        }
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
    return n;
}

// Reads the UI's command table: `[n] {` a name, a kind and a key each.
void Ldb_ReadCommand(GolFileParser* parser) {
    UiCommandRegistry* reg = gUiCommandRegistry;
    parser->expectToken(TOKEN_OPEN_BRACKET);
    u8 n = parser->readInt();
    reg->unk8C4 = n;
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    for (u8 i = 0; i < n; i++) {
        UiCommand* cmd = &reg->entries[i];
        cmd->setName((char*)nextString(parser));
        cmd->setKind(parser->nextToken());
        cmd->setKey(parser->nextToken());
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

#ifdef NON_MATCHING
// Reads a `.LDB` level database into `section`: the UI colours and commands, the camera
// placement, the level's names (SourceFile..TextureFile), records it skips (SkippedRecords) and
// the object list (Objects, which ends the file). With `link`, links the object descriptions;
// then hands each new record to the section (createObject, with `a3`).
void Ldb_Read(const char* path, LevelDb* section, s32 link, s32 a3) {  // differs: the record list and its end are in s1 and s2, the ROM has them the other way round
    s32 done = FALSE;
    s32 objects = 0;
    GolBinParser parser;
    ObjectRecordList* list = gObjectRecordList;
    ObjectDescDb* db = gObjectDescDb;
    u32 first = list->count;
    parser.selectDriver(path);
    while (!done) {
        switch (parser.nextToken()) {
            case LDB_Colors:
                Ldb_ReadColors(&parser);
                break;
            case LDB_Commands:
                Ldb_ReadCommand(&parser);
                break;
            case LDB_Camera:
                Ldb_ReadPlacement(&parser, section);
                break;
            case LDB_SourceFile:
                section->setSourceFile((char*)nextString(&parser));
                break;
            case LDB_LevelName:
                section->setLevelName((char*)nextString(&parser));
                break;
            case LDB_Description:
                section->setDescription((char*)nextString(&parser));
                break;
            case LDB_Date:
                section->setDate((char*)nextString(&parser));
                break;
            case LDB_Unk2B:
                nextString(&parser);
                break;
            case LDB_TextureFile:
                section->setTextureFile((char*)nextString(&parser));
                break;
            case LDB_SkippedRecords:
                Ldb_SkipRecords(db, section, &parser);
                break;
            case LDB_Objects:
                Ldb_ReadObject(db, section, &parser, &objects);
                done = TRUE;
                break;
            default:
                parser.parseError(0);
                break;
        }
    }
    parser.close();
    if (link) {
        db->func_800F4D48();
    }
    list = gObjectRecordList;
    u32 end = list->count;
    for (u32 i = first; i < end; i++) {
        ObjectRecord* rec = list->items[i];
        section->createObject(rec, a3);
    }
}
#else
INCLUDE_ASM("src/seg2/ldb_reader", Ldb_Read);
#endif
