/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilFade_IsActive();
extern u8 sState_util_ap_list[];
s32 DWCUtilButtonBar_Close();
s32 DWCUtilButtonBar_DisableInput();
s32 DWCUtilFade_Start();
void DWCUtilApList_WaitFadeOut();
s32 DWCUtil_SetState();

void DWCUtilApList_StartFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = *(u8 *)(*(u32 *)((u8 *)sState_util_ap_list + 0x4) + 0x54);
        if (t1 != 0) {
            DWCUtilButtonBar_Close(t1);
        } else {
            DWCUtilButtonBar_DisableInput();
        }
        DWCUtilFade_Start(3, 1, 1, 8);
        DWCUtilFade_Start(3, 0, 0x1d, 8);
        DWCUtil_SetState((u32)DWCUtilApList_WaitFadeOut);
    }
}

#pragma thumb reset
