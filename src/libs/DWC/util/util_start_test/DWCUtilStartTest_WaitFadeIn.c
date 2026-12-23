#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 v[3]; } UnkStruct_020fdd18;
extern const UnkStruct_020fdd18 kMessageIds_util_start_test;
s32 DWCUtilFade_IsActive(s32 a);
void DWCUtil_GetSceneArgs(u32 *a, u32 *b);
void DWCUtilMessageBox_Open(u32 a, s32 b, s32 c, s32 d, s32 e);
void DWCUtil_SetState(u32 fn);
void DWCUtilStartTest_Main(void);

void DWCUtilStartTest_WaitFadeIn(void) {
    UnkStruct_020fdd18 tab = kMessageIds_util_start_test;
    u32 v;
    if (DWCUtilFade_IsActive(1) == 0 && DWCUtilFade_IsActive(0) == 0) {
        DWCUtil_GetSceneArgs(NULL, &v);
        DWCUtilMessageBox_Open(tab.v[v], 1, 1, -1, 0);
        DWCUtil_SetState((u32)DWCUtilStartTest_Main);
    }
}

#pragma thumb reset
