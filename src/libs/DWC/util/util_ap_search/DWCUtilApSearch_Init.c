#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
} UnkStruct_02120328;

extern UnkStruct_02120328 sState_util_ap_search;
void DWCUtilApSearch_LoadGraphics(void);
void DWCUtil_DrawTopMessage(s32 a, s32 b, s32 c);
void DWCUtilHeadline_ShowConnectionSettings(void);
void DWCUtil_ShowStepBar(s32 a);
void DWCUtil_DrawMessage(s32 a);
void DWCUtilIcon_Create(s32 a);
void DWCUtilApScan_Alloc(void);
void DWCUtilApScan_Start(void);
void DWCUtilSound_PlaySe(s32 a);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilApSearch_StartFadeIn(void);

void DWCUtilApSearch_Init(void) {
    sState_util_ap_search.f2 = 0;
    sState_util_ap_search.f0 = 0;
    DWCUtilApSearch_LoadGraphics();
    DWCUtil_DrawTopMessage(0x33, -1, 0);
    DWCUtilHeadline_ShowConnectionSettings();
    DWCUtil_ShowStepBar(2);
    DWCUtil_DrawMessage(0x33);
    DWCUtilIcon_Create(0);
    DWCUtilApScan_Alloc();
    DWCUtilApScan_Start();
    DWCUtilSound_PlaySe(0xa);
    DWCUtil_SetState(DWCUtilApSearch_StartFadeIn);
}

#pragma thumb reset
