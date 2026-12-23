#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

extern u8 data_02121b90[];

W39Ctx *WCMi_GetSystemWork(void);
void OS_LockMutex(void *m);
void OS_UnlockMutex(void *m);
int WcmCpsifJoinFrame(int f, W39Ctx *ctx, const void *src1, int n1, const void *src2, int n2);
void WcmWmSendDCFData(void *a, W39Ctx *ctx, u16 n, int z);

int WCM_SendDCFData(void *a, const void *src1, int n1, const void *src2, int n2) {
    int en = OS_DisableInterrupts();
    W39Ctx *ctx;
    int n;
    if (WCMi_GetSystemWork() == 0) {
        OS_RestoreInterrupts(en);
        return -1;
    }
    OS_LockMutex(data_02121b90);
    ctx = WCMi_GetSystemWork();
    if (ctx == 0) {
        OS_UnlockMutex(data_02121b90);
        OS_RestoreInterrupts(en);
        return -1;
    }
    if (ctx->state != 9 || ctx->f12dd == 1) {
        OS_UnlockMutex(data_02121b90);
        OS_RestoreInterrupts(en);
        return -4;
    }
    n = WcmCpsifJoinFrame(ctx->f12df, ctx, src1, n1, src2, n2);
    if (ctx->f12df == 1) {
        WcmWmSendDCFData(a, ctx, n, 0);
    }
    OS_UnlockMutex(data_02121b90);
    OS_RestoreInterrupts(en);
    return n1 + n2;
}

#pragma thumb reset
