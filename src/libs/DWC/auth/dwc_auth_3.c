#include <nitro/types.h>
#include "libs/DWC/auth/dwc_auth.h"
#include "libs/DWC/auth/dwc_http.h"
#include "libs/DWC/bm/dwc_util_wifiidtool.h"
#include "libs/NitroSDK/os/os_mutex.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroSDK/os/os_tick.h"
#include "libs/NitroSDK/os/os_valarm.h"

typedef void *(*W60Alloc_02071654)(s32 heap, u32 size);

typedef void (*W60Free_02071654)(s32 heap, void *p, u32 size);

/* Module at 0x020711d4..: global sAuth_dwc_auth holds a pointer to a large
 * context block at +4. */

#define W24_CTX (sAuth_dwc_auth.ctx)
#define W24_U32(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define W24_S32(p, o) (*(s32 *)((u8 *)(p) + (o)))

#define CTX_P(o) (*(u8 **)(W24_CTX + (o)))

#pragma thumb on
void DWCi_Auth_Thread(void) {
    s32 retry = 0;
    s32 flag;
    u64 t0;
restart:
    if (W24_U32(CTX_P(0x1314), 0x1be0) != 0 && OS_IsThreadTerminated(CTX_P(0x1314) + 0x1b74) == 0) {
        OS_JoinThread((OSThread *)(CTX_P(0x1314) + 0x1b74));
    }
    if (W24_S32(CTX_P(0x1314), 0x1020) != 8) {
        W24_U32(W24_CTX, 0x1008) = 0x4e84;
        if (W24_S32(CTX_P(0x1314), 0x1020) == 7) {
            DWCi_Auth_SetError(0x14);
            return;
        }
        if (retry > 2) {
            if (W24_S32(CTX_P(0x1314), 0x1020) == 2) {
                DWCi_Auth_SetError(9);
                return;
            }
            if (W24_S32(CTX_P(0x1314), 0x1020) == 3) {
                DWCi_Auth_SetError(0xb);
                return;
            }
            DWCi_Auth_SetError(0xd);
            return;
        }
        retry++;
        flag = 1;
    } else {
        s32 r = DWCi_Auth_HandleReply();
        switch (r) {
        case 0x15:
            DWCi_Auth_SetError(0x15);
            return;
        case 0x10:
            if (retry > 2) {
                DWCi_Auth_SetError(0x10);
                return;
            }
            retry++;
            flag = 0;
            break;
        case 0x11:
            DWCi_Auth_SetError(r);
            return;
        default:
            if (retry >= 2) {
                DWCi_Auth_SetError(r);
                return;
            }
            retry++;
            flag = 1;
            break;
        }
    }
    t0 = OS_GetTick();
    while (((OS_GetTick() - t0) * 64) / 0x82ea < 5000) {
        OS_LockMutex((OSMutex *)(W24_CTX + 0x13d8));
        if (W24_S32(W24_CTX, 0x13f0) == 1) {
            W24_U32(W24_CTX, 0x1008) = 0x4e84;
            OS_UnlockMutex((s32)(W24_CTX + 0x13d8));
            DWCi_Auth_SetError(0x14);
            return;
        }
        OS_UnlockMutex((s32)(W24_CTX + 0x13d8));
        OS_Sleep(5000);
    }
    DWC_Http_Destroy(CTX_P(0x1314));
    OS_LockMutex((OSMutex *)(W24_CTX + 0x13d8));
    W24_S32(W24_CTX, 0x1004) = DWCi_Auth_StartRequest(flag);
    if (W24_S32(W24_CTX, 0x1004) != 0) {
        W24_U32(W24_CTX, 0x1008) = 0x4e84;
        OS_UnlockMutex((s32)(W24_CTX + 0x13d8));
        return;
    }
    OS_UnlockMutex((s32)(W24_CTX + 0x13d8));
    goto restart;
}
#pragma thumb reset

/* Module at 0x020711d4..: global sAuth_dwc_auth holds a pointer to a large
 * context block at +4. */

#pragma thumb on

s32 DWCi_Auth_HandleReply(void) {
    W60Alloc_02071654 alloc = *(W60Alloc_02071654 *)(W24_CTX + 0x120c);
    W60Free_02071654 free = *(W60Free_02071654 *)(W24_CTX + 0x1210);
    s32 st;
    void *p;

    if (DWC_Http_ParseResult((UnkCtx_02072b2c *)W24_U32(W24_CTX, 0x1314), 0) != 1) {
        W24_S32(W24_CTX, 0x1008) = 0x4e84;
        return 0xe;
    }
    if (DWCi_Auth_ReadResultItems()) {
        return 0xe;
    }
    st = W24_S32(W24_CTX, 0x1008);
    if (st < 0x4e84) {
        if (st == 0x4e22) {
            p = alloc(0, 0x71f);
            if (p == NULL) {
                W24_S32(W24_CTX, 0x1008) = 0x4e84;
                return 2;
            }
            if (DWCi_AUTH_UpDateWiFiID((DWCWiFiInfo *)sWiFiInfo_dwc_auth, (void *)(((u32)p + 0x1f) & ~0x1f)) != 1) {
                free(0, p, 0);
                W24_S32(W24_CTX, 0x1008) = 0x4e84;
                return 0xf;
            }
            free(0, p, 0);
        }
        return 0x15;
    }
    switch (st) {
    case 0x4e88:
        DWCi_AUTH_RemakeWiFiID((DWCWiFiInfo *)sWiFiInfo_dwc_auth);
        W24_S32(W24_CTX, 0x1008) = 0x4e88;
        return 0x10;
    case 0x4e8c:
        p = alloc(0, 0x700);
        if (p == NULL) {
            W24_S32(W24_CTX, 0x1008) = 0x4e8c;
            return 0x11;
        }
        DWCi_AUTH_MakeWiFiID((u8 *)(((u32)p + 0x1f) & ~0x1f));
        free(0, p, 0);
        W24_S32(W24_CTX, 0x1008) = 0x4e8c;
        return 0x11;
    }
    return 0x12;
}

#pragma thumb reset

