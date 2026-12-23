/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sTimer_util_rakuraku_done[];
void DWCUtilRakuRakuDone_StartFadeOut();
s32 DWCUtil_SetState();

void DWCUtilRakuRakuDone_CheckTimer(void) {
    s32 t0 = (*(u8 *)sTimer_util_rakuraku_done + 0x1);
    *(u8 *)sTimer_util_rakuraku_done = t0;
    if ((u32)*(u8 *)sTimer_util_rakuraku_done >= (u32)0x78) {
        DWCUtil_SetState((u32)DWCUtilRakuRakuDone_StartFadeOut, t0);
    }
}

#pragma thumb reset
