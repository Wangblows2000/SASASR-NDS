/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FS_SetCurrentDirectory();

void FS_ChangeDir(void) {
    FS_SetCurrentDirectory();
}

#pragma thumb reset
