#include <nitro/types.h>
#include <w62/w62.h>

#pragma thumb on

typedef struct {
    s8 f0;
    s8 f1;
    u8 f2;
    u8 f3;
    void *f4;
} UnkStruct_020870ac;

extern UnkStruct_020870ac sWork_util_select_method;

BOOL DWCUtilFade_IsActive(s32 a);
BOOL DWCUtilButtonBar_IsClosed(void);
void DWCUtilCursor_Hide(void);
void DWCUtil_ClearTopMessage(void);
void DWCUtilFile_Unload(void *p);
void DWCUtilGx_HidePlanes(s32 a, s32 b);
void DWCUtil_SetTransition(s32 a, s32 b);
void DWCUtil_SetSceneArgs(s32 a, s32 b);
void DWCUtilSettingList_SetIsFromMethodMenu(s32 a);
void DWCUtilConnection_Init(void);
void DWCUtilApSearch_Init(void);
void DWCUtilAoss_Init(void);
void DWCUtilRakuRakuStart_Init(void);
void DWCUtilSettingList_Init(void);

void DWCUtilSelectMethod_WaitFadeOut(void) {
    if (DWCUtilFade_IsActive(1)) {
        return;
    }
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    if (!DWCUtilButtonBar_IsClosed()) {
        return;
    }
    DWCUtilCursor_Hide();
    DWCUtil_ClearTopMessage();
    DWCUtilFile_Unload(sWork_util_select_method.f4);
    DWCUtilGx_HidePlanes(1, 1);
    DWCUtilGx_HidePlanes(0, 0x14);
    if (sWork_util_select_method.f2 == 0) {
        DWCUtil_SetTransition(2, 0);
        DWCUtil_SetState(DWCUtilConnection_Init);
        return;
    }
    switch (sWork_util_select_method.f1) {
    case 0:
        DWCUtil_SetTransition(2, 1);
        DWCUtil_SetState(DWCUtilApSearch_Init);
        return;
    case 1:
        DWCUtil_SetTransition(2, 1);
        DWCUtil_SetState(DWCUtilAoss_Init);
        return;
    case 2:
        DWCUtil_SetTransition(2, 1);
        DWCUtil_SetState(DWCUtilRakuRakuStart_Init);
        return;
    case 3:
        DWCUtil_SetTransition(2, 0);
        DWCUtil_SetSceneArgs(0, 0);
        DWCUtilSettingList_SetIsFromMethodMenu(1);
        DWCUtil_SetState(DWCUtilSettingList_Init);
        return;
    }
}

#pragma thumb reset
