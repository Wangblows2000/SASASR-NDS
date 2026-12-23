/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilFade_Start();
s32 DWCUtilGx_ShowPlanes();
extern u8 sWork_util_move_failed[];
void DWCUtilMoveFailed_WaitFadeIn();
s32 DWCUtil_SetState();

void DWCUtilMoveFailed_StartFadeIn(void) {
    DWCUtilFade_Start(2, 0, 0x15, 8);
    DWCUtilGx_ShowPlanes(0, 0x15);
    if (*(u8 *)sWork_util_move_failed != 0) {
        DWCUtilFade_Start(2, 1, 1, 8);
        DWCUtilGx_ShowPlanes(1, 1);
    }
    DWCUtil_SetState((u32)DWCUtilMoveFailed_WaitFadeIn);
}

#pragma thumb reset
