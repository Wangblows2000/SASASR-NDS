/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 pairlist[];
extern u8 OSi_ThreadInfo[];
s32 OS_GetThreadPriority();
s32 OS_SetThreadPriority();

s32 enter_computebound(void) {
    if ((u32)*(u32 *)((u8 *)pairlist + 0x4) < (u32)0x20) {
        s32 t0 = *(u32 *)((u8 *)OSi_ThreadInfo + 0x4);
        s32 t1 = OS_GetThreadPriority(*(u32 *)((u8 *)OSi_ThreadInfo + 0x4));
        OS_SetThreadPriority(t0, *(u32 *)((u8 *)pairlist + 0x4));
        return t1;
    }
    return -1;
}

#pragma thumb reset
