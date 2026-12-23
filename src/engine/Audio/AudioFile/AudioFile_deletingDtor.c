/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 _ZdlPv();

s32 AudioFile_deletingDtor(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x1c) != 0) {
        *(u32 *)((u8 *)p0 + 0x1c) = 0;
    }
    _ZdlPv(p0);
    return (s32)p0;
}

#pragma thumb reset
