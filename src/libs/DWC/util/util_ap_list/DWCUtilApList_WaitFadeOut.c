#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x28];
    u8 x28;
    u8 pad29;
} UnkEnt_020824cc;

typedef struct {
    UnkEnt_020824cc *x0;
    void *x4;
    void *x8;
    void *xc;
    void *x10[5];
    void *x24[5];
    u8 pad38[4];
    void *x3c;
    u8 pad40[0x12];
    u8 x52;
    u8 pad53;
    u8 x54;
} UnkStruct_020824cc;

typedef struct {
    u8 x0;
    u8 pad1[3];
    UnkStruct_020824cc *x4;
} UnkStruct_021202f8;

typedef struct {
    u8 pad0[0xf4];
    u8 xf4;
} UnkStruct_0208897c;

extern UnkStruct_021202f8 sState_util_ap_list;
extern void *data_021202fc;

BOOL DWCUtilFade_IsActive(s32 a);
BOOL DWCUtilButtonBar_IsClosed(void);
void DWCUtilTask_Delete(s32 a, void *task);
void DWCUtilOam_Free(void *obj);
void DWCUtilText_DestroyBgCanvas(void *p);
void DWCUtilScrollBar_Destroy(void);
void DWCUtilCursor_Hide(void);
void DWCUtil_ClearTopMessage(void);
void DWCUtilBg_DestroyScreenBuffer(void);
void DWCUtilFile_Unload(void *p);
void DWCUtilGx_HidePlanes(s32 a, s32 b);
void DWCUtilApScan_Free(void);
UnkStruct_0208897c *DWCUtilConfig_GetEdited(void);
void DWCUtilConfig_BeginEdit(u8 a);
void DWCUtil_SetTransition(s32 a, s32 b);
void DWCUtil_SetSceneArgs(s32 a, s32 b);
void DWCUtilConfig_SetSsid(UnkEnt_020824cc *e);
void DWCUtil_SetState(void (*fn)(void));
void DWCUtilHeap_FreeAndClear(void *p);
void DWCUtilSelectMethod_Init(void);
void DWCUtilApSearch_Init(void);
void DWCUtilEditText_Init(void);
void DWCUtilStartTest_Init(void);

void DWCUtilApList_WaitFadeOut(void) {
    s32 i;

    if (DWCUtilFade_IsActive(1) || DWCUtilFade_IsActive(0) || !DWCUtilButtonBar_IsClosed()) {
        return;
    }
    DWCUtilTask_Delete(1, sState_util_ap_list.x4->x3c);
    for (i = 0; i < 5; i++) {
        if (sState_util_ap_list.x4->x10[i] != NULL) {
            DWCUtilOam_Free(sState_util_ap_list.x4->x10[i]);
        }
        if (sState_util_ap_list.x4->x24[i] != NULL) {
            DWCUtilOam_Free(sState_util_ap_list.x4->x24[i]);
        }
    }
    DWCUtilText_DestroyBgCanvas(sState_util_ap_list.x4->xc);
    DWCUtilScrollBar_Destroy();
    DWCUtilCursor_Hide();
    DWCUtil_ClearTopMessage();
    DWCUtilBg_DestroyScreenBuffer();
    DWCUtilFile_Unload(sState_util_ap_list.x4->x4);
    DWCUtilFile_Unload(sState_util_ap_list.x4->x8);
    DWCUtilGx_HidePlanes(1, 1);
    DWCUtilGx_HidePlanes(0, 0x1d);
    *(vu32 *)0x04000010 = 0;
    *(vu32 *)0x04000018 = 0;
    if (sState_util_ap_list.x4->x54 == 0) {
        DWCUtilApScan_Free();
        DWCUtilConfig_BeginEdit(DWCUtilConfig_GetEdited()->xf4);
        DWCUtil_SetTransition(2, 0);
        DWCUtil_SetState(DWCUtilSelectMethod_Init);
    } else if (sState_util_ap_list.x0 == 4) {
        DWCUtilApScan_Free();
        DWCUtil_SetTransition(0, 1);
        DWCUtil_SetState(DWCUtilApSearch_Init);
    } else {
        DWCUtilConfig_SetSsid(&sState_util_ap_list.x4->x0[sState_util_ap_list.x4->x52]);
        DWCUtil_SetTransition(0, 0);
        if (sState_util_ap_list.x4->x0[sState_util_ap_list.x4->x52].x28 != 0) {
            DWCUtil_SetTransition(0, 1);
            DWCUtil_SetSceneArgs(1, 1);
            DWCUtil_SetState(DWCUtilEditText_Init);
        } else {
            DWCUtil_SetTransition(0, 1);
            DWCUtil_SetSceneArgs(0, 1);
            DWCUtil_SetState(DWCUtilStartTest_Init);
        }
    }
    DWCUtilHeap_FreeAndClear(&data_021202fc);
}

#pragma thumb reset
