/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FS_OpenFileEx();

void FS_OpenFile(s32 p0, s32 p1) {
    FS_OpenFileEx(p0, p1, 1);
}

#pragma thumb reset
