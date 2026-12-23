/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 OSi_ThreadInfo[];
s32 OS_SetThreadPriority();

void exit_computebound(s32 p0) {
    if ((u32)(s32)p0 < (u32)0x20) {
        OS_SetThreadPriority(*(u32 *)((u8 *)OSi_ThreadInfo + 0x4), p0);
    }
}

#pragma thumb reset
