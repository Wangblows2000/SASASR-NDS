/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FS_UnmountArchive();

void FS_UnloadArchive(void) {
    FS_UnmountArchive();
}

#pragma thumb reset
