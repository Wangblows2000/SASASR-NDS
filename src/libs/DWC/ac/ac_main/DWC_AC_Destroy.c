#include <nitro/types.h>

#pragma thumb on

u8 DWCi_AC_GetState(void);
void DWCi_AC_FreeAllMemory(void);
BOOL DWCi_AC_CleanupStep(u8 *state);
void DWCi_AC_SetState(u32 st);

BOOL DWC_AC_Destroy(void) {
    u8 st = DWCi_AC_GetState();
    u8 cur = *(volatile u8 *)&st;
    if (cur == 0 || cur == 0x12) {
        DWCi_AC_FreeAllMemory();
        return TRUE;
    }
    DWCi_AC_CleanupStep(&st);
    DWCi_AC_SetState(st);
    return FALSE;
}

#pragma thumb reset
