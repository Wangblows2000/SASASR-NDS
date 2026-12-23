/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilFade_IsActive();
s32 DWCUtilGx_HidePlanes();
s32 DWCUtil_SetTransition();
void DWCUtilConnectTest_Init();
s32 DWCUtil_SetState();

void DWCUtilStartTest_WaitFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(0);
    if (t0 == 0) {
        DWCUtilGx_HidePlanes(0, 0x14);
        DWCUtil_SetTransition(0, 1);
        DWCUtil_SetState((u32)DWCUtilConnectTest_Init);
    }
}

#pragma thumb reset
