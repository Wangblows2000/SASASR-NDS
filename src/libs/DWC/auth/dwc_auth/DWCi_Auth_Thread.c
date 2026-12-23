#include <nitro/types.h>
#include <w24/mod.h>

#define CTX_P(o) (*(u8 **)(W24_CTX + (o)))

s32 OS_IsThreadTerminated(void *t);
void OS_JoinThread(void *t);
void OS_LockMutex(void *m);
void OS_UnlockMutex(void *m);
void OS_Sleep(u32 v);
u64 OS_GetTick(void);
void DWCi_Auth_SetError(s32 code);
s32 DWCi_Auth_HandleReply(void);
void DWC_Http_Destroy(void *p);
s32 DWCi_Auth_StartRequest(s32 flag);

#pragma thumb on
void DWCi_Auth_Thread(void) {
    s32 retry = 0;
    s32 flag;
    u64 t0;
restart:
    if (W24_U32(CTX_P(0x1314), 0x1be0) != 0 && OS_IsThreadTerminated(CTX_P(0x1314) + 0x1b74) == 0) {
        OS_JoinThread(CTX_P(0x1314) + 0x1b74);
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
        OS_LockMutex(W24_CTX + 0x13d8);
        if (W24_S32(W24_CTX, 0x13f0) == 1) {
            W24_U32(W24_CTX, 0x1008) = 0x4e84;
            OS_UnlockMutex(W24_CTX + 0x13d8);
            DWCi_Auth_SetError(0x14);
            return;
        }
        OS_UnlockMutex(W24_CTX + 0x13d8);
        OS_Sleep(5000);
    }
    DWC_Http_Destroy(CTX_P(0x1314));
    OS_LockMutex(W24_CTX + 0x13d8);
    W24_S32(W24_CTX, 0x1004) = DWCi_Auth_StartRequest(flag);
    if (W24_S32(W24_CTX, 0x1004) != 0) {
        W24_U32(W24_CTX, 0x1008) = 0x4e84;
        OS_UnlockMutex(W24_CTX + 0x13d8);
        return;
    }
    OS_UnlockMutex(W24_CTX + 0x13d8);
    goto restart;
}
#pragma thumb reset
