#include <nitro/types.h>

#pragma thumb on

extern u8 sTimer_util_connect_done;
void DWCUtil_GetSceneArgs(u32 *a, u32 *b);
s32 DWCUtil_GetStartMenu(void);
void DWCUtil_SetState(u32 fn);
void DWCUtilExit_StartFadeOut(void);
void DWCUtilConnectDone_StartFadeOut(void);

void DWCUtilConnectDone_CheckTimer(void) {
    u32 v;
    s32 r;
    sTimer_util_connect_done++;
    if (sTimer_util_connect_done >= 180) {
        DWCUtil_GetSceneArgs(NULL, &v);
        r = DWCUtil_GetStartMenu();
        if (r != 0 && r == 1 && v != 0) {
            DWCUtil_SetState((u32)DWCUtilExit_StartFadeOut);
            return;
        }
        DWCUtil_SetState((u32)DWCUtilConnectDone_StartFadeOut);
    }
}

#pragma thumb reset
