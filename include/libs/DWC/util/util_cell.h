#ifndef LIBS_DWC_UTIL_UTIL_CELL_H
#define LIBS_DWC_UTIL_UTIL_CELL_H

#include <nitro/types.h>
#include "base.h"

typedef struct DWCUtilCellEntry DWCUtilCellEntry;

struct DWCUtilCellEntry {
    /* 000 */ u16 oamCount;
    /* 002 */ u16 unk_2;  /* 4, 104h, bh, 10bh ... in jbMain.nce; not read here */
    /* 004 */ u32 offset;  /* from file start to oamCount records of 6 bytes (attributes 0, 1, 2) */
};

#ifdef __cplusplus
extern "C" {
#endif

extern DWCUtilCellEntry *sBanks_util_cell[];

void DWCUtilCell_LoadBank(s32 idx, const char *path);
void DWCUtilCell_UnloadBank(s32 p0);
void DWCUtilCell_CopyToOam(s32 set, s32 idx, u8 *dst);
s32 DWCUtilCell_CreateOam(s32 p0, s32 p1);
void *DWCUtilCell_CreateObj(s32 set, s32 idx, s32 a2);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_CELL_H */
