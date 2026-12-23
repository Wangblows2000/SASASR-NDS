#include <nitro/types.h>
#include "libs/DWC/auth/dwc_auth.h"
#include "libs/DWC/auth/dwc_http.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_mutex.h"
#include "libs/NitroSDK/os/os_thread.h"

/* Module at 0x020711d4..: global sAuth_dwc_auth holds a pointer to a large
 * context block at +4. */

#define W24_CTX (sAuth_dwc_auth.ctx)
#define W24_U32(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define W24_S32(p, o) (*(s32 *)((u8 *)(p) + (o)))

#pragma thumb on

void DWCi_Auth_StartThread(void) {
    OS_InitMutex((OSMutex *)(W24_CTX + 0x13d8));
    W24_U32(W24_CTX, 0x13f0) = 0;
    if (W24_U32(W24_CTX, 0x1384) == 0 || OS_IsThreadTerminated(W24_CTX + 0x1318)) {
        u8 *c = W24_CTX;
        OS_CreateThread((OSThread *)(c + 0x1318), ((void (*)(void *))DWCi_Auth_Thread), (u32)data_0211bf88, (u32)(c + 0x1000), 0x1000, 0x10);
        OS_WakeupThreadDirect(W24_CTX + 0x1318);
    }
}

#pragma thumb reset

/* Module at 0x020711d4..: global sAuth_dwc_auth holds a pointer to a large
 * context block at +4. */

#pragma thumb on

void DWC_Auth_Abort(void) {
    if (W24_CTX == 0) {
        return;
    }
    OS_LockMutex((OSMutex *)(W24_CTX + 0x13d8));
    W24_U32(W24_CTX, 0x13f0) = 1;
    OS_UnlockMutex((s32)(W24_CTX + 0x13d8));
    if (W24_U32(W24_CTX, 0x1314) != 0) {
        ((void (*)(void))DWC_Http_Abort)();
    }
    if (W24_U32(W24_CTX, 0x1384) != 0 && !OS_IsThreadTerminated(W24_CTX + 0x1318)) {
        OS_JoinThread((OSThread *)(W24_CTX + 0x1318));
    }
}

void DWC_Auth_Destroy(void) {
    u32 t0 = *(u32 *)((u8 *)((u8 *)&sAuth_dwc_auth) + 0x4);
    if (t0 != 0) {
        u32 t1 = *(u32 *)((u8 *)t0 + 0x1210);
        u32 t2 = *(u32 *)((u8 *)t0 + 0x1314);
        if (t2 != 0) {
            ((s32 (*)())DWC_Http_Destroy)(t2, t0);
        }
        u32 t3 = *(u32 *)((u8 *)((u8 *)&sAuth_dwc_auth) + 0x4);
        ((s32 (*)())t1)(0, t3, 0);
        *(u32 *)((u8 *)((u8 *)&sAuth_dwc_auth) + 0x4) = 0;
    }
}

void DWC_Auth_Join(void) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sAuth_dwc_auth) + 0x4);
    if (*(u32 *)((u8 *)*(u32 *)((u8 *)((u8 *)&sAuth_dwc_auth) + 0x4) + 0x1384) != 0) {
        s32 t1 = ((s32 (*)())OS_IsThreadTerminated)((t0 + 0x1318), t0);
        if (t1 == 0) {
            OS_JoinThread((OSThread *)(*(u32 *)((u8 *)((u8 *)&sAuth_dwc_auth) + 0x4) + 0x1318));
        }
    }
}

s32 DWC_Auth_GetError(void) {
    s32 t0 = *(u32 *)((u8 *)((u8 *)&sAuth_dwc_auth) + 0x4);
    if (t0 == 0) {
        return 0x16;
    }
    OS_LockMutex((OSMutex *)(t0 + 0x13d8));
    s32 t1 = *(u32 *)((u8 *)*(u32 *)((u8 *)((u8 *)&sAuth_dwc_auth) + 0x4) + 0x1004);
    ((s32 (*)())OS_UnlockMutex)((*(u32 *)((u8 *)((u8 *)&sAuth_dwc_auth) + 0x4) + 0x13d8), *(u32 *)((u8 *)((u8 *)&sAuth_dwc_auth) + 0x4));
    return t1;
}

#pragma thumb reset

/* Module at 0x020711d4..: global sAuth_dwc_auth holds a pointer to a large
 * context block at +4. */

#pragma thumb on

void DWC_Auth_GetResult(s32 *out) {
    if (W24_CTX == 0) {
        MI_CpuFill8(out, 0, 0x1c4);
    }
    MI_CpuCopy8(W24_CTX + 0x1008, out, 0x1c4);
    if (out[0] < 20000 || out[0] >= 30000) {
        out[0] = 20998;
    }
    if (out[0] >= 20100) {
        out[0] = -out[0];
    }
}

#pragma thumb reset

