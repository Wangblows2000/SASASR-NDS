/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilFade_IsActive();
extern u8 sGoNext_util_rakuraku_start[];
s32 DWCUtilButtonBar_Close();
s32 DWCUtilFade_Start();
void DWCUtilRakuRakuStart_WaitFadeOut();
s32 DWCUtil_SetState();

void DWCUtilRakuRakuStart_StartFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = *(u8 *)sGoNext_util_rakuraku_start;
        if (t1 == 0) {
            DWCUtilButtonBar_Close(t1);
        }
        if (*(u8 *)sGoNext_util_rakuraku_start == 0) {
            DWCUtilFade_Start(3, 1, 1, 8);
        }
        DWCUtilFade_Start(3, 0, 0x14, 8);
        DWCUtil_SetState((u32)DWCUtilRakuRakuStart_WaitFadeOut);
    }
}

#pragma thumb reset
