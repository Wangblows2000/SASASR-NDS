/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sExitCallback_os_terminate_proc[];
s32 OSi_TerminateCore();

void OS_Terminate(void) {
    s32 t0 = *(u32 *)sExitCallback_os_terminate_proc;
    if (t0 != 0) {
        *(u32 *)sExitCallback_os_terminate_proc = 0;
        ((s32 (*)())t0)(*(u32 *)((u8 *)sExitCallback_os_terminate_proc + 0x4), 0, t0);
    }
    OSi_TerminateCore();
}

#pragma thumb reset
