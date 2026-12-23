#include <nitro/types.h>
#include "w49/alarm.h"

#pragma thumb on

void OS_SetAlarm(W49Alarm *alarm, u64 tick, W49AlarmHandler handler, void *arg) {
    u32 enabled;
    if (!alarm || alarm->handler) {
        OS_Terminate();
    }
    enabled = OS_DisableInterrupts();
    alarm->period = 0;
    alarm->handler = handler;
    alarm->arg = arg;
    OSi_InsertAlarm(alarm, tick + OS_GetTick());
    OS_RestoreInterrupts(enabled);
}

#pragma thumb reset
