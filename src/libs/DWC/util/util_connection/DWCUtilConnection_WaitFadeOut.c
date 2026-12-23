#include <nitro/types.h>
#include <w62/w62.h>

#pragma thumb on

typedef struct {
    void *f0;
    void *f4[3];
    void *f10[3];
    u8 pad1c;
    u8 f1d;
} UnkWork_020868f0;

typedef struct {
    u8 f0;
    u8 pad1[3];
    UnkWork_020868f0 *f4;
} UnkStruct_020868f0;

typedef struct {
    u8 pad0[0xe7];
    u8 fe7;
} UnkCtx_020868f0;

extern UnkStruct_020868f0 sState_util_connection;
extern UnkWork_020868f0 *data_02120330;
extern u8 data_0210e11c[];

BOOL DWCUtilFade_IsActive(s32 a);
BOOL DWCUtilStepBar_IsClosed(void);
BOOL DWCUtilButtonBar_IsClosed(void);
void DWCUtilObj_Destroy(void *p);
void DWCUtilCursor_Hide(void);
void DWCUtil_ClearTopMessage(void);
void DWCUtilFile_Unload(void *p);
void DWCUtil_LoadGraphic(void *p, void (*cb)(void));
void GX_LoadOBJPltt(void);
void DWCUtilGx_HidePlanes(s32 a, s32 b);
void DWCUtil_SetTransition(s32 a, s32 b);
void DWCUtil_SetSceneArgs(s32 a, s32 b);
void DWCUtilSettingList_SetIsFromMethodMenu(s32 a);
UnkCtx_020868f0 *DWCUtilConfig_GetEdited(void);
void DWCUtilTopMenu_Init(void);
void DWCUtilSelectMethod_Init(void);
void DWCUtilSettingList_Init(void);
void DWCUtilUsbGuide_Init(void);

void DWCUtilConnection_WaitFadeOut(void) {
    u32 i;

    if (DWCUtilFade_IsActive(1)) {
        return;
    }
    i = 0;
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    if (!DWCUtilStepBar_IsClosed()) {
        return;
    }
    if (!DWCUtilButtonBar_IsClosed()) {
        return;
    }
    for (; i < 3; i++) {
        if (sState_util_connection.f4->f4[i]) {
            DWCUtilObj_Destroy(sState_util_connection.f4->f4[i]);
        }
    }
    for (i = 0; i < 3; i++) {
        if (sState_util_connection.f4->f10[i]) {
            DWCUtilObj_Destroy(sState_util_connection.f4->f10[i]);
        }
    }
    DWCUtilCursor_Hide();
    DWCUtil_ClearTopMessage();
    DWCUtilFile_Unload(sState_util_connection.f4->f0);
    DWCUtil_LoadGraphic(data_0210e11c, GX_LoadOBJPltt);
    DWCUtilGx_HidePlanes(1, 1);
    DWCUtilGx_HidePlanes(0, 0x14);
    if (sState_util_connection.f4->f1d == 2) {
        DWCUtil_SetTransition(0, 0);
        DWCUtil_SetState(DWCUtilTopMenu_Init);
    } else {
        switch (sState_util_connection.f0) {
        case 0:
        case 1:
        case 2:
            DWCUtil_SetTransition(2, 0);
            if (DWCUtilConfig_GetEdited()->fe7 == 0xff) {
                DWCUtil_SetState(DWCUtilSelectMethod_Init);
            } else {
                DWCUtil_SetSceneArgs(0, 0);
                DWCUtilSettingList_SetIsFromMethodMenu(0);
                DWCUtil_SetState(DWCUtilSettingList_Init);
            }
            break;
        case 3:
            DWCUtil_SetTransition(2, 1);
            DWCUtil_SetState(DWCUtilUsbGuide_Init);
            break;
        }
    }
    DWCUtilHeap_FreeAndClear(&data_02120330);
}

#pragma thumb reset
