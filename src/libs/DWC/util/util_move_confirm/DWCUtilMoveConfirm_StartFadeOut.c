/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilMessageBox_IsOpen();
extern u8 sWork_util_move_confirm[];
s32 DWCUtilFade_Start();
void DWCUtilMoveConfirm_WaitFadeOut();
s32 DWCUtil_SetState();

void DWCUtilMoveConfirm_StartFadeOut(void) {
    s32 t0 = DWCUtilMessageBox_IsOpen();
    if (t0 == 0) {
        if (*(u8 *)((u8 *)sWork_util_move_confirm + 0x1) == 0) {
            DWCUtilFade_Start(3, 1, 1, 8);
        }
        DWCUtilFade_Start(3, 0, 0x15, 8);
        DWCUtil_SetState((u32)DWCUtilMoveConfirm_WaitFadeOut);
    }
}

#pragma thumb reset
