/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_WakeupThread();

void NetLink_WakeThread(s32 p0) {
    if (*(u8 *)((u8 *)p0 + 0x3189) != 0) {
        s32 t0 = *(u8 *)((u8 *)p0 + 0x318a);
        if (t0 == 0) {
            OS_WakeupThread(((u8 *)p0 + 0x3178), t0);
        }
    }
}

#pragma thumb reset
