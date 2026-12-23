/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_AC_GetMemory();
s32 DWCi_AC_CleanupStep();

s32 DWCi_AC_ProcessError(void) {
    s32 t0 = DWCi_AC_GetMemory(1);
    s32 t1 = DWCi_AC_CleanupStep((t0 + 0xa));
    if (t1 == 1) {
        return 0x12;
    }
    return 0x11;
}

#pragma thumb reset
