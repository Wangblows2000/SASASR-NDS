/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sBanks_util_cell[];
s32 DWCUtilFile_Unload();

void DWCUtilCell_UnloadBank(s32 p0) {
    DWCUtilFile_Unload(*(u32 *)((u8 *)sBanks_util_cell + ((s32)p0 << 2)));
    *(u32 *)((u8 *)sBanks_util_cell + ((s32)p0 << 2)) = 0;
}

#pragma thumb reset
