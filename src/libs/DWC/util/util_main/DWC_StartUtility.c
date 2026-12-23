#include <nitro/types.h>
#include <w27/w27.h>

#pragma thumb on

extern u8 data_0210da08[];
BOOL DWCUtil_SetParams(s32 a, u32 b);
s32 DWC_Auth_GetServerUrl(void);
void DWC_Auth_SetServerUrl(s32 a);
void DWCUtil_InitSystem(void);
void DWCUtil_InitGraphics(void);
void DWCUtilSound_Init(void);
void DWCUtil_SetState(void (*cb)(void));
void DWCUtilBoot_Init(void);
void DWCUtilInput_Update(void);
void DWCUtilTask_Run(s32 a);
void DWCUtilInput_UpdateLid(void);
void DWCUtilLed_Update(void);
void OS_WaitVBlankIntr(void);
void DWCUtil_Shutdown(void);

s32 DWC_StartUtility(void *p, s32 a, u32 b) {
    s32 old;
    s32 ret;
    gDWCUtil.f4 = p;
    if (!DWCUtil_SetParams(a, b)) {
        return -1;
    }
    old = DWC_Auth_GetServerUrl();
    DWC_Auth_SetServerUrl((s32)data_0210da08);
    gDWCUtil.done = 0;
    DWCUtil_InitSystem();
    DWCUtil_InitGraphics();
    DWCUtilSound_Init();
    DWCUtil_SetState(DWCUtilBoot_Init);
    ret = 0;
    do {
        DWCUtilInput_Update();
        gDWCUtil.cb();
        DWCUtilTask_Run(ret);
        DWCUtilInput_UpdateLid();
        DWCUtilLed_Update();
        OS_WaitVBlankIntr();
    } while (gDWCUtil.done == 0);
    DWCUtil_Shutdown();
    DWC_Auth_SetServerUrl(old);
    return ret;
}

#pragma thumb reset
