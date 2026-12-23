/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sTimer_util_move_cancelled[];
s32 DWCUtilMoveCancelled_LoadGraphics();
s32 DWCUtil_DrawMessage();
void DWCUtilMoveCancelled_StartFadeIn();
s32 DWCUtil_SetState();

void DWCUtilMoveCancelled_Init(void) {
    *(u8 *)sTimer_util_move_cancelled = 0;
    DWCUtilMoveCancelled_LoadGraphics(sTimer_util_move_cancelled, 0);
    DWCUtil_DrawMessage(0x21);
    DWCUtil_SetState((u32)DWCUtilMoveCancelled_StartFadeIn);
}

#pragma thumb reset
