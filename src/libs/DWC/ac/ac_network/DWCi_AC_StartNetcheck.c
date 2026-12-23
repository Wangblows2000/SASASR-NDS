/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_AC_GetMemory();
s32 DWC_Netcheck_Create();
s32 DWCi_AC_SetError();

s32 DWCi_AC_StartNetcheck(void) {
    DWCi_AC_GetMemory(8);
    s32 t0 = DWC_Netcheck_Create();
    if (t0 != 0) {
        DWCi_AC_SetError(3);
        return 0x11;
    }
    return 0xe;
}

#pragma thumb reset
