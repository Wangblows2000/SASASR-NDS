/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 OSi_SystemCallbackInSwitchThread[];
s32 OSi_ExitThread();
s32 OS_InitContext();
s32 OS_LoadContext();

void OSi_ExitThread_ArgSpecified(u8 *p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)OSi_SystemCallbackInSwitchThread + 0x14);
    if (t0 != 0) {
        OS_InitContext(p0, (u32)OSi_ExitThread, t0);
        s32 t1 = *(u32 *)p0;
        *(u32 *)p0 = (0x80 | *(u32 *)p0);
        *(u32 *)((u8 *)p0 + 0x64) = 1;
        *(u32 *)((u8 *)p0 + 0x4) = p1;
        OS_LoadContext(p0, t1);
        return;
    }
    OSi_ExitThread(p1);
}

#pragma thumb reset
