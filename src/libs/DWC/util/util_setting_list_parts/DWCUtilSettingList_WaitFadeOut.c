#include <nitro/types.h>
#include "base.h"

typedef struct UnkObj_0212030c_DWCUtilSettingList_WaitFadeOut UnkObj_0212030c_DWCUtilSettingList_WaitFadeOut;
typedef struct UnkStruct_0208897c_DWCUtilSettingList_WaitFadeOut UnkStruct_0208897c_DWCUtilSettingList_WaitFadeOut;
typedef struct UnkSub_020846a4 UnkSub_020846a4;

struct UnkSub_020846a4 {
    u32 x0;
    u8 pad4[4];
    void *x8;
    void *xc[2];
    u8 pad14[4];
    void *x18[7];
    void *x34;
    void *x38;
    u32 x3c;
    u8 x40;
};

struct UnkObj_0212030c_DWCUtilSettingList_WaitFadeOut {
    u8 x0;
    u8 x1;
    u8 pad2[2];
    u16 x4;
    u8 pad6[2];
    UnkSub_020846a4 *x8;
};

struct UnkStruct_0208897c_DWCUtilSettingList_WaitFadeOut {
    u8 pad0[0xc0];
    u32 xc0;
    u32 xc4;
    u8 xc8[8];
    u8 xd0;
    u8 padd1[0x1f];
    u8 xf0[4];
    u8 xf4;
    u8 xf5;
    u8 xf6;
};

#pragma thumb on

extern UnkObj_0212030c_DWCUtilSettingList_WaitFadeOut sState_util_setting_list;
extern u8 data_0210df94[];

BOOL DWCUtilFade_IsActive(s32 a);
void DWCUtilTask_Delete(s32 a, u32 b);
void DWCUtilOam_Free(void *p);
void DWCUtilScrollBar_Destroy(void);
void DWCUtilText_DestroyBgCanvasOfScreen(s32 a);
void DWCUtilCursor_Hide(void);
void DWCUtil_ClearTopMessage(void);
void DWCUtilBg_DestroyScreenBuffer(void);
void DWCUtilFile_Unload(void *p);
void DWCUtil_LoadGraphic(void *p, void (*cb)(void));
void GX_LoadOBJPltt(void);
void DWCUtilGx_HidePlanes(s32 a, s32 b);
void DWCUtil_SetSceneArgs(s32 a, s32 b);
void DWCUtil_SetTransition(s32 a, s32 b);
void DWCUtil_SetState(void (*fn)(void));
UnkStruct_0208897c_DWCUtilSettingList_WaitFadeOut *DWCUtilConfig_GetEdited(void);
u8 DWCi_BACKUPlConvMaskCidr(void *p);
void MI_CpuFill8(void *dst, s32 v, u32 n);
void DWCUtilConfig_BeginEdit(u8 a);
void DWCUtilHeap_FreeAndClear(void *p);
void DWCUtilEditText_Init(void);
void DWCUtilEditAddr_Init(void);
void DWCUtilConnectTest_Init(void);
void DWCUtilSaved_Init(void);
void DWCUtilConnection_Init(void);
void DWCUtilSelectMethod_Init(void);

void DWCUtilSettingList_WaitFadeOut(void) {
    s32 i;
    s32 n;
    UnkStruct_0208897c_DWCUtilSettingList_WaitFadeOut *p;

    if (DWCUtilFade_IsActive(1) || DWCUtilFade_IsActive(0)) {
        return;
    }
    DWCUtilTask_Delete(0, sState_util_setting_list.x8->x0);
    DWCUtilTask_Delete(1, sState_util_setting_list.x8->x3c);
    for (i = 0; i < 7; i++) {
        DWCUtilOam_Free(sState_util_setting_list.x8->x18[i]);
    }
    if (sState_util_setting_list.x8->x34 != NULL) {
        DWCUtilOam_Free(sState_util_setting_list.x8->x34);
    }
    DWCUtilScrollBar_Destroy();
    DWCUtilText_DestroyBgCanvasOfScreen(0);
    DWCUtilCursor_Hide();
    if (sState_util_setting_list.x8->x40 != 0xc) {
        DWCUtil_ClearTopMessage();
    }
    DWCUtilBg_DestroyScreenBuffer();
    DWCUtilFile_Unload(sState_util_setting_list.x8->x8);
    for (i = 0; i < 2; i++) {
        DWCUtilFile_Unload(sState_util_setting_list.x8->xc[i]);
    }
    DWCUtil_LoadGraphic(data_0210df94, GX_LoadOBJPltt);
    DWCUtilGx_HidePlanes(1, 1);
    DWCUtilGx_HidePlanes(0, 0x1d);
    *(vu32 *)0x04000010 = 0;
    *(vu32 *)0x04000018 = 0;
    *(vu16 *)0x0400000c = (*(vu16 *)0x0400000c & 0x43) | 0xe10;
    switch (sState_util_setting_list.x8->x40) {
    case 0:
    case 1:
        DWCUtil_SetSceneArgs(sState_util_setting_list.x8->x40, 0);
        DWCUtil_SetTransition(2, 0);
        DWCUtil_SetState(DWCUtilEditText_Init);
        break;
    case 4:
    case 5:
    case 6:
    case 9:
    case 10:
        n = sState_util_setting_list.x8->x40 - 4;
        if (sState_util_setting_list.x8->x40 >= 9) {
            n -= 2;
        }
        DWCUtil_SetTransition(2, 0);
        DWCUtil_SetSceneArgs(n, 0);
        DWCUtil_SetState(DWCUtilEditAddr_Init);
        break;
    case 11:
        p = DWCUtilConfig_GetEdited();
        p->xd0 = DWCi_BACKUPlConvMaskCidr(p->xf0);
        if (p->xf5) {
            MI_CpuFill8(&p->xc0, 0, 4);
            MI_CpuFill8(&p->xc4, 0, 4);
            MI_CpuFill8(p->xf0, 0, 4);
            p->xd0 = 0;
        }
        if (p->xf6) {
            MI_CpuFill8(p->xc8, 0, 8);
        }
        DWCUtil_SetTransition(2, 0);
        DWCUtil_SetSceneArgs(0, 0);
        DWCUtil_SetState(DWCUtilConnectTest_Init);
        break;
    case 12:
        DWCUtil_SetTransition(0, 0);
        DWCUtil_SetState(DWCUtilSaved_Init);
        break;
    case 13:
        if (sState_util_setting_list.x1 == 0) {
            DWCUtil_SetTransition(2, 1);
            DWCUtil_SetState(DWCUtilConnection_Init);
        } else {
            DWCUtilConfig_BeginEdit(DWCUtilConfig_GetEdited()->xf4);
            DWCUtil_SetTransition(0, 1);
            DWCUtil_SetState(DWCUtilSelectMethod_Init);
        }
        break;
    }
    DWCUtilHeap_FreeAndClear(&sState_util_setting_list.x8);
}

#pragma thumb reset
