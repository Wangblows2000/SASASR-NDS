// cc: 2.0/sp2p3 (prebuilt-library cluster; does not match dsi/1.1, docs/research/0003)
/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void DWCUtilMoveWait_OnMultibootEvent();
s32 DWCUtilChildSender_Start();
extern u8 sResult_util_move_wait[];
s32 DWCUtilMoveWait_LoadGraphics();
s32 DWCUtil_DrawMessage();
s32 DWCUtilIcon_Create();
s32 DWCUtilSound_PlaySe();
void DWCUtilMoveWait_StartFadeIn();
s32 DWCUtil_SetState();

void DWCUtilMoveWait_Init(void) {
    DWCUtilChildSender_Start((u32)DWCUtilMoveWait_OnMultibootEvent);
    *(u8 *)sResult_util_move_wait = 0;
    DWCUtilMoveWait_LoadGraphics(sResult_util_move_wait, 0);
    DWCUtil_DrawMessage(0x1c);
    DWCUtilIcon_Create(0);
    DWCUtilSound_PlaySe(0xb);
    DWCUtil_SetState((u32)DWCUtilMoveWait_StartFadeIn);
}

#pragma thumb reset
