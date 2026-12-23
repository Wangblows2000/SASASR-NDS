/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FS_IsArchiveTableLoaded(u8 *p0) {
    if ((4 & *(u32 *)((u8 *)p0 + 0x14)) != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
