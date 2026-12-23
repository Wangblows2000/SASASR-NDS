/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sGoNext_util_rakuraku_push1[];
s32 DWCUtilRakuRakuPush1_LoadGraphics();
s32 DWCUtilHeadline_ShowConnectionSettings();
s32 DWCUtil_DrawMessage();
s32 DWCUtilIcon_Create();
void DWCUtilRakuRakuPush1_StartFadeIn();
s32 DWCUtil_SetState();

void DWCUtilRakuRakuPush1_Init(void) {
    *(u8 *)sGoNext_util_rakuraku_push1 = 0;
    DWCUtilRakuRakuPush1_LoadGraphics(sGoNext_util_rakuraku_push1, 0);
    DWCUtilHeadline_ShowConnectionSettings();
    DWCUtil_DrawMessage(0x25);
    DWCUtilIcon_Create(1);
    DWCUtil_SetState((u32)DWCUtilRakuRakuPush1_StartFadeIn);
}

#pragma thumb reset
