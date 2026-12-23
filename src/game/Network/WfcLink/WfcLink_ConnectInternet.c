#include <nitro/types.h>
#include <w55/wlobj.h>

#pragma thumb on

void DWC_ClearError(void);
void MI_CpuFill8(void *dst, u8 val, u32 n);
void DWC_InitInetEx(void *p, s32 a, s32 b, s32 c);
void DWC_ConnectInetAsync(void);
BOOL WfcLink_PollError(UnkStruct_wlobj *p);
void WfcLink_HandleError(UnkStruct_wlobj *p);
void DWC_ProcessInet(void);
void OS_Sleep(s32 n);
BOOL DWC_CheckInet(void);
s32 DWC_GetInetStatus(void);
BOOL DWC_GetApInfo(void *info);

BOOL WfcLink_ConnectInternet(UnkStruct_wlobj *p) {
    if (p->f31b8 != 9) {
        p->f31b8 = 0;
        p->f31bc = 0;
    }
    DWC_ClearError();
    p->f10 = 3;
    MI_CpuFill8(p->f3360, 0, 0x10);
    DWC_InitInetEx(p->f31c4, 2, 1, 0x14);
    DWC_ConnectInetAsync();
    if (WfcLink_PollError(p)) {
        WfcLink_HandleError(p);
        return FALSE;
    }
    do {
        DWC_ProcessInet();
        if (WfcLink_PollError(p)) {
            break;
        }
        OS_Sleep(4);
        if (DWC_CheckInet()) {
            break;
        }
    } while (!p->f31b6);
    if (p->f31b8 || WfcLink_PollError(p)) {
        WfcLink_HandleError(p);
        return FALSE;
    }
    if (p->f31b6) {
        return FALSE;
    }
    if (DWC_GetInetStatus() != 4) {
        if (WfcLink_PollError(p)) {
            WfcLink_HandleError(p);
        }
        return FALSE;
    }
    if (DWC_GetApInfo(&p->info)) {
        switch (p->info.type) {
        case 0:
        case 1:
        case 2:
            break;
        default:
            p->info.f16 = 0;
            break;
        }
    } else {
        MI_CpuFill8(&p->info, 0, 0x40);
    }
    return TRUE;
}

#pragma thumb reset
