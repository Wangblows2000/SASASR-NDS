/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilFade_IsActive();
s32 DWCUtilButtonBar_Close();
extern u8 sWork_util_move_failed[];
s32 DWCUtilFade_Start();
void DWCUtilMoveFailed_WaitFadeOut();
s32 DWCUtil_SetState();

void DWCUtilMoveFailed_StartFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        DWCUtilButtonBar_Close();
        if (*(u8 *)((u8 *)sWork_util_move_failed + 0x1) == 0) {
            DWCUtilFade_Start(3, 1, 1, 8);
        }
        DWCUtilFade_Start(3, 0, 0x15, 8);
        DWCUtil_SetState((u32)DWCUtilMoveFailed_WaitFadeOut);
    }
}

#pragma thumb reset
