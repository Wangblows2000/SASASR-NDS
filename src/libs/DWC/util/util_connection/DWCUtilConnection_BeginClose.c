/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sState_util_connection[];
s32 DWCUtilStepBar_Close();
s32 DWCUtilButtonBar_DisableInput();
s32 DWCUtilFade_StartTimer();
void DWCUtilConnection_StartFadeOut();
s32 DWCUtil_SetState();

void DWCUtilConnection_BeginClose(void) {
    s32 t0 = *(u8 *)((u8 *)*(u32 *)((u8 *)sState_util_connection + 0x4) + 0x1d);
    if (t0 == 2) {
        DWCUtilStepBar_Close(t0);
    }
    DWCUtilButtonBar_DisableInput();
    DWCUtilFade_StartTimer(8);
    DWCUtil_SetState((u32)DWCUtilConnection_StartFadeOut);
}

#pragma thumb reset
