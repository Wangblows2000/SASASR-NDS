#include <nitro/types.h>
#include "libs/DWC/auth/dwc_naslogin.h"
#include "libs/DWC/auth/dwc_auth.h"
#include "libs/DWC/bm/dwc_util_wifiidtool.h"
#include "libs/MSL/common/string.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_tick.h"
#include "libs/NitroSDK/os/os_valarm.h"

typedef struct UnkStruct_0211bfa4 UnkStruct_0211bfa4;
typedef struct UnkStruct_0211bfc0 UnkStruct_0211bfc0;

struct UnkStruct_0211bfa4 {
    u32 f0;
    s32 f4;
    u32 f8;
};

struct UnkStruct_0211bfc0 {
    u8 f0[0x40];
    u32 f40;
    u32 f44;
};

#pragma thumb on

BOOL DWC_Auth_SetServerType(s32 m) {
    switch (m) {
    case 0:
        DWC_Auth_SetServerUrl((s32)data_0210c1dc);
        break;
    case 2:
        DWC_Auth_SetServerUrl((s32)data_0210c204);
        break;
    case 1:
        DWC_Auth_SetServerUrl((s32)data_0210c228);
        break;
    default:
        return FALSE;
    }
    return TRUE;
}

void DWCi_NasLogin_Clear(void) {
    *(u32 *)sNasLogin_dwc_naslogin = 0;
    *(u32 *)((u8 *)sNasLogin_dwc_naslogin + 0x8) = 0;
    *(u32 *)((u8 *)sNasLogin_dwc_naslogin + 0x4) = 0;
    MI_CpuFill8(sHttp_dwc_naslogin, 0, 0x1c50);
}

BOOL DWCi_NasLogin_StartAsync(const void *a, const void *b, u64 c, u32 e, u32 f) {
    DWCi_NasLogin_Clear();
    MI_CpuCopy8(a, &(*(UnkStruct_0211bfc0 *)sAuthParam_dwc_naslogin), 0x34);
    MI_CpuCopy8(b, data_0211bff4, 0xc);
    (*(UnkStruct_0211bfc0 *)sAuthParam_dwc_naslogin).f40 = e;
    (*(UnkStruct_0211bfc0 *)sAuthParam_dwc_naslogin).f44 = f;
    (*(DWCNasLogin *)sNasLogin_dwc_naslogin).startTick = OS_GetTick();
    (*(DWCNasLogin *)sNasLogin_dwc_naslogin).loginUserId = c;
    if (DWC_Auth_Create((DWCAuthParam *)&(*(UnkStruct_0211bfc0 *)sAuthParam_dwc_naslogin), (u32)sHttp_dwc_naslogin) == 0) {
        return TRUE;
    }
    return FALSE;
}

void DWCi_NasLogin_Abort(void) {
    DWC_Auth_Abort();
    DWC_Auth_Destroy();
}

void DWCi_NasLogin_Process(void) {
    s32 a[0x71];
    s32 b[0x71];
    s32 v;
    s32 r = DWC_Auth_GetError();
    if (r == 0x15) {
        DWC_Auth_GetResult(a);
        if (a[0] == 20002) {
            DWC_Auth_Destroy();
            DWCi_NasLogin_Clear();
            if (DWC_Auth_Create((DWCAuthParam *)sAuthParam_dwc_naslogin, (u32)sHttp_dwc_naslogin) == 0) {
                return;
            }
            v = -20100;
        } else {
            (*(UnkStruct_0211bfa4 *)sNasLogin_dwc_naslogin).f0 = 1;
            (*(UnkStruct_0211bfa4 *)sNasLogin_dwc_naslogin).f8 = 1;
            return;
        }
    } else if (r != 0) {
        DWC_Auth_GetResult(b);
        DWC_Auth_Destroy();
        v = b[0];
    } else {
        return;
    }
    (*(UnkStruct_0211bfa4 *)sNasLogin_dwc_naslogin).f0 = 1;
    (*(UnkStruct_0211bfa4 *)sNasLogin_dwc_naslogin).f8 = 0;
    (*(UnkStruct_0211bfa4 *)sNasLogin_dwc_naslogin).f4 = v;
}

s32 DWCi_NasLogin_IsDone(void) {
    return *(u32 *)sNasLogin_dwc_naslogin;
}

s32 DWCi_NasLogin_IsSucceeded(void) {
    return *(u32 *)((u8 *)sNasLogin_dwc_naslogin + 0x8);
}

s32 DWCi_NasLogin_GetErrorCode(void) {
    return *(u32 *)((u8 *)sNasLogin_dwc_naslogin + 0x4);
}

void DWCi_NasLogin_GetToken(char *name, char *code) {
    DWCAuthResult info;
    DWC_Auth_GetResult((s32 *)&info);
    strncpy(name, info.token, sizeof(info.token));
    name[sizeof(info.token) - 1] = 0;
    strncpy(code, info.challenge, sizeof(info.challenge));
    code[sizeof(info.challenge) - 1] = 0;
}

void DWCi_NasLogin_Free(void) {
    DWC_Auth_Destroy();
}

u64 DWCi_NasLogin_GetUserId(void) {
    DWCAuthId s;
    DWC_Auth_GetId(&s);
    if (s.isAuthentic != 0) {
        return s.userId;
    }
    return s.tempUserId;
}

u32 DWCi_NasLogin_IsUserIdAuthentic(void) {
    DWCAuthId s;
    DWC_Auth_GetId(&s);
    return s.isAuthentic;
}
#pragma thumb reset

