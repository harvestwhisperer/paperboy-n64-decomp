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
#include "types/ldb_mask.h"
#include "src/main/name_utils.h"
#include "src/seg2/object_record_list.h"
#include "src/seg2/player.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/world_collision.h"
#include "src/seg2/ldb_reader.h"
#include "ids/tokens/ldb.h"

INCLUDE_RODATA("src/seg2/ldb_reader", D_800B22F0);

// Reads the next token as a string (a virtual call: the parser is reached through a pointer).
static inline u8* nextString(GolFileParser* parser) {
    parser->nextToken();
    return parser->stringValue;
}

// Whether the next entry of a `[n] [mask]` list is masked out: the records' flag-word reader
// (LevelRecord::testFlag over `mask`, bit `next`, counting up).
static inline s32 isSkipped(LdbMask* mask) {
    return ((LevelRecord*)mask)->testFlag(mask->next++);
}

// Starts a mask reader over `bits`.
static inline void initMask(LdbMask* mask, u32* bits) {
    mask->next = 0;
    mask->unkC = 0;
    mask->bits = bits;
}

#ifdef NON_MATCHING
// Reads an object's properties block entry `slot`: the link names (slots 0..10) or, for the
// special slots, its type's block (12 options, 13 a float and an int, 14 a start place, 15
// names, 16 a caption's timing, 17 a second colour). Makes the block first (type by slot).
void Ldb_ReadProps(s32 slot, ObjectRecord* rec, GolFileParser* parser) {  // differs: the type tests and the per-type blocks are laid out differently, 3 instructions longer
    if (rec->type == 0) {
        s32 type;
        if (slot == 12) {
            type = 2;
        } else if (slot == 13) {
            type = 3;
        } else if (slot == 14) {
            type = 4;
        } else if (slot == 16) {
            type = 5;
        } else if (slot == 15) {
            type = 6;
        } else if (slot == 17) {
            type = 7;
        } else {
            type = 1;
        }
        rec->makeProps(type);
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
            ObjectRecord_Props3* props = (ObjectRecord_Props3*)rec->props;
            if (slot == 13) {
                parser->expectToken(TOKEN_OPEN_BRACE);
                parser->nextToken();
                *(f32*)&props->rowSpacing = parser->readFloat();
                parser->nextToken();
                props->rowsShown = parser->readInt();
                parser->expectToken(TOKEN_CLOSE_BRACE);
            } else {
                strcpy(props->names[slot], (char*)nextString(parser));
            }
            break;
        }
        case 6: {
            ObjectRecord_Props6* props = (ObjectRecord_Props6*)rec->props;
            if (slot == 15) {
                parser->expectToken(TOKEN_OPEN_BRACE);
                parser->nextToken();
                u32 n = parser->readInt();
                props->lineCount = n;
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
            ObjectRecord_Props7* props = (ObjectRecord_Props7*)rec->props;
            if (slot == 17) {
                u8 c[4];
                parser->expectToken(TOKEN_OPEN_BRACE);
                c[0] = parser->readInt();
                c[1] = parser->readInt();
                c[2] = parser->readInt();
                c[3] = parser->readInt();
                memcpy(props->color2, c, 4);
                parser->expectToken(TOKEN_CLOSE_BRACE);
            } else {
                strcpy(props->names[slot], (char*)nextString(parser));
            }
            break;
        }
        case 4: {
            ObjectRecord_Props4* props = (ObjectRecord_Props4*)rec->props;
            if (slot == 14) {
                Vec3f v;
                f32 pair[2];
                parser->expectToken(TOKEN_OPEN_BRACE);
                strcpy(props->level, (char*)nextString(parser));
                parser->nextToken();
                v.x = parser->readFloat();
                v.y = parser->readFloat();
                v.z = parser->readFloat();
                props->setStartPos(&v);
                parser->nextToken();
                props->unk88.x = parser->readFloat();
                parser->nextToken();
                pair[0] = parser->readFloat();
                pair[1] = parser->readFloat();
                props->unk88.y = pair[0];
                props->unk88.z = pair[1];
                parser->nextToken();
                v.x = parser->readFloat();
                v.y = parser->readFloat();
                v.z = parser->readFloat();
                props->unk94 = v;
                parser->nextToken();
                v.x = parser->readFloat();
                v.y = parser->readFloat();
                v.z = parser->readFloat();
                *(Vec3f*)&props->unkA4 = v;
                parser->expectToken(TOKEN_CLOSE_BRACE);
            } else {
                strcpy(props->names[slot], (char*)nextString(parser));
            }
            break;
        }
        case 5: {
            ObjectRecord_Props5* props = (ObjectRecord_Props5*)rec->props;
            if (slot == 16) {
                parser->expectToken(TOKEN_OPEN_BRACE);
                switch (parser->nextToken()) {
                    case LDB_Blink:
                        props->blinks = parser->readInt();
                        props->onTime = parser->readInt();
                        props->offTime = parser->readInt();
                        props->duration = parser->readInt();
                        parser->nextToken();
                        strcpy(props->caption, (char*)nextString(parser));
                        parser->nextToken();
                        props->delay = parser->readFloat();
                        break;
                    case LDB_Scroll:
                        props->scrolls = parser->readInt();
                        props->scrollStep = parser->readFloat();
                        props->direction = parser->readInt();
                        props->bottom = parser->readFloat();
                        props->top = parser->readFloat();
                        props->start = parser->readFloat();
                        parser->nextToken();
                        strcpy(props->caption, (char*)nextString(parser));
                        parser->nextToken();
                        props->delay = parser->readFloat();
                        break;
                    case LDB_Static:
                        parser->nextToken();
                        strcpy(props->caption, (char*)nextString(parser));
                        break;
                }
                parser->expectToken(TOKEN_CLOSE_BRACE);
            } else {
                strcpy(props->names[slot], (char*)nextString(parser));
            }
            break;
        }
        case 1:
            strcpy(rec->props->names[slot], (char*)nextString(parser));
            break;
    }
}
#else
INCLUDE_ASM("src/seg2/ldb_reader", Ldb_ReadProps);
#endif

