/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 wfailed[];
s32 OS_YieldThread();
s32 OS_Sleep();

void OS_YieldThread__(void) {
    s32 t0 = *(u32 *)((u8 *)wfailed + 0x24);
    if (t0 == 0) {
        OS_YieldThread(t0);
        return;
    }
    OS_Sleep();
}

#pragma thumb reset
