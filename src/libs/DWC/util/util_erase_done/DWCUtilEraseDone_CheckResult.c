/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilButtonBar_GetPressed();
s32 DWCUtilSound_PlaySe();
void DWCUtilEraseDone_BeginClose();
s32 DWCUtil_SetState();

void DWCUtilEraseDone_CheckResult(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 == 0) {
        DWCUtilSound_PlaySe(6);
        DWCUtil_SetState((u32)DWCUtilEraseDone_BeginClose);
    }
}

#pragma thumb reset
