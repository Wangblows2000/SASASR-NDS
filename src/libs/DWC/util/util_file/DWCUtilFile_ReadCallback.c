/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FS_GetArchiveBase();
void DWCUtilFile_OnReadDone();
s32 CARDi_ReadRom();

s32 DWCUtilFile_ReadCallback(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = FS_GetArchiveBase();
    CARDi_ReadRom(-1, ((s32)p2 + t0), p1, p3, (u32)DWCUtilFile_OnReadDone, p0, 1);
    return 0x100;
}

#pragma thumb reset
