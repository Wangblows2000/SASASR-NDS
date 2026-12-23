#include <nitro/types.h>
#include "libs/DWC/util/util_connect_test.h"
#include "libs/DWC/ac/ac_main.h"
#include "libs/DWC/bm/dwc_backup.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_config.h"
#include "libs/DWC/util/util_connect_done.h"
#include "libs/DWC/util/util_error.h"
#include "libs/DWC/util/util_fade.h"
#include "libs/DWC/util/util_gx.h"
#include "libs/DWC/util/util_headline.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_icon.h"
#include "libs/DWC/util/util_link_icon.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/DWC/util/util_task.h"
#include "libs/DWC/util/util_text.h"
#include "libs/NitroSDK/gx/gx_load2d.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"

typedef struct UnkStruct_0208897c_DWCUtilConnectTest_StartConnect UnkStruct_0208897c_DWCUtilConnectTest_StartConnect;

struct UnkStruct_0208897c_DWCUtilConnectTest_StartConnect {
    u8 pad0[0xf4];
    u8 ff4;
};

#pragma thumb on

void DWCUtilConnectTest_Init(void) {
    s32 v;
    s32 z = 0;
    sIsConnected_util_connect_test = z;
    DWCUtilConnectTest_LoadGraphics();
    DWCUtil_GetSceneArgs(NULL, (u8 *)&v);
    if (v == 0) {
        DWCUtil_DrawTopMessage((void *)0x31, (void *)-1, (void *)z);
    }
    DWCUtil_ShowStepBar((void *)2);
    if (v == 0) {
        DWCUtilHeadline_ShowConnectionSettings();
    }
    DWCUtil_DrawMessage(0x2c);
    DWCUtilIcon_Create(0);
    DWCUtilConnectTest_StartConnect();
    DWCUtilLinkIcon_Create(0);
    DWCUtilSound_PlaySe(0xc);
    DWCUtil_SetState((s32)DWCUtilConnectTest_StartFadeIn);
}

void DWCUtilConnectTest_LoadGraphics(void) {
    DWCUtil_LoadGraphic(data_0210e178, (u32)GX_LoadBG2Char);
    DWCUtil_LoadGraphic(data_0210e190, (u32)GX_LoadBGPltt);
    DWCUtil_LoadGraphic(data_0210e1a8, (u32)GX_LoadBG2Scr);
    *(volatile u16 *)0x4001008 = ((*(volatile u16 *)0x4001008 & ~3) | 3);
    *(volatile u16 *)0x400100a = ((*(volatile u16 *)0x400100a & ~3) | 3);
    *(volatile u16 *)0x4000008 = ((*(volatile u16 *)0x4000008 & ~3) | 3);
    *(volatile u16 *)0x400000a = ((*(volatile u16 *)0x400000a & ~3) | 3);
    *(volatile u16 *)0x400000c = ((*(volatile u16 *)0x400000c & ~3) | 3);
}

void DWCUtilConnectTest_StartConnect(void) {
    UnkParam_020fdd04 prm;
    s32 v;
    UnkStruct_0208897c_DWCUtilConnectTest_StartConnect *s = (UnkStruct_0208897c_DWCUtilConnectTest_StartConnect *)DWCUtilConfig_GetEdited();
    MIi_CpuCopy32(&kAcConfig_util_connect_test, &prm, sizeof(prm));
    DWCUtil_GetSceneArgs(NULL, (u8 *)&v);
    if (v == 2) {
        prm.fa = 4;
    } else {
        prm.fa = s->ff4 + 1;
    }
    if (!DWC_AC_Create((W60Param_0206ece4 *)&prm)) {
        OS_Terminate();
    }
    if (v == 0) {
        DWCi_AC_InsertApInfo(s->ff4, (s32)s);
    }
    DWCUtilTask_Add(0, (s32)DWCUtilConnectTest_ProcessConnect, 0, 0x78);
}

void DWCUtilConnectTest_StartFadeIn(void) {
    s32 v;
    DWCUtilFade_Start(2, 0, 0x15, 8);
    DWCUtilGx_ShowPlanes(0, 0x15);
    DWCUtil_GetSceneArgs(NULL, (u8 *)&v);
    if (v == 0) {
        DWCUtilFade_Start(2, 1, 1, 8);
        DWCUtilGx_ShowPlanes(1, 1);
    }
    DWCUtil_SetState((s32)DWCUtilConnectTest_WaitFadeIn);
}

void DWCUtilConnectTest_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = DWCUtilFade_IsActive(0);
        if (t1 == 0) {
            DWCUtil_SetState((u32)DWCUtilConnectTest_Main);
        }
    }
}

void DWCUtilConnectTest_Main(void) {
    DWCUtilConnectTest_unk_02087424();
    DWCUtilConnectTest_unk_02087428();
    DWCUtilConnectTest_unk_0208742c();
}

void DWCUtilConnectTest_unk_02087424(void) {
}

void DWCUtilConnectTest_unk_02087428(void) {
}

void DWCUtilConnectTest_unk_0208742c(void) {
}

void DWCUtilConnectTest_StartFadeOut(void) {
    DWCUtilFade_Start(3, 0, 0x15, 8);
    DWCUtil_SetState((u32)DWCUtilConnectTest_WaitFadeOut);
}

void DWCUtilConnectTest_WaitFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(0);
    if (t0 == 0) {
        DWCUtil_SetState((u32)DWCUtilConnectTest_WaitCleanup);
    }
}

void DWCUtilConnectTest_WaitCleanup(void) {
    u8 *p = (u8 *)DWCUtilConfig_GetData();
    if (!DWC_AC_Destroy()) {
        return;
    }
    MI_CpuCopy8((const void *)DWCi_BACKUPlGetWifi(), p + 0xf0, 0xe);
    MI_CpuCopy8((const void *)DWCi_BACKUPlGetWifi(), p + 0x1f0, 0xe);
    DWCUtilIcon_Destroy();
    DWCUtilText_DestroyBgCanvasOfScreen(0);
    DWCUtilGx_HidePlanes(0, 0x15);
    if (sIsConnected_util_connect_test == 0) {
        DWCUtil_SetTransition(0, 1);
        DWCUtil_SetState((s32)DWCUtilError_Init);
        return;
    }
    DWCUtil_SetTransition(0, 1);
    DWCUtil_SetState((s32)DWCUtilConnectDone_Init);
}

void DWCUtilConnectTest_ProcessConnect(void *cb) {
    s32 r = DWC_AC_Process();
    if (r == 0) {
        return;
    }
    DWCUtilLinkIcon_Destroy();
    DWCUtilSound_StopSe();
    if (r > 0) {
        sIsConnected_util_connect_test = 1;
        DWCUtilSound_PlaySe(0x11);
    } else {
        DWC_AC_GetStatus();
        ((void (*)(void))DWCUtilError_SetCode)();
        DWCUtilSound_PlaySe(0x12);
    }
    DWCUtil_SetState((s32)DWCUtilConnectTest_StartFadeOut);
    DWCUtilTask_DeleteLater((s32)NULL, (s32)cb);
}

void DWCUtilConnectTest_Alloc(s32 p0, s32 p1) {
    ((s32 (*)())DWCUtilHeap_Alloc)(p1, 0x20);
}

void DWCUtilConnectTest_Free(s32 p0, s32 p1) {
    ((s32 (*)())DWCUtilHeap_Free)(p1, p1);
}

#pragma thumb reset

