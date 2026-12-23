#include <nitro/types.h>

#pragma thumb on

extern u8 sGoNext_util_rakuraku_start;
void DWCUtilRakuRakuStart_LoadGraphics(void);
void DWCUtilHeadline_ShowConnectionSettings(void);
void DWCUtil_DrawTopMessage(s32 a, s32 b, s32 c);
void DWCUtil_ShowStepBar(s32 a);
void DWCUtil_DrawMessage(s32 a);
void DWCUtilIcon_Create(s32 a);
void DWCUtilSound_PlaySe(s32 a);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilRakuRakuStart_StartFadeIn(void);

void DWCUtilRakuRakuStart_Init(void) {
    sGoNext_util_rakuraku_start = 0;
    DWCUtilRakuRakuStart_LoadGraphics();
    DWCUtilHeadline_ShowConnectionSettings();
    DWCUtil_DrawTopMessage(0x37, -1, 0);
    DWCUtil_ShowStepBar(2);
    DWCUtil_DrawMessage(0x24);
    DWCUtilIcon_Create(0);
    DWCUtilSound_PlaySe(0xb);
    DWCUtil_SetState(DWCUtilRakuRakuStart_StartFadeIn);
}

#pragma thumb reset
