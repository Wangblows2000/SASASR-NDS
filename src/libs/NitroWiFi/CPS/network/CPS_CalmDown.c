/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
extern u8 scavenger_thread[];
s32 OS_IsThreadTerminated();
extern u8 wfailed[];
s32 OS_WakeupThreadDirect();
s32 OS_RestoreInterrupts();

s32 CPS_CalmDown(void) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = OS_IsThreadTerminated(scavenger_thread);
    if (t1 == 0) {
        if (*(u32 *)((u8 *)wfailed + 0x58) == 0) {
            *(u32 *)((u8 *)wfailed + 0x58) = 1;
            OS_WakeupThreadDirect(scavenger_thread, 1);
        }
    }
    OS_RestoreInterrupts(t0);
    return t1;
}

#pragma thumb reset
