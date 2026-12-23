#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 f0;
    u16 f2;
} UnkStruct_021202ec;

extern UnkStruct_021202ec sWork_util_aoss;
void DWCUtilAoss_LoadGraphics(void);
void DWCUtilHeadline_ShowConnectionSettings(void);
void DWCUtil_DrawTopMessage(s32 a, s32 b, s32 c);
void DWCUtil_ShowStepBar(s32 a);
void DWCUtil_DrawMessage(s32 a);
void DWCUtilIcon_Create(s32 a);
void DWCUtilAossClient_Start(void);
void DWCUtilSound_PlaySe(s32 a);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilAoss_StartFadeIn(void);

void DWCUtilAoss_Init(void) {
    sWork_util_aoss.f2 = 0;
    DWCUtilAoss_LoadGraphics();
    DWCUtilHeadline_ShowConnectionSettings();
    DWCUtil_DrawTopMessage(0x36, -1, 0);
    DWCUtil_ShowStepBar(2);
    DWCUtil_DrawMessage(0x22);
    DWCUtilIcon_Create(0);
    DWCUtilAossClient_Start();
    DWCUtilSound_PlaySe(0xb);
    DWCUtil_SetState(DWCUtilAoss_StartFadeIn);
}

#pragma thumb reset
