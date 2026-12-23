#include <nitro/types.h>

#pragma thumb on

extern void *sBanks_util_cell[];
extern void *DWCUtilFile_Load(const char *path, u32 *outSize, s32 align);

void DWCUtilCell_LoadBank(s32 idx, const char *path) {
    u32 size;
    sBanks_util_cell[idx] = DWCUtilFile_Load(path, &size, 4);
}

#pragma thumb reset
