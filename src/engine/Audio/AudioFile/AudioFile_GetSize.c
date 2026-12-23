/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 AudioFile_GetSize(u8 *p0, u8 *p1) {
    *(u32 *)p1 = *(u32 *)((u8 *)p0 + 0x28);
    if (*(u32 *)((u8 *)p0 + 0x28) == -1) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
