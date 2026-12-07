#include "common.h"

INCLUDE_RODATA("src/seg2/ldb_reader", D_800B22F0);

INCLUDE_ASM("src/seg2/ldb_reader", Ldb_ReadProps);

INCLUDE_ASM("src/seg2/ldb_reader", Ldb_ReadPropsName);

INCLUDE_ASM("src/seg2/ldb_reader", Ldb_ReadPropsColor);

INCLUDE_ASM("src/seg2/ldb_reader", Ldb_ReadPropsHidden);

INCLUDE_ASM("src/seg2/ldb_reader", Ldb_ReadPaths);

INCLUDE_ASM("src/seg2/ldb_reader", Ldb_ReadSpheres);

INCLUDE_ASM("src/seg2/ldb_reader", Ldb_ReadDataBlocks);

INCLUDE_ASM("src/seg2/ldb_reader", Ldb_ReadObject);

INCLUDE_ASM("src/seg2/ldb_reader", Ldb_ReadCommand);

INCLUDE_ASM("src/seg2/ldb_reader", Ldb_Read);

INCLUDE_RODATA("src/seg2/ldb_reader", D_800B26A0);

INCLUDE_ASM("src/seg2/ldb_reader", Ldb_ReadColors);

INCLUDE_ASM("src/seg2/ldb_reader", Ldb_ReadPlacement);

INCLUDE_ASM("src/seg2/ldb_reader", Ldb_ReadItems);

INCLUDE_ASM("src/seg2/ldb_reader", Ldb_SkipRecords);
