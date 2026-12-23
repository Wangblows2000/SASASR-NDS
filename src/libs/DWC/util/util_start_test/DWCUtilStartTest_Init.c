#include <nitro/types.h>

#pragma thumb on

void DWCUtilApScan_Free(void);
void DWCUtil_GetSceneArgs(u32 *a, u32 *b);
void DWCUtilStartTest_LoadGraphics(void);
void DWCUtil_DrawTopMessage(s32 a, s32 b, s32 c);
void DWCUtilHeadline_ShowConnectionSettings(void);
void DWCUtilConfig_Save(void);
void DWCUtil_SetState(u32 fn);
void DWCUtilStartTest_StartFadeIn(void);

void DWCUtilStartTest_Init(void) {
    u32 v;
    DWCUtilApScan_Free();
    DWCUtil_GetSceneArgs(NULL, &v);
    DWCUtilStartTest_LoadGraphics();
    DWCUtil_DrawTopMessage(0x31, -1, 0);
    if (v != 2) {
        DWCUtilHeadline_ShowConnectionSettings();
    }
    if (v == 1) {
        DWCUtilConfig_Save();
    }
    DWCUtil_SetState((u32)DWCUtilStartTest_StartFadeIn);
}

#pragma thumb reset
