/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilButtonBar_GetPressed();
s32 DWCUtilSound_PlaySe();
void DWCUtilInfo_BeginClose();
s32 DWCUtil_SetState();

void DWCUtilInfo_CheckResult(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 == 0) {
        DWCUtilSound_PlaySe(7);
        DWCUtil_SetState((u32)DWCUtilInfo_BeginClose);
    }
}

#pragma thumb reset
