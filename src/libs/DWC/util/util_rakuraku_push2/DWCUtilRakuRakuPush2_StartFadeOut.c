/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilFade_IsActive();
s32 DWCUtilButtonBar_Close();
extern u8 sGoNext_util_rakuraku_push2[];
s32 DWCUtilFade_Start();
void DWCUtilRakuRakuPush2_WaitFadeOut();
s32 DWCUtil_SetState();

void DWCUtilRakuRakuPush2_StartFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        DWCUtilButtonBar_Close();
        if (*(u8 *)sGoNext_util_rakuraku_push2 == 0) {
            DWCUtilFade_Start(3, 1, 1, 8);
        }
        DWCUtilFade_Start(3, 0, 0x15, 8);
        DWCUtil_SetState((u32)DWCUtilRakuRakuPush2_WaitFadeOut);
    }
}

#pragma thumb reset
