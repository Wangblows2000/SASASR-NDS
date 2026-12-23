/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_SendMessage();
s32 OS_JoinThread();
s32 FS_CloseFile();
s32 MI_ReadCache();

void WFSi_RomCacheHook(s32 p0, u8 *p1) {
    if ((s32)p1 == 0) {
        OS_SendMessage(((u8 *)p0 + 0x20d4), 0, 1);
        OS_JoinThread(((u8 *)p0 + 0x20f8));
        FS_CloseFile(((u8 *)p0 + 0x10));
        return;
    }
    s32 t0 = MI_ReadCache(((u8 *)p0 + 0x58), *(u32 *)((u8 *)p1 + 0x8), *(u32 *)p1, *(u32 *)((u8 *)p1 + 0x4));
    if (t0 == 0) {
        *(u32 *)((u8 *)p1 + 0x8) = 0;
        OS_SendMessage(((u8 *)p0 + 0x20d4), 1, 0);
    }
}

#pragma thumb reset
