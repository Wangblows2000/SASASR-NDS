/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FS_GetArchiveOffset();
s32 MI_CpuCopy8();

s32 FSi_WriteMemCallback(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = FS_GetArchiveOffset(p0, p2);
    MI_CpuCopy8(p1, t0, p3);
    return 0;
}

#pragma thumb reset
