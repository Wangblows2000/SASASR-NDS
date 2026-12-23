#include <nitro/types.h>

#pragma thumb on

extern void *gDWCUtilMessages;
BOOL DWCUtilFade_IsActive(s32 a);
void DWCUtilTask_SetEnabled(s32 a, s32 b);
void DWCUtilCell_UnloadBank(s32 a);
void DWCUtilHeadline_Shutdown(void);
void DWCUtilCursor_Shutdown(void);
void DWCUtilMessage_Unload(void *p);
void DWCUtilMessage_Shutdown(void);
void DWCUtilConfig_Destroy(void);
void DWCUtil_RequestExit(void);

void DWCUtilExit_WaitFadeOut(void) {
    if (DWCUtilFade_IsActive(1)) {
        return;
    }
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    DWCUtilTask_SetEnabled(0, 0);
    DWCUtilTask_SetEnabled(1, 0);
    DWCUtilCell_UnloadBank(1);
    DWCUtilCell_UnloadBank(0);
    DWCUtilHeadline_Shutdown();
    DWCUtilCursor_Shutdown();
    DWCUtilMessage_Unload(gDWCUtilMessages);
    DWCUtilMessage_Shutdown();
    DWCUtilConfig_Destroy();
    DWCUtil_RequestExit();
}

#pragma thumb reset
