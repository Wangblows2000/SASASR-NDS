/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_WakeupThread();

void NetLink_SetFreeRunning(s32 p0, s32 p1) {
    if (*(u8 *)((u8 *)p0 + 0x318a) != (s32)p1) {
        *(u8 *)((u8 *)p0 + 0x318a) = p1;
        if ((s32)p1 != 0) {
            OS_WakeupThread(((u8 *)p0 + 0x3178), p1);
        }
    }
}

#pragma thumb reset
