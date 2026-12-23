/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sTimer_util_move_cancelled[];
void DWCUtilMoveCancelled_StartFadeOut();
s32 DWCUtil_SetState();

void DWCUtilMoveCancelled_UpdateTimer(void) {
    s32 t0 = (*(u8 *)sTimer_util_move_cancelled + 0x1);
    *(u8 *)sTimer_util_move_cancelled = t0;
    if ((u32)*(u8 *)sTimer_util_move_cancelled >= (u32)0x78) {
        DWCUtil_SetState((u32)DWCUtilMoveCancelled_StartFadeOut, t0);
    }
}

#pragma thumb reset
