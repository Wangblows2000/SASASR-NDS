/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FS_OpenDirectory();

void FS_FindDir(s32 p0, s32 p1) {
    FS_OpenDirectory(p0, p1, 1);
}

#pragma thumb reset
