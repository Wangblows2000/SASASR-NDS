/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FS_GetArchiveName(s32 p0) {
    s32 v0 = (s32)p0;
    if (*(s8 *)((u8 *)p0 + 3) != 0) {
        v0 = *(u32 *)v0;
    }
    return v0;
}

#pragma thumb reset
