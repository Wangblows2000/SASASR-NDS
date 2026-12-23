/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_SpinWait();

void OS_SpinWaitSysCycles(s32 p0) {
    if ((u32)((s32)p0 << 1) > (u32)0x10) {
        OS_SpinWait((((s32)p0 << 1) - 0x10));
    }
}

#pragma thumb reset
