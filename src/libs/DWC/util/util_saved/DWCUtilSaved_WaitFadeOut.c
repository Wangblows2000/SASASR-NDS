/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilFade_IsActive();
s32 DWCUtil_ClearTopMessage();
s32 DWCUtilGx_HidePlanes();
s32 DWCUtil_SetTransition();
void DWCUtilConnection_Init();
s32 DWCUtil_SetState();

void DWCUtilSaved_WaitFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = DWCUtilFade_IsActive(0);
        if (t1 == 0) {
            DWCUtil_ClearTopMessage();
            DWCUtilGx_HidePlanes(1, 1);
            DWCUtilGx_HidePlanes(0, 0x14);
            DWCUtil_SetTransition(2, 1);
            DWCUtil_SetState((u32)DWCUtilConnection_Init);
        }
    }
}

#pragma thumb reset