// Reads the record's caption text (types 1..6).
void Ldb_ReadPropsName(ObjectRecord* rec, GolFileParser* parser) {
    u8* name = nextString(parser);
    switch (rec->type) {
        case 1:
            strcpy(rec->props->text, (char*)name);
            break;
        case 2:
            strcpy(rec->props->text, (char*)name);
            break;
        case 3:
            strcpy(rec->props->text, (char*)name);
            break;
        case 4:
            strcpy(rec->props->text, (char*)name);
            break;
        case 5:
            strcpy(rec->props->text, (char*)name);
            break;
        case 6:
            strcpy(rec->props->text, (char*)name);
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
            rec->props->setColor(rgba);
            break;
        case 2:
            rec->props->setColor(rgba);
            break;
        case 3:
            rec->props->setColor(rgba);
            break;
        case 4:
            rec->props->setColor(rgba);
            break;
        case 5:
            rec->props->setColor(rgba);
            break;
        case 6:
            rec->props->setColor(rgba);
            break;
    }
}

// Reads whether the record starts hidden (types 1..6).
void Ldb_ReadPropsHidden(ObjectRecord* rec, GolFileParser* parser) {
    s32 hidden = parser->readInt();
    switch (rec->type) {
        case 1:
            rec->props->setHidden(hidden);
            break;
        case 2:
            rec->props->setHidden(hidden);
            break;
        case 3:
            rec->props->setHidden(hidden);
            break;
        case 4:
            rec->props->setHidden(hidden);
            break;
        case 5:
            rec->props->setHidden(hidden);
            break;
        case 6:
            rec->props->setHidden(hidden);
            break;
    }
}

