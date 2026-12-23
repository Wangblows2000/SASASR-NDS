/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilButtonBar_DisableInput();
extern u8 sWork_util_aoss[];
s32 DWCUtilTask_Delete();
s32 DWCUtilFade_StartTimer();
void DWCUtilAoss_StartFadeOut();
s32 DWCUtil_SetState();

void DWCUtilAoss_BeginClose(void) {
    DWCUtilButtonBar_DisableInput();
    s32 t0 = *(u32 *)((u8 *)sWork_util_aoss + 0x4);
    if (t0 != 0) {
        DWCUtilTask_Delete(1, t0);
    }
    DWCUtilFade_StartTimer(8);
    DWCUtil_SetState((u32)DWCUtilAoss_StartFadeOut);
}

#pragma thumb reset
