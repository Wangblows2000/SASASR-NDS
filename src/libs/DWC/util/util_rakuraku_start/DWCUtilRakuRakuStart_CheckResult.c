/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilButtonBar_GetPressed();
s32 DWCUtilSound_StopSe();
s32 DWCUtilSound_PlaySe();
void DWCUtilRakuRakuStart_BeginClose();
s32 DWCUtil_SetState();

void DWCUtilRakuRakuStart_CheckResult(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 == 0) {
        DWCUtilSound_StopSe();
        DWCUtilSound_PlaySe(7);
        DWCUtil_SetState((u32)DWCUtilRakuRakuStart_BeginClose);
    }
}

#pragma thumb reset
