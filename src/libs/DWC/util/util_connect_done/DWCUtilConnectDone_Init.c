/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sTimer_util_connect_done[];
s32 DWCUtilConnectDone_LoadGraphics();
s32 DWCUtil_DrawMessage();
void DWCUtilConnectDone_StartFadeIn();
s32 DWCUtil_SetState();

void DWCUtilConnectDone_Init(void) {
    *(u8 *)sTimer_util_connect_done = 0;
    DWCUtilConnectDone_LoadGraphics(sTimer_util_connect_done, 0);
    DWCUtil_DrawMessage(0x2d);
    DWCUtil_SetState((u32)DWCUtilConnectDone_StartFadeIn);
}

#pragma thumb reset
