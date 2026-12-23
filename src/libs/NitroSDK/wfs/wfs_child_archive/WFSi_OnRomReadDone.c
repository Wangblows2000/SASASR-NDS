/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FS_NotifyArchiveAsyncEnd();

void WFSi_OnRomReadDone(s32 p0, s32 p1, u8 *p2) {
    s32 v0 = 5;
    if ((s32)p1 != 0) {
        *(u32 *)((u8 *)p2 + 0x2c) = (*(u32 *)((u8 *)p2 + 0x2c) + *(u32 *)((u8 *)p2 + 0x38));
        v0 = 0;
    }
    FS_NotifyArchiveAsyncEnd(*(u32 *)((u8 *)p2 + 0x8), v0, p2);
}

#pragma thumb reset
