#ifndef SRC_SEG2_LDB_READER_H
#define SRC_SEG2_LDB_READER_H

#include "common.h"

extern "C" {
class LevelDb;
void Ldb_Read(const char* path, LevelDb* section, s32 a2, s32 a3);
class ObjectRecord;
class GolFileParser;
class ObjectDescDb;
void Ldb_ReadProps(s32 slot, ObjectRecord* rec, GolFileParser* parser);
void Ldb_ReadPropsName(ObjectRecord* rec, GolFileParser* parser);
void Ldb_ReadPropsColor(ObjectRecord* rec, GolFileParser* parser);
void Ldb_ReadPropsHidden(ObjectRecord* rec, GolFileParser* parser);
void Ldb_ReadPaths(GolFileParser* parser, ObjectRecord* rec);
void Ldb_ReadSpheres(GolFileParser* parser, ObjectRecord* rec);
void Ldb_ReadDataBlocks(GolFileParser* parser, ObjectRecord* rec);
s32 Ldb_ReadObject(ObjectDescDb* db, LevelDb* section, GolFileParser* parser, s32* count);
void Ldb_ReadCommand(GolFileParser* parser);
void Ldb_ReadColors(GolFileParser* parser);
void Ldb_ReadPlacement(GolFileParser* parser, LevelDb* section);
void Ldb_ReadValues(GolFileParser* parser, ObjectRecord* rec);
void Ldb_SkipRecords(ObjectDescDb* db, LevelDb* section, GolFileParser* parser);
}

#endif
