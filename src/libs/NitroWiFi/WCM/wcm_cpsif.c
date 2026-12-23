#include <nitro/types.h>
#include "libs/NitroWiFi/WCM/wcm_cpsif.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/mi/mi_memory_cpu.h"
#include "libs/NitroSDK/os/os_irqHandler.h"
#include "libs/NitroSDK/os/os_mutex.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroWiFi/WCM/wcm_aplist.h"
#include "libs/NitroWiFi/WCM/wcm_system.h"
#include "libs/NitroWiFi/WCM/wcm_wm.h"

typedef struct UnkStruct_020b5b70 UnkStruct_020b5b70;

typedef void (*Cb_020b5b70)(u32 a, u32 b, u32 c, u32 d);

struct UnkStruct_020b5b70 {
    u8 pad[0x28];
    Cb_020b5b70 cb;
};

#pragma thumb on

void WCMi_InitCpsif(void) {
    if (*(u8 *)wcmCpsifw == 0) {
        *(u8 *)wcmCpsifw = 1;
        *(u16 *)((u8 *)wcmCpsifw + 0x24) = 0;
        MI_CpuFill8(data_02121bb4, 0, 6);
        *(u32 *)((u8 *)wcmCpsifw + 0x8) = 0;
        *(u32 *)((u8 *)wcmCpsifw + 0x4) = 0;
        OS_InitMutex((OSMutex *)data_02121b90);
    }
}

void WCMi_CpsifRecvCallback(u32 a, u32 b, u32 c, u32 d) {
    Cb_020b5b70 cb = (*(UnkStruct_020b5b70 *)wcmCpsifw).cb;
    if (cb != 0) {
        cb(a, b, c, d);
    }
}

s32 WCMi_GetCpsifWork(void) {
    return (s32)wcmCpsifw;
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

#pragma thumb on

void *WCM_GetApMacAddress(void) {
    void *r = 0;
    WCMWork *ctx = (WCMWork *)WCMi_GetSystemWork();
    int en = OS_DisableInterrupts();
    if (ctx != 0 && ctx->phase == 9 && ctx->isResetting == 0) {
        r = ctx->bssDesc.bssid;
    }
    OS_RestoreInterrupts(en);
    return r;
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

#pragma thumb on

void *WCM_GetApEssid(u16 *out) {
    void *r = 0;
    u16 v = 0;
    WCMWork *ctx = (WCMWork *)WCMi_GetSystemWork();
    int en = OS_DisableInterrupts();
    if (ctx != 0 && ctx->phase == 9 && ctx->isResetting == 0) {
        r = ((u8 *)&ctx->bssDesc.ssid);
        v = ctx->bssDesc.ssidLength;
    }
    OS_RestoreInterrupts(en);
    if (out != 0) {
        *out = v;
    }
    return r;
}

void WCM_SetRecvDCFCallback(s32 p0) {
    s32 t0 = OS_DisableInterrupts();
    *(u32 *)((u8 *)wcmCpsifw + 0x28) = p0;
    ((s32 (*)())OS_RestoreInterrupts)(t0, wcmCpsifw);
}

#pragma thumb reset

/* wcmw: global with a context pointer at +4; context has state bytes at 0x12de/0x12df */

#pragma thumb on

int WCM_SendDCFData(void *a, const void *src1, int n1, const void *src2, int n2) {
    int en = OS_DisableInterrupts();
    WCMWork *ctx;
    int n;
    if (WCMi_GetSystemWork() == 0) {
        OS_RestoreInterrupts(en);
        return -1;
    }
    OS_LockMutex((OSMutex *)data_02121b90);
    ctx = (WCMWork *)WCMi_GetSystemWork();
    if (ctx == 0) {
        OS_UnlockMutex((s32)data_02121b90);
        OS_RestoreInterrupts(en);
        return -1;
    }
    if (ctx->phase != 9 || ctx->isResetting == 1) {
        OS_UnlockMutex((s32)data_02121b90);
        OS_RestoreInterrupts(en);
        return -4;
    }
    n = WcmCpsifJoinFrame((void *)ctx->device, (u8 *)ctx, src1, n1, src2, n2);
    if (ctx->device == 1) {
        ((void (*)(void *, WCMWork *, u16, int))WcmWmSendDCFData)(a, ctx, n, 0);
    }
    OS_UnlockMutex((s32)data_02121b90);
    OS_RestoreInterrupts(en);
    return n1 + n2;
}

void WcmCpsifUnlockMutexInIRQ(u8 *p0) {
    u32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    if (t0 == (s32)(u32)OS_IrqHandler) {
        u32 t1 = *(u32 *)((u8 *)p0 + 0xc);
        *(u32 *)((u8 *)p0 + 0xc) = (t1 - 0x1);
        if ((t1 - 0x1) == 0) {
            *(u32 *)((u8 *)p0 + 0x8) = 0;
            ((s32 (*)())OS_WakeupThread)(p0, 0, t0);
        }
    }
}

void WCMi_SetCpsifMacAddress(s32 p0) {
    ((s32 (*)())MI_CpuCopy)(p0, data_02121bb4, 6);
}

u32 WcmCpsifJoinFrame(void *ctx, u8 *dst, const void *src, u32 n, const void *src2, u32 n2) {
    s32 len2 = n2;
    ((void (*)(const void *, void *, u32))MI_CpuCopy)(src, dst, n);
    if (src2 != 0 && n2 != 0) {
        ((void (*)(const void *, void *, u32))MI_CpuCopy)(src2, dst + n, n2);
    }
    return n + len2;
}

#pragma thumb reset

