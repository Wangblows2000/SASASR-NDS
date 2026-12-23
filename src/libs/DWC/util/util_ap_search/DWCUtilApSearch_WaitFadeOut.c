#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
} UnkStruct_02120328;

typedef struct {
    u8 pad0[0xf4];
    u8 ff4;
} UnkStruct_0208897c;

extern UnkStruct_02120328 sState_util_ap_search;
BOOL DWCUtilFade_IsActive(s32 a);
BOOL DWCUtilButtonBar_IsClosed(void);
BOOL DWCUtilApScan_Stop(void);
void DWCUtilIcon_Destroy(void);
void DWCUtilText_DestroyBgCanvasOfScreen(s32 a);
void DWCUtil_ClearTopMessage(void);
void DWCUtilGx_HidePlanes(s32 a, s32 b);
void DWCUtilApScan_Free(void);
UnkStruct_0208897c *DWCUtilConfig_GetEdited(void);
void DWCUtilConfig_BeginEdit(u8 a);
void DWCUtil_SetTransition(s32 a, s32 b);
void DWCUtil_SetSceneArgs(s32 a, s32 b);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilSelectMethod_Init(void);
void DWCUtilApList_Init(void);

void DWCUtilApSearch_WaitFadeOut(void) {
    if (DWCUtilFade_IsActive(1)) {
        return;
    }
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    if (!DWCUtilButtonBar_IsClosed()) {
        return;
    }
    while (!DWCUtilApScan_Stop()) {
    }
    DWCUtilIcon_Destroy();
    DWCUtilText_DestroyBgCanvasOfScreen(0);
    DWCUtil_ClearTopMessage();
    DWCUtilGx_HidePlanes(1, 1);
    DWCUtilGx_HidePlanes(0, 0x15);
    if (sState_util_ap_search.f0 != 1) {
        DWCUtilApScan_Free();
        DWCUtilConfig_BeginEdit(DWCUtilConfig_GetEdited()->ff4);
        DWCUtil_SetTransition(2, 1);
        DWCUtil_SetState(DWCUtilSelectMethod_Init);
        return;
    }
    DWCUtil_SetTransition(0, 1);
    DWCUtil_SetSceneArgs(0, 0);
    DWCUtil_SetState(DWCUtilApList_Init);
}

#pragma thumb reset
