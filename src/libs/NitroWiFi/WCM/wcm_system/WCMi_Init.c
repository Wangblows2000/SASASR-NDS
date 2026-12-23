// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

void MI_CpuFill8(void *p, int v, int n);
u8 WcmGetDefaultDevice(void);
BOOL WcmGetWorkSize(int *need, u8 id);
void WcmInitOption(void);
void WCMi_InitCpsif(void);
BOOL OS_IsTickAvailable(void);
void OS_InitTick(void);
BOOL OS_IsAlarmAvailable(void);
void OS_InitAlarm(void);
void OS_CreateAlarm(void *alarm);

int WCMi_Init(W39Ctx *buf, int size, u8 id) {
    int en = OS_DisableInterrupts();
    int need = 0;
    if (wcmw.ctx != 0) {
        OS_RestoreInterrupts(en);
        return 1;
    }
    if (buf == 0) {
        OS_RestoreInterrupts(en);
        return 1;
    }
    if ((u32)buf & 0x1f) {
        OS_RestoreInterrupts(en);
        return 1;
    }
    MI_CpuFill8(buf, 0, size);
    if (id == 0) {
        id = *(u8 *)&wcmw;
        if (id == 0) {
            id = WcmGetDefaultDevice();
        }
    }
    if (!WcmGetWorkSize(&need, id)) {
        OS_RestoreInterrupts(en);
        return 1;
    }
    if (size < need) {
        OS_RestoreInterrupts(en);
        return 6;
    }
    wcmw.ctx = buf;
    wcmw.ctx->state = 1;
    wcmw.ctx->f12da = 0;
    wcmw.ctx->f12d8 = 0;
    wcmw.ctx->f12dc = 0;
    wcmw.ctx->f12dd = 0;
    wcmw.ctx->f12df = id;
    WcmInitOption();
    WCMi_InitCpsif();
    if (!OS_IsTickAvailable()) {
        OS_InitTick();
    }
    if (!OS_IsAlarmAvailable()) {
        OS_InitAlarm();
    }
    OS_CreateAlarm(wcmw.ctx->alarm);
    OS_RestoreInterrupts(en);
    return 0;
}

#pragma thumb reset
