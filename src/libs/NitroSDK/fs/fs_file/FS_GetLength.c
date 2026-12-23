/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FS_GetFileLength();

void FS_GetLength(void) {
    FS_GetFileLength();
}

#pragma thumb reset
