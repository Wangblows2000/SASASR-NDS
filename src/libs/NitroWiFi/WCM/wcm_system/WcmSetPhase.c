#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

void OS_CancelAlarm(void *alarm);
void OS_SetAlarm(void *alarm, u64 tick, void (*handler)(void *), void *arg);
void WcmKeepAliveAlarm(void *arg);

void WcmSetPhase(int st) {
    int en = OS_DisableInterrupts();
    if (wcmw.ctx->state == 9 && st != 9) {
        OS_CancelAlarm(wcmw.ctx->alarm);
    }
    if (wcmw.ctx->state != 11) {
        wcmw.ctx->state = st;
    }
    if (st == 9) {
        OS_CancelAlarm(wcmw.ctx->alarm);
        OS_SetAlarm(wcmw.ctx->alarm, 0x022f5341, WcmKeepAliveAlarm, 0);
    }
    OS_RestoreInterrupts(en);
}

#pragma thumb reset
