/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sGoNext_util_rakuraku_push2[];
s32 DWCUtilRakuRakuPush2_LoadGraphics();
s32 DWCUtilHeadline_ShowConnectionSettings();
s32 DWCUtil_DrawMessage();
s32 DWCUtilIcon_Create();
void DWCUtilRakuRakuPush2_StartFadeIn();
s32 DWCUtil_SetState();

void DWCUtilRakuRakuPush2_Init(void) {
    *(u8 *)sGoNext_util_rakuraku_push2 = 0;
    DWCUtilRakuRakuPush2_LoadGraphics(sGoNext_util_rakuraku_push2, 0);
    DWCUtilHeadline_ShowConnectionSettings();
    DWCUtil_DrawMessage(0x2a);
    DWCUtilIcon_Create(2);
    DWCUtil_SetState((u32)DWCUtilRakuRakuPush2_StartFadeIn);
}

#pragma thumb reset
