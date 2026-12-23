/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FS_NotifyArchiveAsyncEnd();

void DWCUtilFile_OnReadDone(s32 p0) {
    FS_NotifyArchiveAsyncEnd(p0, 0);
}

#pragma thumb reset
