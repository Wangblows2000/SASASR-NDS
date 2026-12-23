/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SOCLi_GetSizeCommandPipe();
s32 OS_InitMessageQueue();
s32 OS_InitMutex();
void SOCLi_CommandPacketHandler();
s32 OS_CreateThread();
s32 OS_WakeupThreadDirect();

s32 SOCLi_InitCommandPipe(s32 p0, s32 p1, u8 *p2) {
    s32 t0 = SOCLi_GetSizeCommandPipe(p2);
    OS_InitMessageQueue(p1, p0, *(u8 *)((u8 *)p2 + 0x3));
    OS_InitMutex(((u8 *)p1 + 0xe0));
    OS_CreateThread(((u8 *)p1 + 0x20), (u32)SOCLi_CommandPacketHandler, p1, ((s32)p0 + t0), *(u16 *)p2, *(u8 *)((u8 *)p2 + 0x2));
    OS_WakeupThreadDirect(((u8 *)p1 + 0x20));
    return ((s32)p0 + t0);
}

#pragma thumb reset
