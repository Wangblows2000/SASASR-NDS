/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilButtonBar_GetPressed();
s32 DWCUtilButtonBar_EnableInput();
void DWCUtilRakuRakuStart_Main();
s32 DWCUtil_SetState();

void DWCUtilRakuRakuStart_WaitButtonsOpen(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 != -2) {
        DWCUtilButtonBar_EnableInput(t0, -2);
        DWCUtil_SetState((u32)DWCUtilRakuRakuStart_Main);
    }
}

#pragma thumb reset