#ifdef NON_MATCHING
// Reads the record's paths: `[n] [mask]`, then per unmasked path its anchoring (Relative or
// Absolute), flags until its closure (Unk42, then Closed or Open), its type (PathType0, Polyline,
// Spline with a tension, PathType3) and `[nodes]` flag and position each.
void Ldb_ReadPaths(GolFileParser* parser, ObjectRecord* rec) {  // differs: the closure loop and type switch lay out differently, one instruction short
    LdbMask bits;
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
    initMask(&bits, &mask);
    for (u32 i = 0; i < count; i++) {
        if (isSkipped(&bits)) {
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
            switch (parser->nextToken()) {
                case LDB_Unk42:
                    path->unk1C = 1;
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
        switch (parser->nextToken()) {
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
            path->setNodeFlag(j, parser->readInt());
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
#else
INCLUDE_ASM("src/seg2/ldb_reader", Ldb_ReadPaths);
#endif

// Reads the record's spheres: `[n] [mask]`, then per unmasked sphere its anchoring (Relative or
// Absolute), radius and position.
void Ldb_ReadSpheres(GolFileParser* parser, ObjectRecord* rec) {
    LdbMask bits;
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
    initMask(&bits, &mask);
    for (u32 i = 0; i < count; i++) {
        if (isSkipped(&bits)) {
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
    LdbMask bits;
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
    initMask(&bits, &mask);
    for (u32 i = 0; i < count; i++) {
        if (isSkipped(&bits)) {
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

#ifdef NON_MATCHING
// The values block (`[n] [mask]`, an int per unmasked value; Ldb_ReadValues, inlined).
static inline void readValues(GolFileParser* parser, ObjectRecord* rec) {
    LdbMask bits;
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
    initMask(&bits, &mask);
    for (u32 i = 0; i < count; i++) {
        if (isSkipped(&bits)) {
            continue;
        }
        rec->getValues()[i] = parser->readInt();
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
void Ldb_ReadObject(ObjectDescDb* db, LevelDb* section, GolFileParser* parser, s32* count) {  // differs: case order and registers, one instruction short; the axis counter is reached through gWorldCollision
    Vec3f a;
    Vec3f b;
    Vec3f c;
    char name[8];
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
                    u8* s = nextString(parser);
                    rec->setName((char*)s);
                    Name8_Copy(name, (char*)s);
                    rec->desc = db->find(name);
                    rec->desc->mark();
                    break;
                }
                case LDB_Position:
                    a.x = parser->readFloat();
                    a.y = parser->readFloat();
                    a.z = parser->readFloat();
                    rec->setPos(&a);
                    break;
                case LDB_UpVector:
                    a.x = parser->readFloat();
                    a.y = parser->readFloat();
                    a.z = parser->readFloat();
                    sObjectAxisDepth++;
                    rec->setUp(&a);
                    sObjectAxisDepth--;
                    break;
                case LDB_Direction:
                    a.x = parser->readFloat();
                    a.y = parser->readFloat();
                    a.z = parser->readFloat();
                    sObjectAxisDepth++;
                    rec->setDir(&a);
                    sObjectAxisDepth--;
                    break;
                case LDB_Placement:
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
                case LDB_Script:
                    Name8_Copy(name, (char*)nextString(parser));
                    rec->setScript(name);
                    break;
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
                    readValues(parser, rec);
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
                case LDB_Caption:
                    Ldb_ReadProps(16, rec, parser);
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
            }
        }
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}
#else
INCLUDE_ASM("src/seg2/ldb_reader", Ldb_ReadObject);
#endif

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
// Ldb_ReadColors, inlined.
static inline void readColors(GolFileParser* parser) {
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
        *(ColorRGBA*)&reg->pad8C5[i * 4] = c;
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

// Ldb_ReadPlacement, inlined.
static inline void readPlacement(GolFileParser* parser, LevelDb* section) {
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

// Ldb_SkipRecords, inlined.
static inline void skipRecords(GolFileParser* parser) {
    parser->expectToken(TOKEN_OPEN_BRACKET);
    parser->readInt();
    s32 n = parser->intValue;
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    while (--n != -1) {
        parser->expectToken(TOKEN_OPEN_BRACE);
        u32 token;
        while ((token = parser->nextToken()) != TOKEN_CLOSE_BRACE) {
            if (token >= LDB_Unk2E && token < LDB_Unk32) {
                continue;
            }
            if (token == LDB_Unk32) {
                parser->nextToken();
                parser->readInt();
                continue;
            }
            parser->parseError(0);
        }
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

// Reads a `.LDB` level database into `section`: the UI colours and commands, the camera
// placement, the level's names (SourceFile..TextureFile), records it skips (SkippedRecords) and
// the object list (Objects, which ends the file). With `link`, links the object descriptions;
// then hands each new record to the section (createObject, with `a3`).
void Ldb_Read(const char* path, LevelDb* section, s32 link, s32 a3) {  // differs: case layout and registers, 3 instructions short
    s32 done = FALSE;
    s32 objects = 0;
    GolBinParser parser;
    GolFileParser* p = &parser;
    ObjectDescDb* db = gObjectDescDb;
    u32 first = gObjectRecordList->count;
    parser.selectDriver(path);
    while (!done) {
        switch (parser.nextToken()) {
            case LDB_Colors:
                readColors(p);
                break;
            case LDB_Commands:
                Ldb_ReadCommand(p);
                break;
            case LDB_Camera:
                readPlacement(p, section);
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
                skipRecords(p);
                break;
            case LDB_Objects:
                Ldb_ReadObject(db, section, p, &objects);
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
    ObjectRecordList* list = gObjectRecordList;
    u32 end = list->count;
    for (u32 i = first; i < end; i++) {
        section->createObject(list->items[i], a3);
    }
}
#else
INCLUDE_ASM("src/seg2/ldb_reader", Ldb_Read);
#endif

INCLUDE_RODATA("src/seg2/ldb_reader", D_800B26A0);

#ifdef NON_MATCHING
// Reads the UI's colours: `[n] {` red, green, blue each (alpha 0).
void Ldb_ReadColors(GolFileParser* parser) {  // differs: the colour copy and loop layout, 4 instructions short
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
        *(ColorRGBA*)&reg->pad8C5[i * 4] = c;
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}
#else
INCLUDE_ASM("src/seg2/ldb_reader", Ldb_ReadColors);
#endif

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

// Reads the record's values: `[n] [mask]`, an int per unmasked value.
void Ldb_ReadValues(GolFileParser* parser, ObjectRecord* rec) {
    LdbMask bits;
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
    initMask(&bits, &mask);
    for (u32 i = 0; i < count; i++) {
        if (isSkipped(&bits)) {
            continue;
        }
        rec->getValues()[i] = parser->readInt();
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

#ifdef NON_MATCHING
// Skips `[n]` records: keywords Unk2E..Unk31 alone, Unk32 with a token and an int, until `}`.
void Ldb_SkipRecords(GolFileParser* parser) {  // differs: the token tests are laid out differently, 3 instructions short
    parser->expectToken(TOKEN_OPEN_BRACKET);
    parser->readInt();
    s32 n = parser->intValue;
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    while (--n != -1) {
        parser->expectToken(TOKEN_OPEN_BRACE);
        u32 token;
        while ((token = parser->nextToken()) != TOKEN_CLOSE_BRACE) {
            if (token >= LDB_Unk2E && token < LDB_Unk32) {
                continue;
            }
            if (token == LDB_Unk32) {
                parser->nextToken();
                parser->readInt();
                continue;
            }
            parser->parseError(0);
        }
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}
#else
INCLUDE_ASM("src/seg2/ldb_reader", Ldb_SkipRecords);
#endif
