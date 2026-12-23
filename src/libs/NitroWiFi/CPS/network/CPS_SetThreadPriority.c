/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 helper_threads_priority[];
extern u8 tcpip_thread[];
s32 OS_SetThreadPriority();
extern u8 scavenger_thread[];

void CPS_SetThreadPriority(s32 p0) {
    *(u32 *)helper_threads_priority = p0;
    OS_SetThreadPriority(tcpip_thread, p0);
    OS_SetThreadPriority(scavenger_thread, p0);
}

#pragma thumb reset
